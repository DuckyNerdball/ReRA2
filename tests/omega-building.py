"""Compare unit and building reference removal with the original Ares callbacks and stack."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import LINK_BLOCKS, MIXED_BLOCKS, mixed_detach
from hot_blocks import BUILDING_MISS, BUILDING_OTHER, BASE_MISS, DETACH_LOOP, building_miss, detach_loop

kit = Path(sys.argv[1]) if len(sys.argv)>1 else root/'generated'
src = kit/'src/omega/main'
parts = json.loads((src/'manifest.json').read_bytes())
targets = set().union(*parts.values())
shortcut = building_miss(src,parts,targets)
assert shortcut
assert not building_miss(src,parts,targets-{0x6b7cae})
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
#include <initializer_list>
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
mixed = mixed_detach(src,parts,targets)
assert mixed and not mixed_detach(src,parts,targets-{0x4d9960})
assert not mixed_detach(src,parts,targets|{0x5725947})
code += (src/'extension.cpp').read_text() + shortcut + prefix + mixed
for name,pcs in parts.items():
    selected = set(BUILDING_MISS+BUILDING_OTHER+LINK_BLOCKS+DETACH_LOOP+MIXED_BLOCKS).intersection(pcs) - {0x20520}
    if not selected:
        continue
    text = (src/name).read_text()
    for pc in sorted(selected):
        pos = text.index(f'void fn_{pc:08x}(')
        end = text.index('\n',pos) if pc in (0x707b09,0x707b19,0x4d99aa) else text.index('\n}',pos)+2
        code += text[pos:end]+'\n'
code += """
void mixed_iteration(X86 *x,unsigned &blocks){
    assert(x->eip==0x725947);
    do {
        ++blocks;
        assert(blocks<8192);
        switch(x->eip){
""" + ''.join(f'case {pc}:fn_{pc:08x}(x);break;\n'
              for pc in sorted(set(BUILDING_MISS+BUILDING_OTHER+LINK_BLOCKS+MIXED_BLOCKS))) + """
        default:printf("unexpected %x\\n",x->eip);assert(false);
        }
    }while(x->eip!=0x725947 && x->eip!=0x725961);
}
void test_mixed(){
    constexpr unsigned list=0x21000, target=0x14000, top=0x11000;
    wr32(0xb0f724,list);wr32(0xb0f730,5);
    wr32(target+4,0x15a00);wr32(0x15a0c,0x410210);wr32(target,0x15c00);
    for(unsigned method:{0x41b660,0x51aa10,0x7446e0,0x425150,0x44e8f0}){
        wr32(0x15028,method);wr32(0x150c4,0x41c010);
        wr32(0x15610,0x4e0550);wr32(0x15810,0x45a610);
        for(unsigned i=0;i<5;i++){
            const auto obj=0x18001000+i*4096;
            wr32(list+4*i,obj);wr32(obj,0x15000);
            wr32(obj+0xe4,0x15400);wr32(obj+0xe8,method==0x44e8f0?1:i%2);
            wr32(obj+0x470,0x15600);wr32(obj+0x520,0x16000);
            wr32(obj+0x66c,0x15800);
        }
        for(unsigned seed=0;seed<4;seed++){
            wr32(0x15c2c,seed%2?0x46b550:0x426580);
            X86 start={};
            for(unsigned i=0;i<8;i++)start.r[i]=seed*77+i;
            x86_set_eflags(&start,0x202u^(seed*0x113u));
            start.eip=0x725947;start.r[4]=top;start.r[5]=seed/2;
            start.r[6]=target;start.r[7]=0x101;
            unsigned cumulative[6]={};
            X86 ref=start;
            for(unsigned i=start.r[5];i<5;i++){
                cumulative[i+1]=cumulative[i];
                mixed_iteration(&ref,cumulative[i+1]);
            }
            for(unsigned budget=0;budget<=cumulative[5]+2;budget++){
                memset(memory+top-512,seed*27+1,1024);
                X86 a=start,b=start;
                unsigned used=mixed_prefix(&a,budget),last=start.r[5];
                while(last+1<5 && cumulative[last+2]<=budget)++last;
                assert(a.r[5]==last && used==cumulative[last]);
                mixed_iteration(&a,used);
                uint8_t result[1024];
                memcpy(result,memory+top-512,1024);
                memset(memory+top-512,seed*27+1,1024);
                unsigned expected=0;
                for(unsigned i=start.r[5];i<=last;i++)mixed_iteration(&b,expected);
                assert(expected==used && !memcmp(&a,&b,sizeof(a)));
                assert(!memcmp(result,memory+top-512,1024));
            }
            auto reject=[&](unsigned addr,unsigned value){
                unsigned prior=rd32(addr);
                wr32(addr,value);
                X86 probe=start;
                assert(!mixed_prefix(&probe,8192) && !memcmp(&probe,&start,sizeof(start)));
                wr32(addr,prior);
            };
            unsigned obj=rd32(list+4*(start.r[5]+1));
            reject(obj+0x34,target);reject(obj,top-20);
            // An unknown virtual method still ends the run.
            wr32(0x17028,0x12345678);
            wr32(0x170c4,0x41c010);
            reject(obj,0x17000);
            const auto third=rd32(list+4*(start.r[5]+2));
            wr32(third,0x17000);
            X86 pair=start;
            assert(mixed_prefix(&pair,8192)==cumulative[start.r[5]+1]);
            assert(pair.r[5]==start.r[5]+1);
            wr32(third,0x15000);
            reject(0xb0f724,top-4);reject(obj+0x88,target);
            if(method==0x425150)reject(obj+0x180,target);
            else if(method==0x44e8f0){
                reject(obj+0x57c,target);
                // A preceding mobile frame reaches below the building's
                // own stack range. Its writes must not affect a later read.
                wr32(0x35028,0x38000);wr32(0x35034,1);
                wr32(0x38000,top-156);
                reject(obj+0x2bc,0x35000);
            }
            else{
                reject(obj+0x694,1);reject(obj+0x5d4,target);reject(obj+0x598,1);
                reject(obj+0xe8,2);reject(obj+0x5bc,1);
                // This slot aliases an outer PUSH above the base frame.
                const auto count=rd32(obj+0xe8);
                wr32(obj+0xe8,1);
                reject(obj+0xe4,top-4);
                wr32(obj+0xe8,count);
                reject(obj+(method==0x51aa10?0x6c0:method==0x41b660?0x6cc:0x6c8),target);
            }
        }
    }
    // Exhaust all orders of three wrappers. The fourth and fifth objects
    // ensure that the deepest frame need not be the final one in the list.
    const unsigned methods[]={0x425150,0x44e8f0,0x41b660,0x51aa10,0x7446e0};
    for(unsigned order=0;order<125;order++){
        unsigned digits=order;
        X86 start={};
        for(unsigned i=0;i<8;i++)start.r[i]=order*777+i;
        x86_set_eflags(&start,0x202u^(order*0x113u));
        start.eip=0x725947;start.r[4]=top;start.r[5]=0;
        start.r[6]=target;start.r[7]=0x101;
        wr32(0x15c2c,order%2?0x46b550:0x426580);
        wr32(0x35028,0x38000);wr32(0x35034,1);
        wr32(0x3603c,0x38000);wr32(0x36048,2);
        wr32(0x38000,0x39000);wr32(0x38004,0x39004);
        wr32(0x39000,target-1);wr32(0x39004,target+1);
        unsigned costs[6]={},resume[6]={},deepest=0;
        X86 ref=start;
        for(unsigned i=0;i<5;i++){
            const auto kind=i<3 ? digits%5 : 4-i;
            digits/=5;
            const auto obj=rd32(list+4*i),vt=0x31000+i*256;
            wr32(obj,vt);wr32(vt+0x28,methods[kind]);wr32(vt+0xc4,0x41c010);
            wr32(obj+0xe8,kind==1?1:i%2);
            wr32(obj+0x1d0,0x432100+i);
            wr32(obj+0x2bc,(order+i)%3==1?0x35000:0);
            wr32(obj+0x2d0,(order+i)%3==2?0x36000:0);
            costs[i+1]=costs[i];
            mixed_iteration(&ref,costs[i+1]);
            const unsigned depth=kind>2?2:kind;
            resume[i+1]=depth>=deepest?i:resume[i];
            if(depth>deepest)deepest=depth;
        }
        for(unsigned budget=0;budget<=costs[5]+1;budget++){
            unsigned count=0;
            while(count<5 && costs[count+1]<=budget)++count;
            X86 a=start,b=start;
            memset(memory+top-512,order+1,1024);
            unsigned used=mixed_prefix(&a,budget);
            assert(a.r[5]==resume[count] && used==costs[resume[count]]);
            mixed_iteration(&a,used);
            uint8_t result[1024];
            memcpy(result,memory+top-512,1024);
            memset(memory+top-512,order+1,1024);
            unsigned expected=0;
            for(unsigned i=0;i<=resume[count];i++)mixed_iteration(&b,expected);
            assert(expected==used && !memcmp(&a,&b,sizeof(a)));
            assert(!memcmp(result,memory+top-512,1024));
        }
    }
}
"""
code += """
int main(){
    test_mixed();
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
        const unsigned left=0x41000,right=0x42000,items=0x43000;
        const unsigned count=seed>=112?32:(seed>>4)%4;
        for(unsigned j=0;j<32;j++){
            wr32(items+4*j,0x44000+4*j);
            wr32(0x44000+4*j,seed&8 ? target-4 : target+4);
        }
        if(seed&2){
            wr32(obj+0x2bc,left);wr32(left+0x28,items);wr32(left+0x34,count);
            reject(left+0x34,33);
            if(count){reject(left+0x28,sp-4);reject(0x44000,target);}
        }
        if(seed&4){
            wr32(obj+0x2d0,right);wr32(right+0x3c,items);wr32(right+0x48,count);
            reject(right+0x24,target);reject(right+0x68,target);reject(right+0x6c,target);
            reject(right+0x48,33);
            if(count){reject(items,sp-64);reject(0x44000+4*(count-1),target);}
        }
        memcpy(before,memory+sp-512,sizeof(before));
        X86 ref=c;
        auto n=mode?base_miss(&c):building_miss(&c);
        memcpy(after,memory+sp-512,sizeof(after));
        memcpy(memory+sp-512,before,sizeof(before));
        unsigned executed=0;
        // Keep checking the exact original sequence when neither list
        // is present. Other paths depend on both dynamic list lengths.
"""
empty=tuple(pc for pc in BASE_MISS if pc not in (0x65aae0,0x65aafa))
for i,path in enumerate((BUILDING_MISS,BUILDING_OTHER,BASE_MISS,empty)):
    code += f'        static const unsigned path{i}[]={{' + ','.join(map(str,path)) + '};\n'
code += """
        const unsigned *expected=mode ? (mode==1?path2:path3) : (seed%2?path1:path0);
        if(!(seed&6)){
            const auto bytes=mode ? (mode==1?sizeof(path2):sizeof(path3)) : (seed%2?sizeof(path1):sizeof(path0));
            assert(n==bytes/sizeof(unsigned));
        }
        while(ref.eip!=0x725a3d){
            assert(executed<n);
            if(!(seed&6))assert(ref.eip==expected[executed]);
            ++executed;
            switch(ref.eip){
""" + ''.join(f'case {pc}:fn_{pc:08x}(&ref);break;\n'
              for pc in sorted(set(BUILDING_MISS+BUILDING_OTHER+LINK_BLOCKS))) + """
            default:printf("unexpected %x\\n",ref.eip);assert(false);
            }
        }
        assert(executed==n);
        for(unsigned i=0;i<1024;i++)if(memory[sp-512+i]!=after[i])
            printf("%d: %x expected %x\\n",int(i)-512,after[i],memory[sp-512+i]);
        assert(!memcmp(&ref,&c,sizeof(c)));
        assert(!memcmp(after,memory+sp-512,sizeof(after)));
        memcpy(memory+sp-512,before,sizeof(before));
        X86 probe={};
        probe.r[1]=obj;probe.r[4]=sp;
        const auto original=probe;
        assert(!(mode?base_miss(&probe,n-1):building_miss(&probe,n-1)));
        assert(!memcmp(&probe,&original,sizeof(probe)));
        assert(!memcmp(before,memory+sp-512,sizeof(before)));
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
            const unsigned reserve=cost>124?cost:124;
            const auto byBudget=budget<reserve ? 0 : (budget-reserve)/cost;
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
print('MO mixed and building reference scans match callbacks, flags, stack and slice budgets')
