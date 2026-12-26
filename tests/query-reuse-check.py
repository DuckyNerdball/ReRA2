"""Verify the diagnostic key against actual translated RA2 call arguments."""
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

root=Path(__file__).resolve().parents[1]
kit=root/'build/standalone-src'
src=kit/'src/ra2/main'
parts=json.loads((src/'manifest.json').read_text())
owner,=[name for name,pcs in parts.items() if 0x427814 in pcs]
text=(src/owner).read_text()
start=text.index('void fn_00427814(')
body=text[start:text.index('\n}',start)+2]
code=r'''
#include <cassert>
#include "x86.h"
static uint8_t memory[0x10000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){assert(false);}
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
'''
code+=Path(__file__).with_name('query-reuse.cpp').read_text()+body
code+=r'''
int main(){
    auto simulate=[](unsigned object,unsigned direction,unsigned result){
        X86 c={};
        c.r[4]=0x6000;c.r[3]=0x1234;c.r[6]=0x2000;c.r[0]=0x76543210;
        wr32(0x6018,direction);wr32(0x6020,0x3000);wr32(0x3000,0x4123);
        wr32(0x6068,object);wr32(object,0x5000);wr32(0x5194,0x503190);
        wr32(0x2030,0x55);wr8(0x2008,0x87);
        reuse_begin(&c); fn_00427814(&c);
        assert(c.eip==0x503190 && c.r[1]==pending.object);
        const auto sp=c.r[4];
        assert(rd32(sp+4)==pending.target && rd32(sp+8)==pending.direction);
        assert(rd32(sp+12)==pending.level && rd32(sp+16)==pending.source);
        assert(rd32(sp+20)==pending.mode);
        c.r[0]=result;reuse_end(&c);
    };
    simulate(0x4000,1,2);simulate(0x4000,2,2);simulate(0x4010,1,3);simulate(0x4000,1,4);
    assert(queryReuse(0)==4 && queryReuse(1)==0 && queryReuse(2)==2 && queryReuse(3)==2);
    assert(queryReuse(5)==1 && queryReuse(6)==1 && queryReuse(8)==2 && queryReuse(9)==2);
    queryReuse(10);simulate(0x4000,1,4);
    assert(queryReuse(0)==1 && !queryReuse(2) && !queryReuse(5));
}
'''
with TemporaryDirectory() as tmp:
    file=Path(tmp)/'probe.cpp'
    file.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',kit/'core/vendor/recomp-kit/runtime',
                    file,'-o',file.with_suffix('')],check=True)
    subprocess.run([file.with_suffix('')],check=True)
print('Query arguments, object separation and tick reset OK')
