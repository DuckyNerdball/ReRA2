"""Test generated graph dispatch independently of Wasm and game assets."""
from pathlib import Path
import runpy
import subprocess
from tempfile import TemporaryDirectory

mod=runpy.run_path(str(Path(__file__).with_name('query-graph.py')))
start=0x503190
# Two callers share a leaf, including a loop over the second call.
paths=[(start,10,30,11,20,30,21,20,30,21,22),(start,10,30,11,22)]
actions={start:'MOV',10:'CALL',11:'JNE',20:'CALL',21:'JNE',22:'RET',30:'RET'}
edges=mod['graph'](paths,actions)
assert ((10,),30) in edges and ((20,),30) in edges
body,reserve=mod['emit'](edges)
assert reserve==8
source='''
#include <cassert>
#include <cstdint>
struct X86 { uint32_t eip, visits, stop, leaf, backedge_count; };
'''
for pc in actions:
    source+=f'''void hot_{pc:08x}(X86 *c) {{
        assert(c->eip=={pc});
        ++c->visits;
        if(c->visits==c->stop){{ c->eip=999; return; }}
        switch(c->eip){{
        case {start}: c->eip=10; break;
        case 10: case 20: c->leaf=c->eip+1; c->eip=30; break;
        case 30: c->eip=c->leaf; break;
        case 11: case 21: ++c->backedge_count; c->eip=c->visits<500?20:22; break;
        default: c->eip=777;
        }}
    }}
'''
source+=body+'''
int main(){
    for(unsigned stop=0;stop<510;++stop)for(int budget=8;budget<520;++budget){
        X86 s={0x503190,0,stop,0,0};
        uint32_t last=0;
        int n=query_graph(&s,last,budget);
        assert(n<=budget && s.visits==n);
        if(s.eip==999)assert(n==stop);
        else if(s.eip==777)assert(last==22 && n>=500 && (!stop || stop>n));
        else assert(last==21 && s.eip==20 && n+4>budget);
    }
}
'''
with TemporaryDirectory() as tmp:
    out=Path(tmp)/'query'
    subprocess.run(['c++','-std=c++17','-O2','-x','c++','-','-o',out],input=source,text=True,check=True)
    subprocess.run([out],check=True)
print('Query graph shared calls, loop budgets and early exits OK')
