"""Compare SUNLIGHT pixel loops with individual translated blocks."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import OMEGA_PIXEL_LOOPS, OMEGA_PIXEL_PCS, OMEGA_PIXEL_DIGEST
from hot_blocks import chained_targets, omega_blocks, pixel_function, pixel_prefix

kit = root/'generated'
src = kit/'src/omega/main'
parts = json.loads((src/'manifest.json').read_text())
assert omega_blocks(parts).issuperset(OMEGA_PIXEL_PCS)
for pc in OMEGA_PIXEL_PCS:
    # An extension hook at any entry disqualifies the whole trace.
    assert omega_blocks({'blocks':[*OMEGA_PIXEL_PCS,pc+0x5000000]}).isdisjoint(OMEGA_PIXEL_PCS)

bodies = {}
for name, pcs in parts.items():
    if OMEGA_PIXEL_PCS.intersection(pcs):
        text = (src/name).read_text()
        for pc in OMEGA_PIXEL_PCS.intersection(pcs):
            start = text.index(f'void fn_{pc:08x}(')
            bodies[pc] = text[start:text.index('\n}',start)+2]
raw = ''.join(bodies[pc] for pc in sorted(bodies))
assert sha256(raw.encode()).hexdigest()==OMEGA_PIXEL_DIGEST
edges = {pc:chained_targets(body,pc,False) for pc,body in bodies.items()}
code = r"""
#include <cassert>
#include "x86.h"
static uint8_t memory[4096], initial[4096], result[4096];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_jump(c,t) ((c)->eip=(t))
""" + raw.replace('void fn_', 'void hot_')
code += 'void one(X86 &cpu) { switch(cpu.eip){\n'
for pc in sorted(bodies):
    code += f'case {pc}: hot_{pc:08x}(&cpu);break;\n'
code += 'default:assert(false);}}\n'
assert pixel_prefix(OMEGA_PIXEL_LOOPS[1],bodies)
helpers = [pixel_function(loop,edges,pixel_prefix(loop,bodies)) for loop in OMEGA_PIXEL_LOOPS]
for function, _ in helpers:
    code += function+'\n'
code += 'int run(X86 &cpu, int i, unsigned &previous) {for(;i<8192;++i){switch(cpu.eip){\n'
for loop, (_, case) in zip(OMEGA_PIXEL_LOOPS,helpers):
    code += f'case {loop[0]}:\n{case}\n'
    for pc in loop[1:]:
        code += f'case {pc}:\n'
    code += 'previous=cpu.eip;one(cpu);break;\n'
code += r"""
default:return i;
}}return i;}
int main(){
    for(unsigned head:{0x7def2du,0x49185eu}){
        for(int mask=0;mask<256;++mask){
            X86 start={};
            start.eip=head;
            start.r[0]=0x98765432;
            start.r[4]=512;
            start.r[5]=768;
            start.r[6]=1024;
            start.r[7]=2048;
            memset(memory,0xa5,sizeof(memory));
            if(head==0x7def2d){
                wr32(768-4,8);
                wr32(768-24,0);
            }else{
                start.r[2]=1024;
                start.r[6]=2048;
                start.r[7]=8;
                wr32(768+4,3072);
            }
            for(int j=0;j<16;j++)
                memory[1024+j]=(mask>>(j%8))&1 ? j+1 : 0;
            memcpy(initial,memory,sizeof(memory));
            for(int i=8150;i<8192;++i){
                memcpy(memory,initial,sizeof(memory));
                X86 a=start,b=start;
                unsigned last=0;
                int end=run(a,i,last);
                assert(end>i && end<=8192);
                memcpy(result,memory,sizeof(memory));
                memcpy(memory,initial,sizeof(memory));
                for(int j=i;j<end;j++){
                    if(j+1==end)assert(last==b.eip);
                    one(b);
                }
                assert(!memcmp(memory,result,sizeof(memory)));
                assert(!memcmp(&a,&b,sizeof(a)));
            }
        }
    }
}
"""
with TemporaryDirectory() as tmp:
    f = Path(tmp)/'pixels.cpp'
    f.write_text('#include <initializer_list>\n'+code)
    subprocess.run(['c++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('Omega pixel loops match single-block CPU, memory, last PC and budgets')
