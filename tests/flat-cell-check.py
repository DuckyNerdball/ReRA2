"""Compare the experimental flat prefix to all 48 unmodified guest blocks."""
import json
from pathlib import Path
import runpy
import subprocess
import sys
from tempfile import TemporaryDirectory

kit=Path(__file__).resolve().parents[1]/'build/standalone-src'
sys.path.insert(0,str(kit/'tools'))
import hot_blocks as h

src=kit/'src/ra2/main'
code=r'''
#include <cassert>
#include <cstdlib>
#include "x86.h"
static uint8_t memory[0xd00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
static uint32_t active;
void recomp_watch_hit(uint32_t a,uint32_t n,uint64_t){
    assert(a>=active-92 && a+n<=active+12);
}
#define recomp_return(c) ((void)0)
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
#define hot_00503441 fn_00503441
'''
for name,pcs in json.loads((src/'manifest.json').read_text()).items():
    selected=set(h.INFANTRY_PREFIX).intersection(pcs)
    if selected:
        text=(src/name).read_text()
        for pc in sorted(selected):
            start=text.index(f'void fn_{pc:08x}(')
            code+=text[start:text.index('\n}',start)+2]+'\n'
code+=runpy.run_path(str(Path(__file__).with_name('flat-cell.py')))['FAST']
code+='void original(X86 *c){\n'
for pc in h.INFANTRY_PREFIX:
    code+=f'assert(c->eip=={pc}); fn_{pc:08x}(c);\n'
code+='}\n'+r'''
int main(){
    const uint32_t obj=0x20000,cell=0x30000,src=0x40000,vt=0x50000,other=0x60000,
                   map=0x8324e0, cells=0x100000;
    wr32(obj,vt);wr32(vt+0x198,0x4c8730);wr8(obj+0x32d,1);
    wr32(cell+0x44,-1);wr16(cell+0x116,0xffff);wr16(other+0x116,0x8000);
    wr32(map+0x138,cells);wr32(map+0xf0,16);wr32(map+0xf8,2);
    wr32(map+0xfc,1);wr32(map+0x100,120);wr32(map+0x104,180);
    for(unsigned i=0;i<8192;i++){
        uint32_t entry=0x900000+4*i,dir=i%8,level=i%128,dx=(i%3)-1,dy=(i%5)-2;
        memset(memory+entry-128,i,160);
        wr32(entry+4,cell);wr32(entry+8,dir);wr32(entry+12,level);wr32(entry+16,src);
        wr8(cell+0x11b,level);wr32(cell+0x124,i);wr32(cell+0x54,i*34567);
        wr16(cell+0x24,100);wr16(cell+0x26,95);wr32(cell+0xe4,i?i*2345671u:0);
        wr16(0x851a70+4*(dir^4),dx);wr16(0x851a72+4*(dir^4),dy);
        wr32(cells+4*((95+dy)*512+100+dx),other);
        X86 state={};
        for(int j=0;j<8;j++)state.r[j]=i*789123u+j;
        state.r[1]=obj;state.r[4]=entry;state.eip=0x503190;
        state.eflags_af=state.eflags_df=1;
        uint8_t initial[160],expected[160];
        memcpy(initial,memory+entry-128,160);
        X86 ref=state;
        active=entry;
        g_watch_len=sizeof(memory);
        original(&ref);
        memcpy(expected,memory+entry-128,160);
        memcpy(memory+entry-128,initial,160);
        assert(flat_cell(&state));
        assert(!memcmp(&ref,&state,sizeof(state)));
        assert(!memcmp(expected,memory+entry-128,160));
        g_watch_len=0;
        auto reject=[&](uint32_t a,uint32_t bad){
            uint32_t saved=rd32(a);wr32(a,bad);
            X86 before=state;before.r[4]=entry;before.r[1]=obj;before.eip=0x503190;
            X86 test=before;
            memcpy(initial,memory+entry-128,160);
            assert(!flat_cell(&test));
            assert(!memcmp(initial,memory+entry-128,160) && !memcmp(&test,&before,sizeof(test)));
            wr32(a,saved);
        };
        wr32(entry+8,dir);
        reject(entry+8,8);reject(entry+4,entry-64);reject(entry+16,entry-4);
        reject(cell+0x140,256);reject(src+0x140,256);reject(cell+0x44,0);
        reject(vt+0x198,0);reject(map+0x138,entry-1024);reject(map+0x104,0);
        reject(0xa40774,1);reject(cell+0x11c,1);reject(obj+0x32d,0);
        reject(map+0xfc,200);reject(map+0x100,0);reject(map+0xf8,120);
        reject(cells+4*((95+dy)*512+100+dx),entry-40);
        reject(other+0x116,0);reject(entry+12,level+1);
    }
}
'''
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'flat.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',kit/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('Flat infantry prefix: registers, stack bytes and guard failures OK')
