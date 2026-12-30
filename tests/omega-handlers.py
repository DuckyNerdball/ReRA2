"""Run the folded MO callback bridge against the same single-block guest."""
from pathlib import Path
import json
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import SHORT_HANDLERS, chain_hooks, chain_transfers, inline_handlers, path_bodies, short_handlers

src = root/'generated/src/omega/main'
parts = json.loads((src/'manifest.json').read_text())
targets = set().union(*parts.values())
bridge = (src/'extension.cpp').read_text()
bindings = [tuple(map(int,row)) for row in re.findall(r'^\{(\d+),(\d+)\},',bridge,re.M)]
handlers = short_handlers(src,parts,targets)
paths,blocks = path_bodies(src,parts,targets,SHORT_HANDLERS)
assert len(handlers)==len(paths)==len(SHORT_HANDLERS)
assert not short_handlers(src,parts,targets-set(paths))
assert not short_handlers(src,parts,targets|{pc+0x5000000 for pc in paths})
sites = {s:i for i,(s,e) in enumerate(bindings) if e in handlers}
assert len(sites)==len(paths)
# Stop both copies on return from the bridge. The actual alias or next
# callback must be pending, even on the last block of a scheduler slice.
unit = """
#include "x86.h"
#include <cassert>
#include <initializer_list>
uint8_t memory[16384],initial[16384],after[16384];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
unsigned moBudget,moLast,moDepth;
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
void omegaEnter(X86*,unsigned);
"""
cases = ['case 0x20520:fn_00020520(&b);break;']
start = []
for site,i in sites.items():
    unit+=f'void fn_{site:08x}(X86 *c) {{ omegaEnter(c,{i}); }}\n'
    cases.append(f'case {site}:omegaEnter(&b,{i});break;')
    start.append(f'case {site}:fn_{site:08x}(&a);break;')
for pc,body in blocks.items():
    unit+=f'void fn_{pc:08x}(X86 *RECOMP_CTX c) {body}\n'
    cases.append(f'case {pc}:ref_{pc:x}(&b);break;')
unit=chain_hooks(unit,targets,[e for _,e in bindings])
unit=chain_transfers(unit,set(blocks))
unit=inline_handlers(unit,bridge,handlers)
assert unit.count('local_enter(c,')==len(sites)
unit+=''.join(f'void ref_{pc:x}(X86 *c) {body}\n' for pc,body in blocks.items())
unit+=r"""
int main(){
    for(unsigned site:{@SITES@})for(unsigned seed=0;seed<32;seed++)
    for(unsigned depth:{0,11,12})for(unsigned budget=0;budget<12;budget++){
        memset(memory,0,sizeof(memory));
        constexpr unsigned sp=1024,obj=2048,type=8192,target=9000;
        X86 a={};
        for(unsigned i=0;i<8;i++)a.r[i]=100+i;
        a.eip=site;a.r[1]=a.r[6]=obj;a.r[4]=sp;a.r[7]=target;
        x86_set_eflags(&a,seed*0x1020304u);
        wr32(sp+4,seed&1);wr32(sp+40,seed&2);
        wr32(obj+0xef0,seed&4?127:1);wr32(obj+0xe24,type);
        wr32(type+20,443);wr32(type+24,333);
        wr8(obj+0x1570,seed&8);wr32(obj+0x2c0,seed&8?target:0);
        wr32(obj+0x2d0,seed&16?type:0);wr32(type+36,seed&8?target:0);
        X86 b=a;
        memcpy(initial,memory,sizeof(memory));
        moBudget=budget;moLast=site;moDepth=depth;
        switch(site){@START@}
        assert(moDepth==depth && moBudget<=budget);
        if(depth==12 || !budget)assert(moLast==site);
        else if(budget>=8)assert(moLast==0x20520);
        memcpy(after,memory,sizeof(memory));
        memcpy(memory,initial,sizeof(memory));
        for(unsigned i=0;i<=budget-moBudget;i++){
            if(i==budget-moBudget)assert(moLast==b.eip);
            switch(b.eip){@REF@ default:assert(false);}
        }
        assert(!memcmp(&a,&b,sizeof(a)));
        assert(!memcmp(after,memory,sizeof(memory)));
    }
}
""".replace('@SITES@',','.join(map(str,sites))).replace('@START@',''.join(start)).replace('@REF@',''.join(cases))
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'handlers.cpp'
    f.write_text(unit)
    subprocess.run(['clang++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',
                    f,src/'extension.cpp','-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('MO callback snapshots, redirects, stack, flags, depth and budgets OK')
