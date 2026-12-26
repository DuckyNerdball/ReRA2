"""Exercise the experimental dispatcher without requiring any game resources."""
from pathlib import Path
import runpy
import subprocess
from tempfile import TemporaryDirectory

split = runpy.run_path(str(Path(__file__).with_name('dispatch-groups.py')))['split']
# Put the target before its predecessor and include more than one group.
# An inner continue belongs to the pixel loop, not the dispatch loop.
prefix = """
#include <cstdint>
#include <cassert>
struct CPU { unsigned eip; } cpu;
static unsigned previous, count;
uint32_t run(uint32_t millis) {
    for (int i=millis; i<8192; ++i) {
        uint32_t pc=cpu.eip;
        switch(pc){
"""
parts = []
for n in range(103):
    pc = 0x400000 + n
    parts.append(f'case {pc}: L{pc}:')
    if n == 102:
        parts.append(f'previous={pc}; ++count; cpu.eip=0x400000; if(i<8191) {{++i;goto L4194304;}} continue;')
    elif n == 50:
        parts.append(f'do {{previous={pc}; ++count; ++i; if(i<8192) continue;}} while(i<8192); --i; continue;')
    else:
        parts.append(f'previous={pc}; ++count; cpu.eip=0x20000; continue;')
# Both roots reach one shared destination. In separated mode this forces
# an inter-group transfer with one or two blocks left in the slice.
for pc in (0x427814,0x6ecc17):
    parts.append(f'case {pc}: L{pc}:')
    parts.append(f'previous={pc}; ++count; cpu.eip=0x400000; if(i<8191) {{++i;goto L4194304;}} continue;')
suffix = """
        }
        struct Block {};
        return pc;
    }
    return 0x20504;
}
int main() {
    for (unsigned pc: {0u,0x3fffffu,0x400100u,0x800000u,0xffffffffu}) {
        cpu.eip=pc; assert(run(0)==pc && count==0);
    }
    for (unsigned j=0;j<103;++j) {
        count=0; cpu.eip=0x400000+j;
        assert(run(8191)==0x20504 && previous==0x400000+j && count==1);
    }
    count=0; cpu.eip=0x400066;
    assert(run(8190)==0x20504 && previous==0x400000 && count==2);
    count=0; cpu.eip=0x400066;
    assert(run(8189)==0x20000 && count==2);
    for (unsigned root: {0x427814u,0x6ecc17u}) {
        count=0; cpu.eip=root;
        assert(run(8191)==0x20504 && cpu.eip==0x400000 && previous==root && count==1);
        count=0; cpu.eip=root;
        assert(run(8190)==0x20504 && previous==0x400000 && count==2);
        count=0; cpu.eip=root;
        assert(run(8189)==0x20000 && count==2);
    }
    count=0; cpu.eip=0x400032;
    assert(run(8000)==0x20504 && count==192);
}
"""
text = '#include <initializer_list>\n'+prefix+'\n'.join(parts)+suffix
with TemporaryDirectory() as temp:
    exe = Path(temp)/'dispatch'
    for source in (text,split(text),split(text,True)):
        subprocess.run(['c++','-std=c++17','-x','c++','-','-o',exe],input=source,text=True,check=True)
        subprocess.run([exe],check=True)
