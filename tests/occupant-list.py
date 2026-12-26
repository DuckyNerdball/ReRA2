"""Experimental RA2 cost of scanning a homogeneous list of moving infantry."""
import argparse
from pathlib import Path
import sys

FAST = r"""
static inline int moving_list(X86 *c, int budget) {
    const uint32_t sp=c->r[4], obj=c->r[5];
    auto fits=[sp](uint32_t a,uint32_t n){
        return a>=0x10000 && a<=GUEST_SIZE-n && (a>=sp || a+n<=sp-16);
    };
    if(sp<0x10010 || sp>GUEST_SIZE || !fits(0x503a40,0x400) || !fits(obj,0x5ac))
        return 0;
    const uint32_t vt=rd32(obj), type=rd32(obj+0x5a8), owner=rd32(obj+0x1b4);
    if(!fits(vt,0x170) || !fits(type,0xc15) || !owner || rd32(obj+0x588) ||
       rd32(vt+0x16c)!=0x594770 || rd32(vt+0x2c)!=0x509800 ||
       rd32(vt+0x3c)!=0x6c7430 || rd8(type+0xc14))return 0;
    switch(rd32(obj+0x98)){
      case 0xffffffffu: case 7: case 8: case 9: case 17: case 11: case 25: case 5: return 0;
    }
    const uint32_t index=rd8(0x503a5e);
    if(rd32(0x503a40+4*index)!=0x5038a3)return 0;
    uint32_t p=c->r[6],lastUnit,loc,table,moving;
    int blocks=-1;
    do {
        blocks+=60;
        if(blocks>budget || !fits(p,0x568) || p==obj || rd32(p)!=vt || rd32(p+0x1b4)!=owner)
            return 0;
        loc=rd32(p+0x564);
        if(!fits(loc,0x31))return 0;
        table=rd32(loc);
        if(!fits(table,0x14) || rd32(table+0x10)!=0x71dea0)return 0;
        moving=rd8(loc+0x30);
        if(!moving)return 0;
        lastUnit=p;
        p=rd32(p+0x30);
    } while(p);
    // Every iteration overwrites the same four stack words. No aliases
    // or externally visible writes are permitted before committing them.
    wr32(sp-16,0x4e5590); wr32(sp-12,lastUnit);
    wr32(sp-8,0x5038c3); wr32(sp-4,loc);
    c->r[0]=(loc&~255u)|moving; c->r[1]=index; c->r[2]=table; c->r[6]=lastUnit;
    c->eflags_af=0; // CMP EAX,14 with EAX=14, followed only by logical tests
    hot_005038cb(c);
    return blocks;
}
"""


def instrument():
    # One bin per failed guard, then successful lists and occupants.
    lines=['static unsigned listCounts[11];',
           'extern "C" unsigned listCount(unsigned i){return i<11?listCounts[i]:0;}']
    index=0
    code=FAST.replace('blocks>budget || ', 'blocks>budget)return 0;\n        if(')
    for line in code.splitlines():
        if 'return 0;' in line:
            line=line.replace('return 0;',f'{{++listCounts[{index}];return 0;}}')
            index+=1
        if 'return blocks;' in line:
            lines.append('    ++listCounts[9]; listCounts[10]+=(blocks+1)/60;')
        lines.append(line)
    assert index==9
    return '\n'.join(lines)+'\n'


def build(kit, dest, jobs, count=False):
    sys.path.insert(0, str(kit/'tools'))
    import hot_blocks as h
    import source_build
    import aot
    exports=aot.EXPORTS
    # specialize() verifies the translated function bodies against this
    # digest. Refuse a newer trace even if its block count happens to match.
    if (h.INFANTRY_DIGEST!='9ef2b4033fb735fe281ff731a04408ceb0e637edeb76e5990ec5d710420b4317'
            or len(h.INFANTRY_CELL)!=59 or h.INFANTRY_NEXT!=(0x5038d2,)):
        raise ValueError('unexpected infantry trace')
    original=h.register_trace
    def optimize(trace, occupants=False):
        body, case=original(trace, occupants)
        if occupants:
            body=h.replace_once(body,'for(;;) {','''if(local.eip==0x503453){
                int n=moving_list(&local,budget-count);
                if(n){count+=n;last=0x5038cb;}
            }
            if(local.eip==0x503453)for(;;) {''')
            body=(instrument() if count else FAST)+body
        return body, case
    h.register_trace=optimize
    try:
        if count:aot.EXPORTS=[*exports,"listCount"]
        source_build.build(dest,['ra2'],jobs,development=True)
    finally:
        aot.EXPORTS=exports
        h.register_trace=original


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('-j',type=int,default=6)
    parser.add_argument('--count',action='store_true',help='count fallback reasons in the diagnostic module')
    args=parser.parse_args()
    build(args.kit.resolve(),args.output.resolve(),args.j,args.count)
