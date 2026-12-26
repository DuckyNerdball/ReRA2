"""Exercise each trace exit and slice boundary in the emitted C++ dispatcher."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import HOT, PATH_TRACES, army_blocks, trace_cases

parts = {'path.cpp':sorted({pc for trace in PATH_TRACES for pc in trace})}
hot = HOT | army_blocks(parts)
source = ['#include <cassert>', 'struct CPU { int eip, calls, stop; };']
for index, trace in enumerate(PATH_TRACES):
    assert hot.issuperset(trace)
    # Force each possible branch out of the fast path. Any extra call,
    # reordering, or missing call changes the checked PC or call count.
    source.append(f'namespace trace{index} {{')
    for pc, next_pc in zip(trace, trace[1:] + (0,)):
        source.append(f'''void hot_{pc:08x}(CPU *c) {{
            assert(c->eip=={pc});
            c->eip=++c->calls==c->stop ? -1 : {next_pc};
        }}''')
    source.append(f'''void test(){{
        constexpr int length={len(trace)};
        constexpr int pc[]={{ {','.join(map(str,trace))} }};
        for(int budget=1; budget<=length+1; ++budget){{
            for(int stop=1; stop<=length+1; ++stop){{
                CPU cpu={{pc[0],0,stop}};
                int i=8192-budget,previous=0;
                for(;i<8192;++i){{
                    if(cpu.calls)break;
                    switch(cpu.eip){{
                    case {trace[0]}:
                        {chr(10).join(trace_cases(trace))}
                        hot_{trace[0]:08x}(&cpu);
                        previous=pc[0];
                        continue;
                    }}
                }}
                int expected=budget<length?1:(stop<length?stop:length);
                assert(cpu.calls==expected && previous==pc[expected-1]);
                assert(i==8192-budget+expected);
                assert(cpu.eip==(stop==expected?-1:(expected==length?0:pc[expected])));
            }}
        }}
    }}
    }}''')
source.append('int main(){'+''.join(f'trace{i}::test();' for i in range(len(PATH_TRACES)))+'}')
with TemporaryDirectory() as tmp:
    test = Path(tmp)/'trace.cpp'
    test.write_text('\n'.join(source))
    subprocess.run(['c++','-std=c++17','-O2',test,'-o',test.with_suffix('')],check=True)
    subprocess.run([test.with_suffix('')],check=True)
print('Path traces: all early exits and dispatch budgets OK')
