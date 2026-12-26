"""Compare generated pixel-loop dispatch against single block execution."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import RA2_PIXEL_LOOPS, chained_targets, pixel_cases

src = root/'build/standalone-src/src/ra2/main'
edges = {}
for name, pcs in json.loads((src/'manifest.json').read_text()).items():
    selected = set(pcs).intersection(sum(RA2_PIXEL_LOOPS, ()))
    if selected:
        text = (src/name).read_text()
        for pc in selected:
            start = text.index(f'void fn_{pc:08x}(')
            edges[pc] = sorted(chained_targets(text[start:text.index('\n}', start)], pc, True))

code = ['#include <cassert>', 'struct State {unsigned eip, pattern, calls, stop;};']
for n, loop in enumerate(RA2_PIXEL_LOOPS):
    code.append(f'namespace loop{n} {{')
    for pc in loop:
        targets = ','.join(map(str,edges[pc]))
        assert edges[pc] and len(edges[pc])<=2
        code.append(f"""
        void hot_{pc:08x}(State *c) {{
            assert(c->eip=={pc});
            unsigned targets[]={{ {targets} }};
            unsigned choice=(c->pattern>>(c->calls%16))&1;
            c->eip=++c->calls==c->stop ? 1 : targets[choice%{len(edges[pc])}];
        }}""")
    switch = ''.join(f'case {pc}: hot_{pc:08x}(&ref); break;' for pc in loop)
    dispatch = '\n'.join(pixel_cases(loop,edges))
    code.append(f"""
    void test() {{
        for(unsigned pattern=0;pattern<2048;pattern++)
        for(unsigned budget=1;budget<=48;budget++)
        for(unsigned stop=1;stop<=49;stop++) {{
            State cpu={{{loop[0]},pattern,0,stop}},ref=cpu;
            unsigned previous=0,expected=0,i=8192-budget;
            for(;i<8192;++i){{
                if(cpu.calls)break;
                {dispatch}
                previous=cpu.eip;
                hot_{loop[0]:08x}(&cpu);
            }}
            assert(cpu.calls>0 && cpu.calls<=budget && i==8192-budget+cpu.calls);
            if(budget<{len(loop)}) assert(cpu.calls==1);
            if(cpu.eip=={loop[0]}) assert(budget-cpu.calls<{len(loop)});
            if(cpu.calls<stop && budget>={len(loop)})
                assert(cpu.eip=={loop[0]} || ({' && '.join(f'cpu.eip!={pc}' for pc in loop)}));
            for(unsigned j=0;j<cpu.calls;j++){{
                expected=ref.eip;
                switch(expected){{ {switch} default:assert(false); }}
            }}
            assert(cpu.eip==ref.eip && previous==expected);
        }}
    }}
    }}""")
code.append('int main(){'+''.join(f'loop{i}::test();' for i in range(len(RA2_PIXEL_LOOPS)))+'}')
with TemporaryDirectory() as tmp:
    path=Path(tmp)/'test'
    subprocess.run(['c++','-std=c++17','-O2','-x','c++','-','-o',path],input='\n'.join(code),text=True,check=True)
    subprocess.run([path],check=True)
print('RA2 pixel loops: branch sequences, exits, last PC and budgets OK')
