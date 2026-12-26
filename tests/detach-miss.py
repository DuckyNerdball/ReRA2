"""Differential test with the local translated RA2 source kit, no game data."""
import json
import runpy
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
from hot_blocks import INFANTRY_CELL, INFANTRY_NEXT, ARMY_TRACES, DETACH_MISS, PATH_CHECK, SCAN_BLOCKS, detach_miss, path_check, reference_scans

src = ROOT/'build/standalone-src/src/ra2/main'
bodies = {}
for file, pcs in json.loads((src/'manifest.json').read_text()).items():
    selected = set(pcs).intersection(INFANTRY_CELL + INFANTRY_NEXT + DETACH_MISS + ARMY_TRACES[0] + (0x59477b,) + SCAN_BLOCKS)
    if not selected:
        continue
    text = (src/file).read_text()
    for pc in selected:
        start = text.index(f'void fn_{pc:08x}(')
        bodies[pc] = text[start:text.index('\n}', start)+2]
fast = detach_miss(bodies)
assert fast and not detach_miss({}) and not detach_miss({**bodies, DETACH_MISS[0]: 'changed'})

path = path_check(bodies)
assert path and not path_check({}) and not path_check({**bodies, PATH_CHECK[0]: 'changed'})
fast += path
scans = reference_scans(bodies)
assert len(scans)==2 and not reference_scans({**bodies, SCAN_BLOCKS[1]: 'changed'})
fast += 'void scan(X86& cpu, int& i){ switch(cpu.eip){' + ''.join(
    f'case {pc}: {code} break;' for pc, code in scans.items()) + '}}'
fast += 'bool dispatch(X86& cpu){ switch(cpu.eip){' + ''.join(
    f'case {pc}: fn_{pc:08x}(&cpu); return true;' for pc in SCAN_BLOCKS) + '}return false;}'

