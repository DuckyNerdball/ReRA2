"""Check dispatch accounting without game data."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from hot_blocks import ARMY_TRACES, PATH_TRACES, PATH_LINKS, HOT, MOVEMENT_HOT, specialize, army_blocks
from aot import dispatcher, dispatch_hooks
from hot_blocks import chain_transfers, omega_call, OMEGA_PALETTE, FIND_PREFIX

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
        assert '__builtin_memcpy(&state,&local,bytes)' in (work/'main.cpp').read_text()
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


# Ordinary direct transfers can continue within a slice. An import or
# intercepted launch PC must return to the dispatcher. Exact 8192 boundaries
# and both block parities check the source of the last transfer.
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    (root/'x86.h').write_text('struct X86 { unsigned eip, remaining; };')
    text='''#include "x86.h"
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
unsigned moBudget, moLast, moDepth;
void fn_00400001(X86 *c) {
    if (!--c->remaining) { recomp_jump(c, 0x52dc8cu); return; }
    recomp_call(c, 0x400002u);
    if (c->eip != 0x400009u) return;
}
void fn_00400002(X86 *c) {
    if (!--c->remaining) { recomp_jump(c, 0x20504u); return; }
    recomp_jump(c, 0x400001u); return;
}
int main(){
    for(unsigned n=8190;n<=8195;n++){
        X86 c={0x400001,n};
        moLast=c.eip;
        moBudget=8191;
        // The bounded host call stack can unwind into normal dispatch
        // before the end of a slice. Charge the re-entered block as usual.
        fn_00400001(&c);
        while(moBudget && (c.eip==0x400001 || c.eip==0x400002)){
            if(moDepth) return 8;
            --moBudget;
            moLast=c.eip;
            if(c.eip==0x400001) fn_00400001(&c);
            else fn_00400002(&c);
        }
        if(moDepth) return 9;
        unsigned count=n<8192?n:8192;
        if(c.remaining!=n-count || moBudget!=8192-count) return 1;
        if(moLast!=(count%2?0x400001:0x400002)) return 2;
        if(c.eip!=(c.remaining?0x400001:(n%2?0x52dc8c:0x20504))) return 3;
    }
}'''
    linked=chain_transfers(text,{0x400001,0x400002,0x52dc8c}-dispatch_hooks().keys())
    assert linked.count('[[clang::musttail]]')==1
    # A short callee consumes only its executed prefix, with exact-slice
    # termination and ordinary dispatch for a short budget or unknown exit.
    trace=(0x400010,0x400011)
    source='''#include "x86.h"
void (*omegaIndex[0x400000])(X86*);
void indirectJump(X86 *c) {
    unsigned t_=c->eip;
    recomp_jump(c, t_); return;
}
void indirect(X86 *c,unsigned t_) {
    recomp_call(c, t_);
    if (c->eip != 0x400012u) return;
    ++c->remaining;
}
void probe(X86 *c) {
    recomp_call(c, 0x400010u);
    if (c->eip != 0x400012u) return;
    ++c->remaining;
}
void hot_00400010(X86 *c){ c->eip=c->remaining?0x400011u:0x20504u; }
void hot_00400011(X86 *c){ c->eip=0x400012u; }
'''
    stub=chain_transfers(source,set(),[trace]).replace('#include "x86.h"','')
    linked=linked.replace('int main(){', stub+omega_call(trace)+'''
int main(){
    X86 a={0,1};
    omegaIndex[17]=hot_00400011;
    moBudget=1; moLast=99;
    indirect(&a,0x20504); // import
    if(a.eip!=0x20504 || moBudget!=1 || moLast!=99) return 10;
    indirect(&a,0x400010); // unindexed
    if(a.eip!=0x400010 || moBudget!=1 || moLast!=99) return 11;
    moDepth=12;
    indirect(&a,0x400011);
    if(a.eip!=0x400011 || moBudget!=1 || moDepth!=12) return 12;
    moDepth=0;
    indirect(&a,0x400011);
    if(a.remaining!=2 || moBudget!=0 || moDepth || moLast!=0x400011) return 13;
    indirect(&a,0x400011);
    if(a.eip!=0x400011 || a.remaining!=2 || moBudget || moDepth) return 14;
    indirectJump(&a);
    if(a.eip!=0x400011 || moBudget) return 15;
    moBudget=1;
    indirectJump(&a);
    if(a.eip!=0x400012 || moLast!=0x400011 || moBudget || moDepth) return 16;
    a.remaining=1;
    moBudget=1; moLast=99; probe(&a);
    if(a.eip!=0x400010 || moBudget!=1 || moLast!=99) return 4;
    moBudget=2; probe(&a);
    if(a.remaining!=2 || moBudget!=0 || moLast!=0x400011) return 5;
    a.remaining=0; moBudget=2; probe(&a);
    if(a.eip!=0x20504 || moBudget!=1 || moLast!=0x400010) return 6;
''')
    (root/'test.cpp').write_text(linked)
    subprocess.run(['clang++','-std=c++20','-O2',root/'test.cpp','-o',root/'test'],check=True)
    subprocess.run([root/'test'],check=True)


# Leave the last pixel/comparison for normal dispatch, including when a
# transparent span costs fewer blocks than an opaque one.
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    source='''#include <cstdint>
#include <cassert>
struct { uint32_t r[8]; } cpu;
uint8_t pattern;
uint16_t output[8];
uint8_t rd8(unsigned n) { return (pattern>>n)&1 ? n+1 : 0; }
uint16_t rd16(unsigned p) { return p+32; }
void wr16(unsigned p,uint16_t v) { output[p/2-1]=v; }
uint32_t rd32(unsigned p) { return p/4; }
int main() {
    for(int initial=8160;initial<8192;++initial) {
        for(unsigned mask=0;mask<256;++mask){
            int i=initial;
            pattern=mask;
            cpu={}; cpu.r[1]=8; cpu.r[2]=0xabcdfedc;
            for(auto &word:output)word=0x4321;
''' + OMEGA_PALETTE + '''
            unsigned n=cpu.r[6],dx=0xfedc;
            assert(n<8 && cpu.r[1]==8-n && cpu.r[7]==2*n);
            assert(i<8192 && (n==7 || i>8188));
            int used=0;
            for(unsigned j=0;j<8;++j){
                unsigned v=rd8(j);
                bool write=j<n && v;
                if(j<n)used+=v?3:2;
                if(write)dx=rd16(2*v);
                assert(output[j]==(write?dx:0x4321));
            }
            assert(i==initial+used && cpu.r[2]==(0xabcd0000u|dx));
            assert(cpu.r[0]==(n?rd8(n-1):0));
        }
        for(unsigned match=0;match<=8;++match){
            int i=initial;
            cpu={}; cpu.r[2]=8; cpu.r[6]=match;
''' + FIND_PREFIX + '''
            unsigned n=cpu.r[0];
            assert(n<8 && n<=match && cpu.r[1]==4*n && i==initial+2*n);
            assert(i<8192 && (n==match || n==7 || i>8189));
        }
    }
}'''
    (root/'test.cpp').write_text(source)
    subprocess.run(['c++','-std=c++17','-O2',root/'test.cpp','-o',root/'test'],check=True)
    subprocess.run([root/'test'],check=True)
