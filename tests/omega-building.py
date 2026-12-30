"""Compare unit and building reference removal with the original Ares callbacks and stack."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import BUILDING_MISS, BUILDING_OTHER, BASE_MISS, DETACH_LOOP, building_miss, detach_loop

kit = Path(sys.argv[1]) if len(sys.argv)>1 else root/'generated'
src = kit/'src/omega/main'
parts = json.loads((src/'manifest.json').read_bytes())
targets = set().union(*parts.values())
shortcut = building_miss(src,parts,targets)
assert shortcut
assert not building_miss(src,parts,targets-{0x315d300})
assert not building_miss(src,parts,targets|{0x544e8f0})
# An extension revision must disable the shortcut even if all PCs survive.
with TemporaryDirectory() as tmp:
    variant = Path(tmp)
    for name in parts:
        if name == 'extension.cpp':
            (variant/name).write_bytes((src/name).read_bytes()+b'\n// modified\n')
        else:
            (variant/name).symlink_to((src/name).resolve())
    assert not building_miss(variant,parts,targets)
code = """
#include <cassert>
#include <cstdio>
#include "x86.h"
static uint8_t memory[0x19000000];
extern "C" uint32_t guestCapacity(){return sizeof(memory);}
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
"""
loop = (src/next(n for n,p in parts.items() if DETACH_LOOP[0] in p)).read_text()
prefix = detach_loop(loop,targets)
assert prefix and not detach_loop(loop,targets-{DETACH_LOOP[1]})
assert not detach_loop(loop,targets|{DETACH_LOOP[0]+0x5000000})
assert not detach_loop(loop.replace('0xb0f5bcu','0xb0f5dcu'),targets)
code += (src/'extension.cpp').read_text() + shortcut + prefix
for name,pcs in parts.items():
    selected = set(BUILDING_MISS+BUILDING_OTHER+DETACH_LOOP).intersection(pcs) - {0x20520}
    if not selected:
        continue
    text = (src/name).read_text()
    for pc in sorted(selected):
        pos = text.index(f'void fn_{pc:08x}(')
        end = text.index('\n',pos) if pc in (0x707b09,0x707b19) else text.index('\n}',pos)+2
        code += text[pos:end]+'\n'
code += """
int main(){
    for(unsigned mode=0;mode<3;mode++)for(unsigned seed=0;seed<128;seed++){
        const unsigned obj=0x18021810, target=0x14000, sp=0x11000+4*(seed%64);
        X86 c={};
        for(unsigned i=0;i<8;i++)c.r[i]=seed*127+i;
        c.r[1]=obj; c.r[4]=sp; c.eip=mode?0x7077c0:0x44e8f0;
        x86_set_eflags(&c,0x202u^(seed*0x113u));
        memset(memory+sp-512,seed*13,1024);
        memset(memory+obj,0,0x3000);
        wr32(sp,0x725a3d);wr32(sp+4,target);wr32(sp+8,0xfefefeff);
        wr32(obj,0x15000);wr32(0x150c4,0x41c010);
        wr32(obj+0xe4,0x15400);wr32(obj+0xe8,mode==2?0:1);
        wr32(obj+0x470,0x15600);wr32(0x15610,0x4e0550);
        wr32(obj+0x520,0x16000);
        wr32(obj+0x66c,0x15800);wr32(0x15810,0x45a610);
        wr32(target+4,0x15a00);wr32(0x15a0c,0x410210);
        wr32(target,0x15c00);wr32(0x15c2c,seed%2?0x46b550:0x426580);
        const unsigned links[]={
            0x34,0x30,0x88,0x2d4,0x2e0,0x2cc,0x278,0x428,0x2e4,0x1cc,
            0x11c,0x1d0,0x1d4,0x2c8,0x130,0x2b4,0x2b8,0x21c,0x324,0x500,
            0x218,0x2c0,0x2a8,0x2ac,0x2b0,0x434,0x12c,0x540,0x548,0x524,
            0x600,0x614,0x57c
        };
        for(auto off:links)wr32(obj+off,seed?0x19000+off+4*seed:0);
        if(seed%2)wr32(obj+0x5c8,target); // ignored for the shorter path
        // Nonempty links, overridden calls, actual reference matches and stack
        // aliases must return to the normal dispatcher without side effects.
        static uint8_t before[1024],after[1024];
        auto reject=[&](unsigned address, unsigned value){
            const auto saved=rd32(address);
            wr32(address,value);
            memcpy(before,memory+sp-512,sizeof(before));
            X86 check=c;
            assert(!(mode?base_miss(&check):building_miss(&check)));
            assert(!memcmp(&check,&c,sizeof(c)));
            assert(!memcmp(memory+sp-512,before,sizeof(before)));
            assert(rd32(address)==value);
            wr32(address,saved);
        };
        reject(sp+8,0);reject(sp+4,0);reject(sp+4,sp-64);
        reject(obj+0xe8,2);reject(0x150c4,0);reject(0x15610,0);
        reject(obj+0x2d0,1);reject(obj+0x2bc,1);reject(obj+0x2c0,target);
        reject(obj+0x480,2);reject(0xa8e7ac,1);
        if(mode!=2){
            reject(obj+0xe4,sp-4);reject(0x15400,target);
            reject(obj+0xe4,sizeof(memory)-1);
        }
        if(!mode){
            reject(0x15c2c,0x410210);reject(obj+0x67c,1);
            reject(obj+0x520,target);reject(0x15a0c,0);
        }
        for(auto off:links)if(!mode || off<=0x500)reject(obj+off,target);
        reject(obj+0x304+4*(seed%8),target);
        if(!mode&&seed%2==0){
            reject(obj+0x5c8+4*((seed/2)%8),target);
            reject(target+0x118,1);
        }
        if(!mode)reject(obj+0x5ec+4*(seed%3),target);
        memcpy(before,memory+sp-512,sizeof(before));
        X86 ref=c;
        auto n=mode?base_miss(&c):building_miss(&c);
        memcpy(after,memory+sp-512,sizeof(after));
        memcpy(memory+sp-512,before,sizeof(before));
"""
empty=tuple(pc for pc in BASE_MISS if pc not in (0x65aae0,0x65aafa))
for i,path in enumerate((BUILDING_MISS,BUILDING_OTHER,BASE_MISS,empty)):
    when = f'!mode && seed%2=={i}' if i<2 else f'mode=={i-1}'
    code += f'    if({when}){{ assert(n=={len(path)});\n'
    code += ''.join(f'    assert(ref.eip=={pc}); fn_{pc:08x}(&ref);\n' for pc in path)
    code += '    }\n'
code += """
        for(unsigned i=0;i<1024;i++)if(memory[sp-512+i]!=after[i])
            printf("%d: %x expected %x\\n",int(i)-512,after[i],memory[sp-512+i]);
        assert(!memcmp(&ref,&c,sizeof(c)));
        assert(!memcmp(after,memory+sp-512,sizeof(after)));
        if(mode)continue;
        // Compare a run of misses followed by a real reference or an
        // unknown method, with one full iteration retained for replay.
        const unsigned list=0x21000, other=obj+0x1000;
        wr32(0xb0f5bc,list);wr32(0xb0f5c8,10);wr32(0x15028,0x44e8f0);
        memcpy(memory+other,memory+obj,0x680);
        if(seed%4==0)wr32(other+0x540,target);
        if(seed%4==1){wr32(other,0x22000);wr32(0x220c4,0x41c010);}
        const unsigned stop=seed%4<2?6:10;
        for(unsigned j=0;j<10;j++)wr32(list+j*4,j==6?other:obj);
        const unsigned cost=n+2;
        X86 start=c;
        start.eip=0x725a2e;start.r[4]=sp;start.r[3]=seed%3;start.r[6]=target;start.r[7]=1;
        auto rejectPrefix=[&](unsigned address,unsigned value){
            const unsigned prior=rd32(address);
            wr32(address,value);
            X86 probe=start;
            assert(!detach_prefix(&probe,8192));
            assert(!memcmp(&probe,&start,sizeof(start)));
            wr32(address,prior);
        };
        rejectPrefix(0xb0f5bc,sp-12);
        rejectPrefix(list+4*start.r[3],sp-40);
        rejectPrefix(0x15028,0x111111);
        for(unsigned budget=0;budget<=1400;budget++){
            X86 probe=start;
            const auto used=detach_prefix(&probe,budget);
            const auto max=stop-start.r[3]-1;
            const auto byBudget=budget<124?0:(budget-124)/cost;
            assert(used==cost*(max<byBudget?max:byBudget));
            assert(probe.r[3]==start.r[3]+used/cost);
        }
        auto run=[](X86 *x){
            fn_00725a2e(x);assert(x->eip==0x44e8f0);
            const auto blocks=building_miss(x);assert(blocks && x->eip==0x725a3d);
            fn_00725a3d(x);
        };
        X86 a=start,b=start;
        memset(memory+sp-512,seed+7,1024);
        const auto skipped=detach_prefix(&a,8192);
        assert(skipped==cost*(stop-start.r[3]-1));
        run(&a);
        memcpy(after,memory+sp-512,sizeof(after));
        memset(memory+sp-512,seed+7,1024);
        for(unsigned j=start.r[3];j<stop;j++)run(&b);
        assert(!memcmp(&a,&b,sizeof(a)));
        assert(!memcmp(after,memory+sp-512,sizeof(after)));
    }
}
"""
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'links.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',(root if kit==root/'generated' else kit)/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('MO unit and building reference checks match both callbacks, flags and stack')
