"""Differential test with the local translated RA2 source kit, no game data."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
from hot_blocks import DETACH_MISS, detach_miss

src = ROOT/'build/standalone-src/src/ra2/main'
bodies = {}
for file, pcs in json.loads((src/'manifest.json').read_text()).items():
    selected = set(pcs).intersection(DETACH_MISS)
    if not selected:
        continue
    text = (src/file).read_text()
    for pc in selected:
        start = text.index(f'void fn_{pc:08x}(')
        bodies[pc] = text[start:text.index('\n}', start)+2]
fast = detach_miss(bodies)
assert fast and not detach_miss({}) and not detach_miss({**bodies, DETACH_MISS[0]: 'changed'})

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
#define hot_006ecc17 fn_006ecc17
'''
reference = 'void original(X86*c){\n' + '\n'.join(
    f'assert(c->eip=={pc}); fn_{pc:08x}(c);' for pc in DETACH_MISS) + '\n}'
checks = r'''
int main(){
    const uint32_t sp=0xc00000, obj=0x840000, table=0x810000, target=0x920000;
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
print('Detach: original registers, flags, stack bytes, branch and alias fallbacks OK')
