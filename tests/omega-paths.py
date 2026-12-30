"""Compare inlined MO calls with individual blocks, including early returns."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import BYTE_TAIL, OMEGA_PATHS, add_paths, path_bodies

kit = Path(sys.argv[1]).resolve() if len(sys.argv)>1 else root/'generated'
core = root/'core' if kit==root/'generated' else kit/'core'
src = kit/'src/omega/main'
parts = json.loads((src/'manifest.json').read_bytes())
targets = set().union(*parts.values())
paths, bodies = path_bodies(src, parts, targets)
assert len(paths) == len(OMEGA_PATHS)
_, byte_steps = path_bodies(src,parts,targets,(BYTE_TAIL,))
assert set(byte_steps)==set(BYTE_TAIL)
bodies.update(byte_steps)
# Ignore paths that include a custom dispatch entry or an Ares override.
interiors = {path[1] for path in paths.values()}
assert not path_bodies(src, parts, targets - interiors)[0]
assert not path_bodies(src, parts, targets | {pc+0x5000000 for pc in interiors})[0]
source = """
#include "x86.h"
#include <cassert>
#include <initializer_list>
static uint8_t memory[0xc00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
unsigned moBudget,moLast;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
"""
heads, cases, ends = [], [], []
for pc,body in bodies.items():
    source += f'void raw_{pc:08x}(X86 *RECOMP_CTX c) {body}\n'
    cases.append(f'case {pc}: fn_{pc:08x}(&b); break;')
    if pc in paths:
        ends.append(f'case {pc}: assert(moLast=={paths[pc][-1]}u); break;')
        heads.append(f'case {pc}: opt_{pc:08x}(&a); break;')
        source += f'void fn_{pc:08x}(X86*);\nvoid fn_{pc:08x}(X86 *RECOMP_CTX c) {body}\n'
# Include a forward declaration just like the real chain generator.
code = add_paths(source, paths, paths, bodies)
code = code.replace('void fn_', 'void opt_').replace('void raw_', 'void fn_')
code += 'int main(){for(unsigned pc:{'+','.join(str(k)+'u' for k in paths)+'}){'
code += """
for(unsigned budget=0;budget<=127;++budget)for(unsigned seed=0;seed<16;seed++){
    memset(memory,0,16384);
    const unsigned obj=2048, target=6144, sp=1024;
    X86 a={}; a.eflags_df=seed&1; a.eflags_misc=0x202; a.eip=pc; a.r[1]=a.r[6]=obj; a.r[4]=sp; a.r[5]=target;
    wr32(obj,8192); wr32(8192+0xc4,0x41c010); wr32(8192+0x48,0x5f65a0);
    wr32(sp,0x725a3d); wr32(sp+4,target); wr32(sp+8,seed!=1);
    wr32(obj+0xe8,1); wr32(obj+0xe4,4096);
    wr32(8192+0xac,0x41be00);
    wr32(obj+0x470,8464); wr32(8464+0x10,0x4e0550);
    wr32(obj+0x66c,8672); wr32(8672+0x10,0x45a610);
    if(pc==0x44ea15) a.r[0]=4;
    if(pc==0x44e904) {
        wr32(target,9216); wr32(target+4,9000); wr32(9000+0xc,0x410210);
        wr32(9216+0x2c,seed==8?0x46b550:0x426580);
    }
    if(pc==0x422bc0)wr32(8192+0x48,seed==8?0x5f65a0:0x422be0);
    if(seed==9)wr32(obj+0xcc,4096);
    wr32(obj+0x9c,113); wr32(obj+0xa0,131); wr32(obj+0xa4,137);
    wr32(obj+0x520,4096); wr32(obj+0x304+4*seed,target);
    if(seed==2)wr32(obj+0x34,target);
    if(seed==3)wr32(obj+0x114+4,4096);
    if(seed==4)wr32(obj+0x1d8,1);
    if(seed==5)wr32(obj+0x2d4,target);
    if(seed==6)wr32(obj+0xe8,2);
    if(seed==7)wr32(8192+0x48,0x410210);
    if(pc==0x4115f0 || pc==0x7bae60 || pc==0x7569f6){
        a.r[5]=0;
        wr32(obj+4,4);wr32(obj+0x10,seed==1?1:2);wr32(obj+0x14,seed==2?0:12288);
        wr32(8192+0x28,seed==3?0xabcdef:0x7bae60);
        wr32(8192+0x5c,seed==4?0xabcdef:0x4115f0);
        wr32(8192+0x60,seed==5?0xabcdef:0x411570);
        wr32(8192+0x70,seed==6?0xabcdef:0x411630);
        wr32(8192+0x74,seed==7?0xabcdef:0x411640);
        wr32(8192+0x7c,seed==8?0xabcdef:0x411540);
        wr32(sp+4,pc==0x4115f0?0:target);wr32(sp+8,0);
        wr32(sp+0x48,target+8);wr32(target+8,seed==9?-1:0);
        wr32(sp+0x1c,obj);wr32(sp+0x20,2);
        wr16(12288,0x1342);wr16(12290,0x3456);
    }
    wr32(0xb2ff78,0xabcddcba);
    static uint8_t initial[16384], result[16384];
    memcpy(initial,memory,sizeof(initial));
    X86 b=a; moLast=pc; moBudget=budget;
    switch(pc){
""" + '\n'.join(heads) + """
    }
    assert(moBudget<=budget);
    if(seed==15 && budget==127)switch(pc){
""" + '\n'.join(ends) + """
    }
    if(seed==1 && budget==127){
        if(pc==0x7bae60)assert(moLast==0x7baea8 && a.r[0]==0x42);
        if(pc==0x7569f6)assert(moLast==0x756a62);
    }
    const auto pair=rd32(0xb2ff78);
    wr32(0xb2ff78,0xabcddcba);
    memcpy(result,memory,sizeof(result));
    memcpy(memory,initial,sizeof(initial));
    for(unsigned i=0;i<=budget-moBudget;++i){
        if(i==budget-moBudget)assert(moLast==b.eip);
        switch(b.eip){
""" + '\n'.join(cases) + """
        default:assert(false);
        }
    }
    assert(pair==rd32(0xb2ff78));
    assert(!memcmp(result,memory,sizeof(result)));
    assert(!memcmp(&a,&b,sizeof(a)));
}}}
"""
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'paths.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',core/'vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('MO predicted paths match registers, flags, stack, memory, budget and last PC')
