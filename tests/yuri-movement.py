"""Compare Yuri's predicted movement paths to the unfused C++ blocks."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import YURI_MOVEMENT, YURI_MOVEMENT_DIGEST, path_bodies, add_paths, omega_blocks, YURI_HOT
from guest_compiler import dispatch_hooks

src = root/'generated/src/yuri/main'
parts = json.loads((src/'manifest.json').read_text())
targets = set().union(*parts.values()) - dispatch_hooks().keys() - (omega_blocks(parts) - YURI_HOT)
paths, bodies = path_bodies(src, parts, targets, YURI_MOVEMENT)
assert len(paths) == len(YURI_MOVEMENT)
assert sha256(''.join(bodies[pc] for pc in sorted(bodies)).encode()).hexdigest() == YURI_MOVEMENT_DIGEST
interiors = {path[1] for path in paths.values()}
assert not path_bodies(src, parts, targets - interiors, YURI_MOVEMENT)[0]
assert not path_bodies(src, parts, targets | {pc+0x5000000 for pc in interiors}, YURI_MOVEMENT)[0]

text = """
#include "x86.h"
#include <cassert>
#include <initializer_list>
static uint8_t memory[0xc00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
unsigned moBudget,moLast;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
"""
for pc, body in bodies.items():
    text += f'void raw_{pc:08x}(X86 *c) {body}\n'
    if pc in paths:
        text += f'void fn_{pc:08x}(X86 *RECOMP_CTX c) {body}\n'
text = add_paths(text, paths, paths, bodies)
text += """
int main(){
    constexpr unsigned sp=1024, unit=2048, other=4096, vt=6400, cell=8192, map=0x87f7e8;
    wr32(map+0x6c,16); wr32(map+0x13c,12288);
    wr32(map+0x104,12); wr32(map+0x108,12);
    wr32(0x51c884,0x51c6e7);
    for(unsigned seed=0;seed<13;++seed)for(unsigned budget=0;budget<=64;++budget){
        memset(memory,0,16384);
        X86 init={};
        init.eflags_df=seed&1; init.eflags_misc=0x202; init.st[1]=1.25;
        init.r[1]=init.r[5]=unit; init.r[4]=sp; init.r[6]=other; init.r[7]=cell;
        wr32(unit,vt); wr32(other,vt);
        wr32(vt+0x1b0,seed==1?0:0x4d9c60);
        wr32(vt+0x184,seed==2?0:0x5b3040); wr32(vt+0x1d4,0x70c5b0);
        wr32(vt+0x2c,0x523340); wr32(vt+0x3c,0x6f9dc0);
        wr32(unit+0xac,seed==3?7:seed==4?~0u:1);
        wr32(unit+0x21c,cell); wr32(other+0x21c,seed==5?unit:cell);
        wr32(other+0x674,9000); wr32(9000,vt); wr32(vt+0x10,seed==6?0:0x75ab30);
        wr32(9000+0x30,seed==7);
        wr32(unit+0x3d5,1); wr32(cell+0x44,~0u); wr16(cell+0x116,0xffff);
        wr32(cell+0x24,1); wr32(12292,seed==8?0:cell);
        wr32(sp+4,cell); wr32(sp+8,seed==9?8:1); wr32(sp+16,cell);
        wr32(sp+0x20,12292); wr32(sp+0x18,seed==10?8:0);
        wr32(other+0x28,1); wr8(cell+0x122,1);
        wr32(other+0x218,seed==12?cell:0);
        static uint8_t initial[16384], result[16384];
        memcpy(initial,memory,sizeof(initial));
"""
for head, path in paths.items():
    # A return from the occupant check uses this slot as flags. The
    # function entry instead takes a cell pointer at the same offset.
    flags = 'wr8(sp+0x13,seed==11?0:0x1c);' if head==0x51c7df else ''
    text += f"""
        {{
            memcpy(memory,initial,sizeof(initial));
            {flags}
            X86 a=init; a.eip=moLast={head}; moBudget=budget;
            X86 b=a;
            fn_{head:08x}(&a);
            assert(moBudget<=budget);
            const unsigned used=budget-moBudget+1;
            if(budget<{len(path)-1}) assert(used==1);
            else if(!seed) assert(used=={len(path)});
            memcpy(result,memory,sizeof(result));
            memcpy(memory,initial,sizeof(initial));
            {flags}
"""
    for i, pc in enumerate(path):
        text += f'if(used>{i}){{assert(b.eip=={pc}); if(used=={i+1})assert(moLast==b.eip); raw_{pc:08x}(&b);}}\n'
    text += """
            assert(!memcmp(result,memory,sizeof(result)));
            assert(!memcmp(&a,&b,sizeof(a)));
        }
"""
text += '}}'
with TemporaryDirectory() as tmp:
    f = Path(tmp)/'movement.cpp'
    f.write_text(text)
    subprocess.run(['c++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('Yuri movement registers, flags, stack, memory and slice boundaries match')
