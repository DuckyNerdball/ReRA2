"""Compare private browser flags against the stock CPU at every observation."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import deferred_header, deferred_flags

kit = root/'core/vendor/recomp-kit/runtime'
probe = r'''
#include "cpu.h"
void NAME(uint32_t a, uint32_t b, uint32_t seed, uint32_t *out) {
    X86 state{};
    X86 *c=&state;
    INITIAL
    *out++=x86_get_eflags(c);
    x86_set_eflags(c, seed);
    *out++=x86_get_eflags(c);
    c->r[0]=a;
    x86_sahf(c);
    *out++=x86_get_eflags(c);
#define STEP(expr) do { expr; *out++=x86_get_eflags(c); } while(0)
    STEP(x86_sub_flags8(c,a,b));
    STEP(x86_sub_flags16(c,a,b));
    STEP(x86_sub_flags32(c,a,b));
    STEP(shl8_f(c,a,b)); STEP(shr16_f(c,a,b)); STEP(sar32_f(c,a,b));
    STEP(shld32_f(c,a,b,a)); STEP(shrd32_f(c,a,b,a));
    STEP(bsr32_f(c,a,b)); STEP(bsf32_f(c,a,b));
    STEP(recomp_comis(c,a,b)); STEP(recomp_comis(c,NAN,b));
    STEP(fcomi_common(c,a,b,0)); STEP(fcomi_common(c,a,NAN,1));
    GENERATED
}
'''
main = r'''
#include <algorithm>
#include <cassert>
#include <cstdint>
void ref(uint32_t,uint32_t,uint32_t,uint32_t*);
void fast(uint32_t,uint32_t,uint32_t,uint32_t*);
int main(){
    uint32_t x=137;
    for(uint32_t i=0;i<262144;i++){
        uint32_t a=i<65536?i:(x=x*1664525u+1013904223u);
        uint32_t b=i<65536?i>>8:(i&1?i:i&2?~i:0);
        uint32_t expected[32]={},actual[32]={};
        ref(a,b,i^0xa0000000u,expected);
        fast(a,b,i^0xa0000000u,actual);
        assert(std::equal(expected,expected+32,actual));
    }
}
'''
generated = '''
    {
        uint32_t a_=a, b_=b;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
        *out++=x86_get_eflags(c);
    }
'''
for bit in (7,15,31):
    generated += f'''
    {{
        uint32_t r_ = a & {2**(bit+1)-1}u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> {bit}) & 1u;
        c->eflags_pf = parity8(r_);
        *out++=x86_get_eflags(c);
        *out++=c->eflags_sf | (c->eflags_pf<<1);
    }}
'''
assert deferred_flags(generated).count('c->eflags_sp =')==4
assert 'rf_' not in deferred_flags(generated)
assert 'c->eflags_af = a_ ^ b_ ^ r_;' in deferred_flags(generated)
with TemporaryDirectory() as tmp:
    d=Path(tmp)
    header=(kit/'x86.h').read_text()
    for name in ('ref','fast'):
        src=d/name
        src.mkdir()
        fast=name=='fast'
        (src/'cpu.h').write_text(deferred_header(header) if fast else header)
        body=probe.replace('GENERATED',generated).replace('NAME',name)
        body=body.replace('INITIAL','c->eflags_sp=1;' if fast else '')
        (src/'probe.cpp').write_text(deferred_flags(body) if fast else body)
    (d/'main.cpp').write_text(main)
    subprocess.run(['c++','-O2','-std=c++20','-I',kit,'ref/probe.cpp','fast/probe.cpp','main.cpp','-o','test'],cwd=d,check=True)
    subprocess.run([d/'test'],check=True)
print('Deferred and explicit x86 flags agree in 262144 cases')
