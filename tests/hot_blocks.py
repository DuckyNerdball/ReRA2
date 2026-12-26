"""Check dispatch accounting without game data."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from hot_blocks import ARMY_TRACES, PATH_TRACES, PATH_LINKS, HOT, MOVEMENT_HOT, specialize, army_blocks
from aot import dispatcher

# Inlining a launch hook would skip its wrapper. Check actual dispatch entries.
profile = sorted(MOVEMENT_HOT)
traced = {pc for trace in ARMY_TRACES + PATH_TRACES for pc in trace}
assert traced <= HOT | army_blocks({'sample.cpp': sorted(traced)})
table = dispatcher(sorted(traced | MOVEMENT_HOT))
assert len(profile) == 525
assert PATH_LINKS.keys() <= MOVEMENT_HOT
assert all(set(targets) <= MOVEMENT_HOT for targets in PATH_LINKS.values())
assert not (army_blocks({}) & MOVEMENT_HOT)
assert (army_blocks({'sample.cpp':profile[:2]}) & MOVEMENT_HOT) == set(profile[:2])
for pc in traced | MOVEMENT_HOT:
    assert f'{{{pc}, fn_{pc:08x}}},' in table

a,b,*rest = sorted(HOT)
main = '''
#include <stdint.h>
struct X86 { uint32_t eip,remaining,eflags_df; };
uint32_t recomp_frame_watch, g_dirty_count, g_watch_len, g_watch_base;
void recomp_jump(X86 *c, uint32_t target) { c->eip = target; }
void recomp_call(X86 *c, uint32_t target) { c->eip = target; }
void recomp_shim_call(X86 *c, uint32_t target) { c->eip = target; }
X86 state;
uint32_t previous;
#define cpu state
int run(){
    for (int i=0; i<8192; ++i) {
        auto pc=cpu.eip;
        struct Block {};
        return pc;
    }
    return 0x20504;
}
'''
main += f'''
int main(){{
    for (unsigned n=1; n<=20000; n+=7){{
        cpu={{{a},n}};
        unsigned count=0;
        while (run()==0x20504){{
            count+=8192;
            if (count>n || cpu.remaining!=n-count || previous!={b}) return 1;
        }}
        if (cpu.remaining || previous!=(n%2?{a}:{b})) return 2;
    }}
}}
'''
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    work=root/'out'
    work.mkdir()
    (root/'x86.h').write_text('extern uint32_t g_watch_len;\nextern uint32_t g_dirty_count;')
    blocks=['#include <setjmp.h>']
    for pc in sorted(HOT):
        target=b if pc==a else a
        blocks.append(f'''void fn_{pc:08x}(X86 *c) {{
    if (!--c->remaining) {{ c->eip=1; return; }}
    recomp_jump(c, 0x{target:x}u);
}}''')
    (root/'part.cpp').write_text('\n'.join(blocks))
    # Yuri uses the browser helper specialization without RA2 addresses.
    specialize(root,{'part.cpp':list(HOT)},main,root,work,set())
    assert 'hot_' not in (work/'main.cpp').read_text()
    assert '#define recomp_jump' in (work/'part.cpp').read_text()
    assert 'static constexpr uint32_t g_dirty_count = 0;' in (work/'x86.h').read_text()
    specialize(root,{'part.cpp':list(HOT)},main,root,work)
    subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
    subprocess.run([work/'test'],check=True)
    # Six does not divide 8192. Exercise partial budgets, every prefix
    # of a predicted trace, and both matching and mismatched successors.
    for trace in ((a,b,a,b,a,b), (a,b,b,a)):
        with patch('hot_blocks.ARMY_TRACES', (trace,)):
            specialize(root,{'part.cpp':list(HOT)},main,root,work)
        assert f'if (i <= {8192-len(trace)})' in (work/'main.cpp').read_text()
        subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
        subprocess.run([work/'test'],check=True)
    # The generic fixture exits from either block with no remaining
    # iterations. An unused third label makes the budget non-divisible.
    for loop in ((a,b), (a,b,rest[0]), (a,)):
        with patch('hot_blocks.PIXEL_LOOPS', (loop,)):
            specialize(root,{'part.cpp':list(HOT)},main,root,work)
        assert f'while(i <= {8192-len(loop)})' in (work/'main.cpp').read_text()
        subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
        subprocess.run([work/'test'],check=True)
    # Verify state writeback on unexpected exits and across slice boundaries.
    loop = (a,b,rest[0])
    digest = sha256(''.join(blocks[1:4]).encode()).hexdigest()
    with patch('hot_blocks.PIXEL_LOOPS', (loop,)), patch('hot_blocks.PIXEL_PCS', set(loop)):
        try:
            specialize(root,{'part.cpp':list(HOT)},main,root,work,pixels=True)
        except ValueError as error:
            assert 'changed Yuri pixel loops' in str(error)
        else:
            raise AssertionError('unreviewed blocks passed the guard')
        with patch('hot_blocks.PIXEL_DIGEST', digest):
            specialize(root,{'part.cpp':list(HOT)},main,root,work,pixels=True)
        assert '__builtin_memcpy(&cpu,&local,bytes)' in (work/'main.cpp').read_text()
        subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
        subprocess.run([work/'test'],check=True)
    # Exercise a predicted virtual receiver, a direct return path and an
    # unexpected receiver. Runtime EIP always wins over the prediction.
    pcs=[0x6ecc07,0x501cb0]
    (root/'part.cpp').write_text("""#include <setjmp.h>
void fn_006ecc07(X86 *c) {
    c->eip=--c->remaining ? 0x501cb0u : 0x1234u;
}
void fn_00501cb0(X86 *c) {
    recomp_call(c, 0x6ecc07u);
}
""")
    probe=main.split('int main()')[0]+"""
int main(){
    cpu={0x6ecc07,4097};
    if(run()!=0x20504 || previous!=0x501cb0 || cpu.remaining!=1) return 1;
    if(run()!=0x1234 || previous!=0x6ecc07 || cpu.remaining!=0) return 2;
}
"""
    parts={'part.cpp':pcs}
    specialize(root,parts,probe,root,work,army_blocks(parts).intersection(pcs))
    code=(work/'main.cpp').read_text()
    for pc in pcs:
        assert f'goto L{pc};' in code
    subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
    subprocess.run([work/'test'],check=True)
    # An indirect getter can return to either call site or an unknown PC.
    # Exercise both direct links and the fallback across a slice boundary.
    pcs=[0x509800,0x503645,0x503813]
    (root/'part.cpp').write_text("""#include <setjmp.h>
void fn_00509800(X86 *c) {
    --c->remaining;
    c->eip=c->remaining ? (c->remaining&1 ? 0x503645u : 0x503813u) : 0x1234u;
}
void fn_00503645(X86 *c) {
    c->eip=0x509800u;
}
void fn_00503813(X86 *c) {
    c->eip=0x509800u;
}
""")
    probe=probe.replace('0x6ecc07','0x509800').replace('0x501cb0','0x503645')
    for enabled in (False,True):
        specialize(root,{'part.cpp':pcs},probe,root,work,set(pcs),path_queries=enabled)
        code=(work/'main.cpp').read_text()
        for pc in pcs[1:]:
            assert (f'goto L{pc};' in code)==enabled
        subprocess.run(['c++','-std=c++17','-O2',work/'main.cpp','-o',work/'test'],check=True)
        subprocess.run([work/'test'],check=True)
print('Hot dispatch exits, previous PC and 8192-block yield OK')
