"""Compare Wasm host bulk REP semantics to scalar guest operations, without game data."""
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
header = root.parent/'RecompCore/vendor/recomp-kit/runtime'
source = (root/'web/startup.cpp.in').read_text()
body = source[source.index('static uint32_t guestCapacity;'):source.index('#else\nint recomp_rep_bulk')]
test = """
#include "x86.h"
#include <cassert>
#include <initializer_list>
uint8_t arena[16384], expected[16384];
uint8_t *g_mem = arena;
uint32_t g_watch_len, g_watch_base, g_dirty_count;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t, uint32_t, uint64_t) { __builtin_trap(); }
""" + body + """
int main(){
    guestCapacity = sizeof arena;
    for (unsigned width : {1u,2u,4u})
    for (int df : {0,1})
    for (int stos : {0,1})
    for (int offset : {-256,-39,-2,-1,0,1,2,39,256})
    for (unsigned value : {0u,0x34343434u,0xbeef2121u,0x12345678u}) {
        X86 c{};
        c.eflags_df = df;
        c.r[R_EAX] = value;
        c.r[R_ECX] = 43;
        c.r[R_ESI] = 8193;
        c.r[R_EDI] = 8193 + offset;
        X86 ref = c;
        for(unsigned i=0;i<sizeof arena;++i) arena[i]=expected[i]=i*137u;
        auto step = stos ? (width==4 ? stosd : width==2 ? stosw : stosb)
                         : (width==4 ? movsd : width==2 ? movsw : movsb);
        g_mem = expected;
        while(ref.r[R_ECX]) { step(&ref); --ref.r[R_ECX]; }
        g_mem = arena;
        bool used = recomp_rep_bulk(&c,width,stos);
        bool repeated = width==1 || value==0 || value==0x34343434u || (width==2 && value==0xbeef2121u);
        assert(used == (stos ? repeated : (df ? offset>=0 : offset<=0) || abs(offset)>=43*width));
        if(!used) {
            assert(c.r[R_ECX]==43 && c.r[R_EDI]==8193+offset && c.r[R_ESI]==8193);
            for(unsigned i=0;i<sizeof arena;++i) assert(arena[i]==uint8_t(i*137u));
            while(c.r[R_ECX]) { step(&c); --c.r[R_ECX]; }
        }
        assert(!memcmp(expected,arena,sizeof arena));
        assert(!memcmp(&ref,&c,sizeof c));
    }
    X86 c{};
    c.r[R_ESI]=8192; c.r[R_EDI]=12288; c.r[R_ECX]=16;
    g_watch_len=1; assert(!recomp_rep_bulk(&c,4,0)); g_watch_len=0;
    g_dirty_count=1; assert(!recomp_rep_bulk(&c,4,0)); g_dirty_count=0;
    c.r[R_ECX]=~0u; assert(!recomp_rep_bulk(&c,4,0)); c.r[R_ECX]=16;
    for(unsigned ptr : {0u,4095u,16321u,~0u}) {
        c.r[R_ESI]=ptr; assert(!recomp_rep_bulk(&c,4,0)); c.r[R_ESI]=8192;
        c.r[R_EDI]=ptr; assert(!recomp_rep_bulk(&c,4,1)); c.r[R_EDI]=12288;
    }
    c.eflags_df=1; c.r[R_ESI]=4; assert(!recomp_rep_bulk(&c,4,0));
}
"""
with TemporaryDirectory() as tmp:
    binary = Path(tmp)/'test'
    run(['c++','-std=c++20','-O2','-I',header,'-x','c++','-','-o',binary],input=test,text=True,check=True)
    run([binary],check=True)
print('Bulk copy, fills, overlaps, bounds and register state OK')
