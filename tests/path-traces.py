"""Exercise each trace exit and slice boundary in the emitted C++ dispatcher."""
from pathlib import Path
import runpy
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import (HOT, PATH_TRACES, army_blocks, trace_cases, region_cases,
                        INFANTRY_PREFIX, INFANTRY_OCCUPANT, INFANTRY_CELL,
                        INFANTRY_NEXT, INFANTRY_END, register_trace, LOOKAHEAD, repeat_trace)

from types import SimpleNamespace

experiment = runpy.run_path(str(root/'tests/infantry-branches.py'))
traces = PATH_TRACES + experiment['BRANCHES']
parts = {'path.cpp':sorted({pc for trace in traces for pc in trace})}
config = SimpleNamespace(army_blocks=army_blocks, ARMY_TRACES=())
experiment['install'](config)
assert config.ARMY_TRACES == experiment['BRANCHES']
hot = HOT | config.army_blocks(parts)
source = ['#include <cassert>', 'struct CPU { int eip, calls, stop; };']
for index, trace in enumerate(traces):
    assert hot.issuperset(trace)
    # Force each possible branch out of the fast path. Any extra call,
    # reordering, or missing call changes the checked PC or call count.
    source.append(f'namespace trace{index} {{')
    # A repeated virtual call can return to a different continuation each time.
    source.append(f"constexpr int sequence[]={{ {','.join(map(str,trace))},0 }};")
    for pc in sorted(set(trace)):
        source.append(f'''void hot_{pc:08x}(CPU *c) {{
            assert(c->eip=={pc} && sequence[c->calls]=={pc});
            c->eip=++c->calls==c->stop ? -1 : sequence[c->calls];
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
# A diamond, a shortcut, a backedge and an unknown return. Only forward
# edges may consume the budget reserved for the longest path (four).
edges = {1:{2,3,5}, 2:{4}, 3:{4}, 4:{2,5}, 5:{99}}
source.append('namespace region { int route;')
for pc, targets in edges.items():
    choices = sorted(targets)
    source.append(f"""void hot_{pc:08x}(CPU *c) {{
        assert(c->eip=={pc});
        int targets[]={{{','.join(map(str, choices))}}};
        c->eip=++c->calls==c->stop ? -1 : targets[route%{len(choices)}];
    }}""")
source.append("""
void test(){
    for(route=0;route<6;++route) for(int stop=1;stop<=5;++stop){
        for(int budget=1;budget<=6;++budget){
            CPU cpu={1,0,stop}, ref=cpu;
            int previous=0, expected=0, i=8192-budget;
            for(;i<8192;++i){
                if(cpu.calls)break;
""" + region_cases(tuple(edges), edges) + """
                hot_00000001(&cpu); previous=1;
            }
            do {
                expected=ref.eip;
                switch(expected){
""" + ''.join(f'case {pc}:hot_{pc:08x}(&ref);break;' for pc in edges) + """
                }
            } while(budget>=4 && ref.eip>expected && ref.eip<=5);
            assert(cpu.calls==ref.calls && cpu.eip==ref.eip);
            assert(previous==expected && i==8192-budget+ref.calls);
        }
    }
}
}""")
# Force a deviation at every position, including each distinct occurrence
# of a repeated helper. Model stores outside the local register file too.
source.append('#include <cstdint>')
routes = [(INFANTRY_PREFIX,), (INFANTRY_OCCUPANT,)]
for n in (1, 3, 5):
    routes.append((INFANTRY_PREFIX,) + (INFANTRY_CELL, INFANTRY_NEXT)*(n-1)
                  + (INFANTRY_CELL, INFANTRY_END))
import hot_blocks
fuse = runpy.run_path(str(root/'tests/trace-getter.py'))['fuse']
variants = [(segments, False) for segments in routes] + [(segments, True) for segments in routes[1:]]
mixed_start=len(variants)
if '--mixed' in sys.argv:
    runpy.run_path(str(root/'tests/mixed-occupants.py'))['install'](hot_blocks, root/'build/standalone-src')
    stationary=INFANTRY_CELL[:-1]+(0x5038c7,)
    self_cell=(0x503453,0x5038cb)
    for cells in ((stationary,), (self_cell,), (self_cell,stationary,INFANTRY_CELL),
                  (stationary,self_cell,stationary)):
        path=(INFANTRY_PREFIX,)
        for cell in cells:
            path+=(cell,INFANTRY_NEXT)
        variants.append((path[:-1]+(INFANTRY_END,),False))
for index, (segments, fused) in enumerate(variants):
    trace = sum(segments, ())
    mixed=index>=mixed_start
    emit=hot_blocks.register_trace if mixed else register_trace
    function, case = emit(segments[0], occupants=len(segments)>1)
    source.append(f'namespace infantry{index} {{')
    source.append('constexpr uint32_t path[]={' + ','.join(map(str,trace)) + ',0};')
    source.append("""
    struct X86 { uint32_t r[8], eip, flags[6], eflags_df, sentinel; };
    unsigned calls, stop, memory;
    void run(X86 *c,uint32_t pc) {
        assert(c->eip==pc && path[calls]==pc);
        c->r[7]+=pc;
        c->flags[5]^=pc;
        memory+=++calls;
        c->eip=calls==stop ? 1 : path[calls];
    }
    """)
    extra=INFANTRY_CELL+(0x5038c7,) if mixed else ()
    for pc in sorted(set(trace + INFANTRY_NEXT + extra)):
        source.append(f'void hot_{pc:08x}(X86 *c) {{run(c,{pc});}}')
    if fused:
        function = fuse(hot_blocks, function)
        source.append("""
        int path_check(X86 *c, uint32_t &last) {
            if(!stop) return 0; // rejected getter, retry with original dispatch
            for(int n=1;n<=33;n++) {
                last=c->eip;
                run(c,last);
                if(c->eip==1) return n;
            }
            return 33;
        }
        """)
    source.append(function)
    if fused:
        start = trace.index(hot_blocks.PATH_CHECK[0])
        source.append(f"""
        void fallback() {{
            X86 cpu{{}};
            cpu.eip=path[0];
            calls=stop=memory=0;
            uint32_t previous=0;
            int i=0;
            for(;i<8192;++i){{
                if(calls)break;
                {case}
                assert(false);
            }}
            assert(calls=={start} && i=={start});
            assert(previous==path[i-1] && cpu.eip==path[i]);
        }}
        """)
    else:
        source.append('void fallback(){}')
    sizes = ','.join(str(len(segment)) for segment in segments)
    reservations=','.join(str(len(INFANTRY_CELL) if mixed and seg[0]==0x503453 else len(seg)) for seg in segments)
    source.append('constexpr unsigned sizes[]={' + sizes + '}, reserves[]={' + reservations + '};')
    source.append(f'constexpr unsigned n={len(trace)};')
    source.append("""
    void test(){
        fallback();
        for(unsigned budget=1;budget<=n+1;budget++)for(stop=1;stop<=n+1;stop++){
            X86 cpu{};
            cpu.eip=path[0]; cpu.r[7]=47; cpu.flags[5]=5;
            cpu.eflags_df=1; cpu.sentinel=123;
            calls=memory=0;
            uint32_t previous=0;
            int i=8192-budget;
            for(;i<8192;++i){
                if(calls)break;
    """ + case + """
                previous=cpu.eip;
                run(&cpu,previous);
            }
            unsigned count=0, index=0;
            for(unsigned size:sizes){
                if(count+reserves[index++]>budget)break;
                count+=size;
            }
            if(!count)count=1;
            if(count>stop)count=stop;
            assert(calls==count && i==8192-budget+count);
            assert(previous==path[count-1] && cpu.eip==(count==stop?1:path[count]));
            assert(memory==count*(count+1)/2);
            unsigned sum=47, flags=5;
            for(unsigned j=0;j<count;++j){ sum+=path[j]; flags^=path[j]; }
            assert(cpu.r[7]==sum && cpu.flags[5]==flags);
            assert(cpu.eflags_df==1 && cpu.sentinel==123);
        }
    }
    }""")
# Exercise all exits over three successive iterations of the movement cost loop.
function, case = repeat_trace(LOOKAHEAD)
source.append('namespace follow { using X86=CPU; using uint32_t=unsigned;')
for pc,after in zip(LOOKAHEAD,LOOKAHEAD[1:]+LOOKAHEAD[:1]):
    source.append(f'''void hot_{pc:08x}(CPU *c){{
        assert(c->eip=={pc});
        c->eip=++c->calls==c->stop ? -1 : {after};
    }}''')
source.append(function)
source.append(f'''void test(){{
    constexpr int length={len(LOOKAHEAD)}, path[]={{{','.join(map(str,LOOKAHEAD))}}};
    for(int budget=1;budget<=3*length+1;++budget)for(int stop=1;stop<=3*length+1;++stop){{
        X86 cpu={{path[0],0,stop}};
        unsigned previous=0;
        int i=8192-budget;
        for(;i<8192;++i){{
            if(cpu.calls)break;
            {case}
            hot_{LOOKAHEAD[0]:08x}(&cpu);
            previous=path[0];
        }}
        int expected=budget<length?1:budget/length*length;
        if(stop<expected)expected=stop;
        assert(cpu.calls==expected && i==8192-budget+expected);
        assert(previous==path[(expected-1)%length]);
        assert(cpu.eip==(stop==expected?-1:path[expected%length]));
    }}
}}
}}''')
source.append('int main(){region::test();follow::test();'+''.join(f'infantry{i}::test();' for i in range(len(variants)))+''.join(f'trace{i}::test();' for i in range(len(traces)))+'}')
with TemporaryDirectory() as tmp:
    test = Path(tmp)/'trace.cpp'
    test.write_text('\n'.join(source))
    subprocess.run(['c++','-std=c++17','-O2',test,'-o',test.with_suffix('')],check=True)
    subprocess.run([test.with_suffix('')],check=True)
print('Path traces: all early exits and dispatch budgets OK')
