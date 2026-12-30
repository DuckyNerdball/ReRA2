"""Compare palette/depth rows with the original single-block dispatch."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import DEPTH_ROWS, PIXEL_LOOPS, RA2_PIXEL_LOOPS, chained_targets, pixel_prefix, pixel_function


def verify(game, transparent=False, lit=False):
    src = root/'generated/src'/game/'main'
    parts = json.loads((src/'manifest.json').read_bytes())
    loop = RA2_PIXEL_LOOPS[0] if game=='ra2' else PIXEL_LOOPS[1]
    z,light,_ = DEPTH_ROWS[loop]
    if transparent:
        loop = RA2_PIXEL_LOOPS[3]
    if lit:
        loop = RA2_PIXEL_LOOPS[5] if game=='ra2' else PIXEL_LOOPS[2]
    bodies = {}
    for name,pcs in parts.items():
        if not set(loop).intersection(pcs):
            continue
        text = (src/name).read_text()
        for pc in set(loop).intersection(pcs):
            start = text.index(f'void fn_{pc:08x}(')
            bodies[pc] = text[start:text.index('\n}',start)+2]
    prefix = pixel_prefix(loop,bodies)
    assert prefix and not pixel_prefix(loop,{**bodies,loop[-1]:''})
    edges = {pc:chained_targets(body,pc,game=='ra2') for pc,body in bodies.items()}
    helper,case = pixel_function(loop,edges,prefix)
    code = r"""
#include <cassert>
#include "x86.h"
static constexpr unsigned guestCapacity=0x900000;
static uint8_t memory[guestCapacity];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_jump(c,t) ((c)->eip=(t))
"""
    code += ''.join(bodies.values()).replace('void fn_', 'void hot_')+helper
    code += 'void one(X86 &cpu){switch(cpu.eip){'
    code += ''.join(f'case {pc}: hot_{pc:08x}(&cpu);break;' for pc in loop)
    code += 'default:assert(false);}}\n'
    code += r"""
int run(X86 &cpu,int i,unsigned &previous){
    for(;i<8192;i++){
        if(cpu.eip!=@HEAD@)break;
        @CASE@
        previous=cpu.eip;
        one(cpu);
    }
    return i;
}
int main(){
    constexpr unsigned sp=0x10000,dst=sp+128,src=0x20000,depth=0x30000,light=0x35000;
    constexpr unsigned zbuf=0x40000,lbuf=0x41000,vt=0x42000,shades=0x50000,palette=0x80000;
    wr32(@Z@,zbuf);wr32(@LIGHT@,lbuf);
    for(unsigned j=0;j<65536;j++){
        wr16(shades+2*j,(j*197)<<8);wr16(palette+2*j,j*31);
    }
    for(unsigned mask=0;mask<128;mask++){
        X86 start={};
        start.eip=@HEAD@;start.r[1]=vt;start.r[2]=depth;start.r[4]=sp;
        start.r[5]=zbuf;start.r[6]=light;start.r[7]=dst;
        start.r[0]=0x12345678;start.r[3]=0xdeadbeef;
        memset(memory+sp,0x95,256);
        wr32(vt+4,mask==4?sp:palette);
        wr32(zbuf+28,depth+(mask==1?8:48));wr32(zbuf+32,8);
        wr32(lbuf+28,light+(mask==2?12:48));wr32(lbuf+32,12);
        wr32(sp+24,mask==3?sp+36:src);
        wr32(sp+32,mask==5?-1:mask==6?65536:2);
        wr32(sp+36,mask==7?4:24);wr32(sp+40,shades);
        for(unsigned j=0;j<24;j++){
            wr16(light+2*j,j*2713);wr16(depth+2*j,(mask+j)%7);
            wr8(src+j,mask&(1u<<(j%7))?255-j:0);
        }
        if(@HEAD@==0x4744dc){
            wr32(0x79dad0,mask==1?255:0);
            start.r[1]=24;start.r[6]=src;
        }
        if(@HEAD@==0x48b184 || @HEAD@==0x498094){
            start.r[0]=24;start.r[1]=src+128;start.r[3]=depth;start.r[5]=dst;
            wr32(sp+16,vt);wr32(sp+40,mask==6?-1:2);wr32(sp+60,shades);
            wr32(sp+44,src);wr32(vt+4,palette);
            if(mask==3){wr32(sp+44,sp+23);wr8(sp+23,0);wr8(sp+24,3);}
            if(mask==4){wr32(sp+44,sp+43);wr8(sp+43,0);}
            for(unsigned j=0;j<48;j++){
                wr8(src+j,(j%5==1 && (mask&1))?0:(j%5==2?3:j+1));
                wr8(src+128+j,(mask+j)%15-7);
            }
            if(mask==7)wr8(src+1,0),wr8(src+2,250);
            if(mask==9)memset(memory+src,0,48);
        }
        uint8_t initial[256],after[256];
        memcpy(initial,memory+sp,256);
        for(int i=8064;i<8192;i++){
            memcpy(memory+sp,initial,256);
            X86 a=start,b=start;
            unsigned last=0;
            int end=run(a,i,last);
            assert(end>i && end<=8192);
            memcpy(after,memory+sp,256);
            memcpy(memory+sp,initial,256);
            for(int j=i;j<end;j++){
                if(j+1==end)assert(last==b.eip);
                one(b);
            }
            assert(!memcmp(&a,&b,sizeof(a)));
            assert(!memcmp(memory+sp,after,256));
        }
    }
}
""".replace('@HEAD@',str(loop[0])).replace('@CASE@',case).replace('@Z@',str(z)).replace('@LIGHT@',str(light))
    with TemporaryDirectory() as tmp:
        f = Path(tmp)/'depth.cpp'
        f.write_text(code)
        subprocess.run(['c++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
        subprocess.run([f.with_suffix('')],check=True)
    print(game,hex(loop[0]),'pixel results, flags and slice budgets OK')


verify('ra2',transparent=True)
for game in ('ra2','omega','yuri'):
    verify(game)
    verify(game,lit=True)
