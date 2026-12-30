"""Forward branches must preserve the exact state at calls and budget exits."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import branch_regions, widen_branches, chain_transfers

# Two paths join after a variable amount of work. Include a backward jump,
# a nested direct call, an intercepted address and a dynamic return.
src='''#include "x86.h"
#define RECOMP_CTX
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
unsigned moBudget,moLast,moDepth;
void fn_00400010(X86 *RECOMP_CTX c) {
    c->sum+=c->left;
    if(c->left&1) { c->eip = 0x400011u; recomp_jump(c, 0x400030u); return; }
    c->eip = 0x400011u; recomp_jump(c, 0x400020u); return;
}
void fn_00400020(X86 *RECOMP_CTX c) {
    c->sum*=7;
    c->eip = 0x400020u; recomp_jump(c, 0x400030u); return;
}
void fn_00400030(X86 *RECOMP_CTX c) {
    if(!(--c->left)) { c->eip = 0x400031u; recomp_jump(c, 0x400060u); return; }
    if(c->left%5) { c->eip = 0x400032u; recomp_jump(c, 0x400010u); return; }
    c->eip = 0x400033u; recomp_jump(c, 0x400040u); return;
}
void fn_00400040(X86 *RECOMP_CTX c) {
    recomp_call(c, 0x400080u);
    if (c->eip != 0x400041u) return;
    c->eip = 0x400040u; recomp_jump(c, 0x400010u); return;
}
void fn_00400060(X86 *RECOMP_CTX c) {
    __builtin_trap();
}
void fn_00400080(X86 *RECOMP_CTX c) {
    c->sum+=17;
    c->eip=c->dest;
}
'''
pcs={0x400010,0x400020,0x400030,0x400040,0x400060,0x400080}
targets=pcs-{0x400060}
groups=branch_regions(src,pcs,targets,{0x400010})
assert set(groups[0x400010])==targets-{0x400080}
assert not branch_regions(src,pcs,targets|{0x5400010},{0x400010})
assert 0x400030 not in branch_regions(src,pcs,targets-{0x400030},{0x400010})[0x400010]
# Side entries that read the incoming PC or do not enclose a conditional
# jump in braces must keep the ordinary entry. Never fold the hook itself.
read_first=src.replace('c->sum+=c->left;', 'c->sum+=c->eip;')
assert not branch_regions(read_first,pcs,targets,{0x400010})
unbraced=src.replace('if(c->left&1) { ', 'if(c->left&1) ').replace('0x400030u); return; }','0x400030u); return;')
assert not branch_regions(unbraced,pcs,targets,{0x400010})
new=chain_transfers(widen_branches(src,groups),targets)
old=chain_transfers(src,targets)
assert 'goto edge_400030;' in new
test='''
#include <cassert>
int main(){
    for(unsigned n=1;n<100;n++)for(unsigned i=0;i<350;i++)
    for(unsigned dest=0x400041;dest<0x400043;dest++){
        X86 a={0x400010,n,0,dest},b=a;
        ref::moBudget=fast::moBudget=i;
        ref::moLast=fast::moLast=a.eip;
        ref::fn_00400010(&a);
        fast::fn_00400010(&b);
        assert(a.eip==b.eip && a.left==b.left && a.sum==b.sum);
        assert(ref::moBudget==fast::moBudget && ref::moLast==fast::moLast);
        assert(!ref::moDepth && !fast::moDepth);
    }
}
'''
with TemporaryDirectory() as tmp:
    d=Path(tmp)
    (d/'x86.h').write_text('')
    full='struct X86 {unsigned eip,left,sum,dest;};\n'
    for name,body in [('ref',old),('fast',new)]:
        full+='namespace '+name+' {\n'+body+'\n}\n'
    (d/'main.cpp').write_text(full+test)
    subprocess.run(['clang++','-std=c++20','-O2','main.cpp','-o','test'],cwd=d,check=True)
    subprocess.run([d/'test'],check=True)
print('Forward jump, join, call, exit and budget checks passed')
