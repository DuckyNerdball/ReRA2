"""Exercise the C++ emitted for the pinned CRT, without a game or translator."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from omega_vectors import lower


def emit(name, *args):
    return '{\n'+'\n'.join(lower(name,list(args)))+'\n}\n'


code = r"""
#include <cassert>
#include <cstring>
#include <cstdint>
struct State {
    uint32_t r[8],xmm[8][4],eflags_cf,eflags_of,eflags_sf,eflags_zf,eflags_af,eflags_pf;
};
uint8_t memory[128];
uint8_t rd8(unsigned p) { return memory[p]; }
uint64_t rd64(unsigned p) {uint64_t v; memcpy(&v,memory+p,8);return v;}
void wr64(unsigned p,uint64_t v) {memcpy(memory+p,&v,8);}
int main() {
    State cpu={},*c=&cpu;
    uint64_t wide[2][4];
    c->r[0]=16;
    memcpy(c->xmm[0],"ab",3);
    memcpy(memory,"cababa",7);
""" + emit('PCMPISTRI','XMM0','xmmword ptr [EAX + -0x10]','0xc') + r"""
    assert(c->r[1]==1 && c->eflags_cf && !c->eflags_of && c->eflags_zf && c->eflags_sf);
""" + emit('PCMPISTRI','XMM0','xmmword ptr [EAX + -0x10]','0x40') + r"""
    assert(c->r[1]==5);
    c->r[6]=0; c->r[7]=32;
    for(unsigned i=0;i<8;++i)wr64(8*i,i+1);
""" + emit('VPERMQ','ymm1, ymmword ptr [esi], 0x1b') + emit('VPERMQ','ymm0, ymmword ptr [edi], 0x1b') + \
    emit('VMOVDQU','ymmword ptr [esi], ymm0') + emit('VMOVDQU','ymmword ptr [edi], ymm1') + r"""
    for(unsigned i=0;i<8;++i)assert(rd64(8*i)==8-i);
    c->r[1]=0;
    memset(memory,1,32); memory[31]=memory[5]=0;
""" + emit('VPCMPEQB','ymm0, ymm1, ymmword ptr [ecx]') + emit('VPMOVMSKB','eax, ymm0') + r"""
    assert(c->r[0]==0x80000020u);
    double a[2]={1.25,2.5},b[2]={-2,1.5};
    memcpy(c->xmm[0],a,16); memcpy(c->xmm[1],b,16);
""" + emit('MULPD','XMM0','XMM1') + emit('ADDPD','XMM0','XMM1') + r"""
    memcpy(a,c->xmm[0],16);
    assert(a[0]==-4.5 && a[1]==5.25);
}
"""
with TemporaryDirectory() as tmp:
    file=Path(tmp)/'crt.cpp'
    file.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2',file,'-o',file.with_suffix('')],check=True)
    subprocess.run([file.with_suffix('')],check=True)
print('Omega CRT string search, vector reversal, byte mask and packed doubles OK')
