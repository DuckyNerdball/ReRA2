"""Compare compiled movement paths with single-block dispatch."""
from hashlib import sha256
import json
from pathlib import Path
import runpy
import re
import subprocess
from tempfile import TemporaryDirectory

kit=Path(__file__).resolve().parents[1]/'build/standalone-src'

src=kit/'src/ra2/main'
code=r'''
#include <cassert>
#include <cstdlib>
#include "x86.h"
static uint8_t memory[0xd00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
static uint32_t active;
void recomp_div_error(X86*,uint32_t){abort();}
void recomp_watch_hit(uint32_t a,uint32_t n,uint64_t){
    assert(a>=active-128 && a+n<=active+128);
}
#define recomp_return(c) ((void)0)
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
'''
mod=runpy.run_path(str(kit.parents[1]/'tools/hot_blocks.py'))
parts=json.loads((src/'manifest.json').read_text())
points=mod['cost_blocks'](parts)
bodies={}
for name,pcs in parts.items():
    if points.intersection(pcs):
        text=(src/name).read_text()
        for pc in sorted(points.intersection(pcs)):
            start=text.index(f'void fn_{pc:08x}(')
            bodies[pc]=text[start:text.index('\n}',start)+2].replace('void fn_', 'void hot_')
body,first,loop=mod['movement_cost'](bodies)
raw=''.join(bodies[p] for p in sorted(bodies)).replace('void hot_', 'void fn_')
assert sha256(raw.encode()).hexdigest()==mod['COST_DIGEST']
# Verify the physical x87 slot bound on every edge, including loop re-entry.
depths={}
todo=[(mod['COST_HEAD'],0)]
while todo:
    pc,depth=todo.pop()
    if pc in depths:
        assert depths[pc]==depth,hex(pc)
        continue
    depths[pc]=depth
    for op in re.findall(r'\b(?:fpush|fdrop|ST|fset)\(c[,)](?: [0-7])?',bodies[pc]):
        if op.startswith('fpush'):
            depth+=1
        elif op.startswith('fdrop'):
            depth-=1
        else:
            assert depth==1 and op.endswith(' 0'),(hex(pc),op)
        assert 0<=depth<=1,hex(pc)
    targets={int(x,16) for x in re.findall(r'recomp_(?:call|jump)\(c, 0x([0-9a-f]+)u\)',bodies[pc])}
    # recomp_call only sets EIP. A direct call cannot also jump straight
    # to its return address in the same block.
    direct=re.search(r'recomp_call\(c, 0x([0-9a-f]+)u\)',bodies[pc])
    if direct:
        targets={int(direct[1],16)}
    if pc in mod['COST_VIRTUAL']:
        targets.add(mod['COST_VIRTUAL'][pc])
    if 'recomp_return(c)' in bodies[pc]:
        targets.add(mod['COST_RETURN'].get(pc,0x4271b4 if pc>=0x4b8be0 else 0x42786c))
    todo.extend((t,depth) for t in targets if t in bodies)
assert depths[0x42786c]==1 and depths[0x427166]==0
code+='\n'.join(bodies.values())+'\n'+body
code+='\nvoid step(X86 *c){switch(c->eip){\n'
for pc in bodies:
    code+=f'case {pc}: hot_{pc:08x}(c);break;\n'
code+='default:abort();}}\n'
code+=f'constexpr int reserve={first};\n'
code+=r'''
int main(){
    constexpr uint32_t sp=0x900000, obj=0x30000, cell=0x40000, vt=0x50000,
                       base=0x60000, table=0x100000;
    active=sp;
    wr32(base,cell); wr32(base+0x104,0x3f800000);
    wr32(0x832618,table); wr32(table+4*(512*12+14),cell);
    wr32(obj,vt); wr32(obj+0x88,14*256); wr32(obj+0x8c,12*256);
    wr32(obj+0x46c,0x3ff00000);
    wr32(cell+0xe4,obj); wr32(cell+0xe8,obj);
    wr32(0x7cf0bc+8,0x40200000);
    int longest=0;
    bool backedge=false, indirect=false, complete=false;
    for(unsigned variant=0;variant<512;variant++){
        wr32(vt+0x1a0,variant&1?0x41b320:0x500123);
        wr8(obj+0x14,variant&2?4:0);
        wr32(base+0x13c,variant&128?1:variant&4?2:0);
        wr32(cell+0x140,variant&8?0x40000:0);
        wr16(obj+0x2f4,variant&16?10:0);
        wr32(obj+0x2f0,100);
        for(int budget=reserve;budget<=240;budget++){
            uint8_t init[256],actual[256];
            memset(memory+sp-128,0,256);
            wr32(sp+0x20,base);wr32(sp+0x24,base);
            wr32(sp+0x18,variant&32?8:3);wr8(sp+0x60,variant&64?1:0);
            memcpy(init,memory+sp-128,256);
            X86 a={};
            a.r[0]=variant%5==0?1:2;a.r[4]=sp;a.r[6]=base+0x100;a.eip=0x427837;
            a.fpu_top=(variant+budget)%8;
            a.fpu_tag=variant&256?0xffff:variant*313;
            a.fpu_sw=variant*17;a.fpu_cw=0x37f | ((budget%4)<<10);
            a.eflags_df=1;a.eflags_misc=0x202;
            for(unsigned k=0;k<8;k++){
                a.st[k]=k+0.125;
                a.st_bits[k]=0xffffffffffff0000ull+k;
                a.st_exact[k]=1;
            }
            X86 b=a;
            uint32_t last=0;
            int n=movement_cost(&b,last,budget);
            assert(n>0 && n<=budget);
            if(n>longest)longest=n;
            if(b.eip==0x427166)backedge=true;
            if(b.eip==0x500123)indirect=true;
            if(last==0x4278c7)complete=true;
            memcpy(actual,memory+sp-128,256);
            memcpy(memory+sp-128,init,256);
            for(int i=0;i<n;i++){
                if(i==n-1)assert(a.eip==last);
                step(&a);
            }
            assert(!memcmp(&a,&b,sizeof(a)));
            assert(!memcmp(actual,memory+sp-128,256));
        }
    }
    assert(longest>=150 && backedge && indirect && complete);
}
'''
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'cost.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',kit/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('Movement dispatch, x87 state, stack and budgets OK')