prefix = r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#define RECOMP_CTX
#define GUEST_SIZE 0xd00000
#define GUEST_SHIM_BASE 0xf0000000u
#define GUEST_SHIM_END 0xff000000u
constexpr bool recomp_frame_watch=false;
struct X86 {
    uint32_t r[8], eip, eflags_cf, eflags_zf, eflags_sf, eflags_of, eflags_pf, eflags_af;
};
uint8_t RECOMP_GUEST_BASE[GUEST_SIZE];
uint32_t rd32(uint32_t a){uint32_t n;memcpy(&n,RECOMP_GUEST_BASE+a,4);return n;}
uint8_t rd8(uint32_t a){return RECOMP_GUEST_BASE[a];}
void wr32(uint32_t a,uint32_t n){memcpy(RECOMP_GUEST_BASE+a,&n,4);}
uint32_t parity8(uint8_t n){return !__builtin_parity(n);}
void recomp_return(X86*){}
void recomp_jump(X86*c,uint32_t t){c->eip=t;}
#define recomp_call recomp_jump
#define recomp_shim_call recomp_jump
#define hot_005035e6 fn_005035e6
#define hot_00503603 fn_00503603
#define hot_006ecc17 fn_006ecc17
'''
prefix += """
#define TAIL_FN(pc) c->eip=0x##pc
#define hot_005038cb fn_005038cb
"""
fast += runpy.run_path(str(ROOT/'tests/occupant-list.py'))['FAST']
reference = 'void original(X86*c){\n' + '\n'.join(
    f'assert(c->eip=={pc}); fn_{pc:08x}(c);' for pc in DETACH_MISS) + '\n}'
for pc in PATH_CHECK[3:28:4]:
    prefix += f'#define hot_{pc:08x} fn_{pc:08x}\n'
reference += 'int path_original(X86*c,uint32_t &last){int n=0; for(;;){switch(c->eip){\n' + '\n'.join(
    f'case {pc}: last={pc}; fn_{pc:08x}(c); ++n; break;' for pc in sorted(set(PATH_CHECK + (0x59477b,)))) + 'default: return n;}}}'
reference += 'void list_original(X86*c){' + ''.join(
    f'assert(c->eip=={pc}); fn_{pc:08x}(c);' for pc in INFANTRY_CELL) + '}'
checks = r'''
int main(){
    const uint32_t sp=0xc00000, obj=0x840000, table=0x810000, target=0x920000;
    {
        const uint32_t vt=0x810000,loc=0x830000,base=0x920000;
        wr32(obj,vt); wr32(obj+0x5a8,0x850000); wr32(obj+0x1b4,123);
        wr32(vt+0x16c,0x594770); wr32(vt+0x2c,0x509800);
        wr32(vt+0x3c,0x6c7430); wr32(vt+0x10,0x71dea0);
        RECOMP_GUEST_BASE[0x503a5e]=1; wr32(0x503a44,0x5038a3);
        for(uint32_t sp:{0x180000u,0x900000u,0xc00000u})for(int n=1;n<=6;n++){
            for(int i=0;i<n;i++){
                uint32_t p=base+i*0x1000,l=loc+i*0x100;
                wr32(p,vt); wr32(p+0x1b4,123); wr32(p+0x564,l);
                wr32(p+0x30,i+1<n?p+0x1000:0);
                wr32(l,vt); RECOMP_GUEST_BASE[l+0x30]=3+i;
            }
            for(unsigned kind=0;kind<256;kind++){
                if(kind==7||kind==8||kind==9||kind==17||kind==11||kind==25||kind==5)continue;
                wr32(obj+0x98,kind);
                X86 initial={{123,456,789,99,sp,obj,base,11},0x503453,1,0,1,0,1,1};
                X86 c=initial,ref=c;
                auto stack=RECOMP_GUEST_BASE+sp-32;
                memset(stack,0xbb,64);
                for(int i=0;i<n;i++){
                    list_original(&ref);
                    if(i+1<n)fn_005038d2(&ref);
                }
                unsigned char expected[64]; memcpy(expected,stack,64);
                memset(stack,0xbb,64);
                assert(!moving_list(&c,n*60-2));
                assert(!memcmp(&c,&initial,sizeof c));
                for(int j=0;j<64;j++)assert(stack[j]==0xbb);
                assert(moving_list(&c,n*60-1)==n*60-1);
                assert(!memcmp(&ref,&c,sizeof c));
                assert(!memcmp(stack,expected,64));
            }
        }
        for(uint32_t at:{base,base+0x564,base+0x30,base+0x1b4,loc,vt+0x10,vt+0x2c,
                         vt+0x3c,vt+0x16c,obj+0x588,obj+0x5a8,0x503a44u}){
            X86 c={{123,456,789,99,sp,obj,base,11},0x503453,1,0,1,0,1,1},ref=c;
            auto old=rd32(at);
            wr32(at,sp-16);
            assert(!moving_list(&c,8192));
            assert(!memcmp(&c,&ref,sizeof c));
            wr32(at,old);
        }
        for(uint32_t at:{base+0x30,loc+0x30,obj+0x98,obj+0x588,0x850c14u}){
            X86 c={{123,456,789,99,sp,obj,base,11},0x503453,1,0,1,0,1,1},ref=c;
            uint32_t old=rd32(at);
            wr32(at,at==base+0x30?base:at==loc+0x30?0:7);
            unsigned char before[64];
            memcpy(before,RECOMP_GUEST_BASE+sp-32,64);
            assert(!moving_list(&c,8192));
            assert(!memcmp(&c,&ref,sizeof c));
            assert(!memcmp(before,RECOMP_GUEST_BASE+sp-32,64));
            wr32(at,old);
        }
        memset(RECOMP_GUEST_BASE,0,GUEST_SIZE);
    }
    // Stop at every partial budget, including a yield between CMP and its
    // successor. Compare all 256 slot masks, vector hits and signed limits.
    for(int mode=0;mode<2;mode++)for(int mask=0;mask<256;mask++){
        for(int budget=1;budget<=22;budget++){
            uint32_t orig[16],expected[16];
            for(int k=0;k<16;k++)orig[k]=(mask&(1<<k))?target:42;
            X86 a={{obj,8,0,0,sp,target,target,123},0x6d2ed0,1,0,1,0,1,0};
            if(mode){
                a.eip=0x4ce273; a.r[0]=1; a.r[1]=obj;
                a.r[2]=mask==0?0x80000000u:10u;
            }
            X86 b=a;
            uint32_t previous[2]={};
            int end[2]={};
            for(int pass=0;pass<2;pass++){
                memcpy(RECOMP_GUEST_BASE+obj,orig,sizeof(orig));
                auto& cpu=pass?b:a;
                int i=8192-budget;
                for(;i<8192;i++){
                    if(pass)scan(cpu,i);
                    uint32_t pc=cpu.eip;
                    if(!dispatch(cpu))break;
                    previous[pass]=pc;
                }
                end[pass]=i;
                if(!pass)memcpy(expected,RECOMP_GUEST_BASE+obj,sizeof(orig));
            }
            assert(previous[0]==previous[1] && end[0]==end[1]);
            assert(!memcmp(expected,RECOMP_GUEST_BASE+obj,sizeof(orig)));
            assert(!memcmp(&a,&b,sizeof(X86)));
        }
    }
    memset(RECOMP_GUEST_BASE+obj,0,64);
    wr32(obj,table);
    wr32(table+0x16c,0x594770);
    wr32(obj+0x5a8,target);
    X86 entry={{1,2,3,4,sp,obj,target,8},0x5034a0,1,1,1,1,1,1};
    auto fallback=[](X86 state){
        X86 original=state;
        uint32_t a=state.r[4]-4, saved=rd32(a);
        uint32_t last=0; assert(!path_check(&state,last));
        assert(!memcmp(&original,&state,sizeof(X86)) && rd32(a)==saved);
    };
    for(bool alternate: {true,false}){
      for(uint32_t kind: {0u,1u,5u,6u,7u,8u,9u,10u,11u,16u,17u,18u,24u,25u,26u,0xfffffffeu,0xffffffffu}){
        wr32(obj+0x98,alternate?0xffffffffu:kind);
        wr32(obj+0xa0,kind);
        for(unsigned byte=0;byte<256;byte++){
            wr32(target+0xc14,byte);
            X86 a=entry,b=entry;
            uint32_t original_pc=0,fast_pc=0;
            wr32(sp-4,0xaaaaaaaa);
            int n=path_original(&a,original_pc);
            uint32_t expected=rd32(sp-4);
            wr32(sp-4,0xaaaaaaaa);
            assert(n>0 && n<=33 && path_check(&b,fast_pc)==n && fast_pc==original_pc);
            assert(!memcmp(&a,&b,sizeof(X86)) && rd32(sp-4)==expected);
        }
      }
    }
    for(uint32_t addr: {obj+0x99,table+0x16e}){
        X86 state=entry; state.r[4]=addr+4; fallback(state);
    }

    wr32(table+0x16c,0x594771); fallback(entry); wr32(table+0x16c,0);
    wr32(obj+0x98,0); wr32(obj+0x5a8,0);
    wr32(0xac0d64,0x800000);
    wr32(0x800000+12,obj);
    wr32(obj,table);
    wr32(table+0x28,0x501cb0);
    wr32(table+0xc0,0x41b410);
    wr32(obj+0xcc,0x830000);
    wr32(obj+0xd0,1);
    wr32(obj+0x3c0,0x820000);
    wr32(0x820010,0x4ce260);
    X86 initial={{0x100,0x200,0x300,0x400,sp,3,target,1},0x6ecc07};
    auto stack=RECOMP_GUEST_BASE+sp-160;
    for(unsigned end : {4u,5u})for(unsigned seed=1;seed<128;++seed){
        initial.r[3]=seed*0x1234567u;
        initial.r[7]=seed*0x9876543u;
        wr32(obj+0x34,seed);
        wr32(0x830000,seed*0x123u);
        for(unsigned i=0;i<8;i++)wr32(obj+0x25c+i*4,seed*100+i);
        wr32(0xac0d70,end);
        X86 before=initial,after=initial;
        uint8_t expected[160];
        memset(stack,0x5e,160);
        original(&before);
        memcpy(expected,stack,160);
        memset(stack,0x5e,160);
        assert(detach_miss(&after));
        assert(!memcmp(&before,&after,sizeof(X86)));
        assert(!memcmp(expected,stack,160));
    }
    for(auto offset : {0x30,0x34,0x23c,0x20c,0x228,0x22c,0x1b4,0x25c,0x260,0x264,
                       0x268,0x26c,0x270,0x274,0x278,0x27c,0x3f8,0x1b0,0x384,0x108,
                       0x4c4,0x4c8,0x498,0x494,0x4bc,0x5a8,0xcc,0x3d0,0xd0,0xfc,
                       0x230,0x238,0x208,0x3b8,0x580,0x4ac,0x488,0x170,0,0x3c0}){
        const auto old=rd32(obj+offset);
        wr32(obj+offset,offset==0xcc?sp-16:offset==0x170?1:target);
        X86 state=initial;
        uint8_t expected[160];
        memcpy(expected,stack,160);
        assert(!detach_miss(&state));
        assert(!memcmp(&initial,&state,sizeof(X86)));
        assert(!memcmp(expected,stack,160));
        wr32(obj+offset,old);
    }
}
'''
with TemporaryDirectory() as tmp:
    file = Path(tmp)/'compare.cpp'
    file.write_text('#include <initializer_list>\n' + prefix + '\n'.join(bodies.values()) + fast + reference + checks)
    exe = file.with_suffix('')
    subprocess.run(['c++','-std=c++17','-O2',file,'-o',exe],check=True)
    subprocess.run([exe],check=True)
print('Scans, path, moving lists and detach: original registers, flags, stack bytes, branch and alias fallbacks OK')
