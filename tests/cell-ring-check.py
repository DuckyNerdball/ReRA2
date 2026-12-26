"""Compare all eight-neighbor masks to the translated guest."""
import json
from pathlib import Path
import runpy
import subprocess
from tempfile import TemporaryDirectory

kit=Path(__file__).resolve().parents[1]/'build/standalone-src'

src=kit/'src/ra2/main'
code=r'''
#include <cassert>
#include <cstdlib>
#include <initializer_list>
#include "x86.h"
static uint8_t memory[0xd00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
static uint32_t active;
void recomp_watch_hit(uint32_t a,uint32_t n,uint64_t){
    assert(a>=active-92 && a+n<=active+28);
}
#define recomp_return(c) ((void)0)
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
#define hot_00548070 fn_00548070
#define hot_00548084 fn_00548084
#define hot_0054808b fn_0054808b
#define hot_005480a5 fn_005480a5
'''
experiment=runpy.run_path(str(Path(__file__).with_name('cell-ring.py')))
points=experiment['verify'](src,json.loads((src/'manifest.json').read_text()))
code+='\n'.join(points.values())+'\n'+experiment['FAST']
code+='void original(X86 *c){for(int i=0;i<47;i++)switch(c->eip){\n'
for pc in sorted(points):
    code+=f'case {pc}: fn_{pc:08x}(c); break;\n'
code+='default:abort();}}\n'+r'''
int main(){
    constexpr uint32_t sp=0x900000,pos=0x50000,table=0x100000;
    active=sp;
    wr32(0x832618,table);
    for(int v=0;v<512;++v){
        bool upper=v>=256;
        unsigned x=1+v%510,y=1+(v*13)%510;
        wr32(pos,(y<<16)|x);
        unsigned center=table+4*(512*y+x);
        int delta[]={-513,-512,-511,-1,1,511,512,513};
        for(int i=0;i<8;i++){
            unsigned cell=0x60000+512*i;
            wr32(center+4*delta[i],cell);
            wr8(cell+(upper?0x140:0x12c),v&(1<<i)?255:0);
        }
        X86 a={};
        for(int j=0;j<8;j++)a.r[j]=v*2345671u+j;
        a.eip=upper?0x6a8d80:0x6a8f50;
        a.r[3]=upper?2:8;a.r[4]=sp;a.r[5]=0;a.r[6]=pos;
        a.eflags_af=v%2;
        X86 b=a,initial=a;
        uint8_t stack[64];
        memset(memory+sp-32,v,64);
        original(&a);
        memcpy(stack,memory+sp-32,64);
        memset(memory+sp-32,v,64);
        assert(cell_ring(&b,upper));
        assert(!memcmp(&a,&b,sizeof(a)));
        assert(!memcmp(stack,memory+sp-32,64));
        for(unsigned addr:{pos,center+4*513,center-4,0x832618u}){
            unsigned old=rd32(addr);
            wr32(addr,0);
            b=initial; X86 backup=b;
            assert(!cell_ring(&b,upper));
            assert(!memcmp(&backup,&b,sizeof(b)));
            assert(!memcmp(stack,memory+sp-32,64));
            wr32(addr,old);
            if(addr==center-4 || addr==0x832618u){
                wr32(addr,sp-8);
                assert(!cell_ring(&b,upper));
                assert(!memcmp(&backup,&b,sizeof(b)));
                assert(!memcmp(stack,memory+sp-32,64));
                wr32(addr,old);
            }
        }
    }
}
'''
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'ring.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',kit/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('512 neighbor masks: registers, stack bytes and guard failures OK')
