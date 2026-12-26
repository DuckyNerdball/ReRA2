"""Measure a guarded fast path for the flat-ground infantry query prefix."""
import argparse
from pathlib import Path
import sys

FAST = r"""
static inline bool flat_cell(X86 *c) {
    // The 48-block trace writes only in [ESP-92,ESP+12).
    const uint32_t entry=c->r[4], obj=c->r[1];
    if(entry<0x10000+92 || entry>GUEST_SIZE-20)return false;
    const uint32_t sp=entry-52;
    auto separate=[entry](uint32_t a,uint32_t n){
        return a>=0x10000 && a<=GUEST_SIZE-n && (a+n<=entry-92 || a>=entry+12);
    };
    constexpr uint32_t map=0x8324e0;
    const uint32_t cell=rd32(entry+4), dir=rd32(entry+8), level=rd32(entry+12), src=rd32(entry+16);
    if(dir>=8 || !separate(cell,0x144) || !separate(src,0x144) ||
       !separate(obj,0x32e) || !separate(map,0x13c) || !separate(0x851a70,32) ||
       !separate(0xa40774,4))return false;
    if(rd32(cell+0x44)!=0xffffffffu || rd16(cell+0x116)<0x8000 ||
       (rd32(cell+0x140)&256) || (rd32(src+0x140)&256) ||
       level!=rd8(cell+0x11b) || level>=128 || !rd8(obj+0x32d) ||
       rd32(0xa40774) || rd8(cell+0x11c))return false;
    const uint32_t vt=rd32(obj);
    if(!separate(vt,0x19c) || rd32(vt+0x198)!=0x4c8730)return false;

    // Adjacent cell lookup, retaining the guest's 16-bit coordinate wrap.
    const int x=(int16_t)rd16(cell+0x24), y=(int16_t)rd16(cell+0x26);
    const uint32_t offset=0x851a70+4*(dir^4);
    const uint32_t index=(int16_t)(x+rd16(offset))+512*(int16_t)(y+rd16(offset+2));
    const uint32_t cells=rd32(map+0x138);
    if(index>=0x40000 || !separate(cells,0x100000))return false;
    const uint32_t neighbor=rd32(cells+4*index);
    if(!separate(neighbor,0x118) || rd16(neighbor+0x116)<0x8000)return false;

    // Map diamond. All arithmetic wraps before signed comparisons.
    const uint32_t left=rd32(map+0xf0), top=rd32(map+0xfc), side=rd32(map+0xf8);
    if(x+y<=(int32_t)(left+2*top+level) ||
       x+y>(int32_t)(left+2*(top+rd32(map+0x104))+2+level) ||
       x-y>=(int32_t)(2*(side+rd32(map+0x100))-left) ||
       y-x>=(int32_t)(left-2*side))return false;

    // Commit the final value of every touched guest stack byte, including
    // the two nested call frames below the new stack pointer.
    wr32(sp-40,dir); wr32(sp-36,cell); wr32(sp-32,obj);
    wr32(sp-28,dir); wr32(sp-24,cell); wr32(sp-20,obj); wr32(sp-16,0x100);
    wr32(sp-12,0x50335a); wr32(sp-8,cell); wr32(sp-4,1);
    wr32(sp,c->r[7]); wr32(sp+4,c->r[6]); wr32(sp+8,c->r[5]); wr32(sp+12,c->r[3]);
    wr8(sp+17,0); wr8(sp+18,rd8(cell+0x124)); wr8(sp+19,(rd8(cell+0x124)>>5)&1);
    wr32(sp+20,rd32(cell+0x54)); wr32(sp+60,0);
    c->r[0]=0xffffff00; c->r[1]=2*side; c->r[3]=0; c->r[4]=sp;
    c->r[5]=obj; c->r[7]=dir; c->eflags_af=0;
    hot_00503441(c);
    return true;
}
"""


def install(h):
    if h.INFANTRY_DIGEST!='9ef2b4033fb735fe281ff731a04408ceb0e637edeb76e5990ec5d710420b4317' or len(h.INFANTRY_PREFIX)!=48:
        raise ValueError('changed infantry prefix')
    original=h.register_trace

    def optimize(trace, occupants=False):
        body, case=original(trace, occupants)
        if occupants:
            first=f'if(local.eip!={trace[0]}) goto done;'
            body=h.replace_once(body,first,'if(flat_cell(&local)){count=48;last=0x503441;}else{\n'+first)
            body=FAST+h.replace_once(body,'for(;;) {','}\nfor(;;) {')
        return body, case
    h.register_trace=optimize


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('-j',type=int,default=8)
    args=parser.parse_args()
    sys.path.insert(0,str(args.kit.resolve()/'tools'))
    import hot_blocks
    import source_build
    install(hot_blocks)
    source_build.build(args.output.resolve(),['ra2'],args.j,development=True)
