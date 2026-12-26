"""Isolated RA2 eight-neighbor mask experiment."""
import argparse
from hashlib import sha256
from pathlib import Path
import sys

def verify(src,parts):
    blocks={}
    for name,pcs in parts.items():
        selected={p for p in pcs if 0x6a8d80<=p<0x6a8f29 or 0x6a8f50<=p<0x6a90f9
                  or p in (0x548070,0x548084,0x54808b,0x5480a5)}
        if selected:
            text=(src/name).read_text()
            for pc in selected:
                start=text.index(f'void fn_{pc:08x}(')
                blocks[pc]=text[start:text.index('\n}',start)+2]
    digest=sha256(''.join(blocks[p] for p in sorted(blocks)).encode()).hexdigest()
    if digest!='51e86cb817ce04d480a593145b14da99a1dcc242b5b6683d5be90fbe74bed0b3':
        raise ValueError('changed neighbor mask translations')
    return blocks


# Seven iterations each use setup, four lookup blocks and one bit test.
# The last setup plus lookup leaves the final bit test to the dispatcher.
FAST=r"""
static inline bool cell_ring(X86 *c, bool upper){
    const uint32_t sp=c->r[4], pos=c->r[6], bit=upper?2:8;
    if(c->r[3]!=bit || c->r[5] || sp<0x10010 || sp>GUEST_SIZE-32)return false;
    auto safe=[sp](uint32_t p,uint32_t size){
        return p>=0x10000 && p<=GUEST_SIZE-size && (p+size<=sp-12 || p>=sp+28);
    };
    if(!safe(pos,4) || !safe(0x832618,4))return false;
    const uint32_t x=rd16(pos), y=rd16(pos+2), table=rd32(0x832618);
    if(x<1 || x>=511 || y<1 || y>=511 || !safe(table,0x100000))return false;
    const uint32_t center=table+4*(512*y+x);
    constexpr int delta[]={-513,-512,-511,-1,1,511,512};
    constexpr uint32_t weight[]={64,128,1,32,2,16,8};
    uint32_t mask=0;
    for(int i=0;i<7;++i){
        const uint32_t cell=rd32(center+4*delta[i]);
        if(!safe(cell,0x144))return false;
        if(!(rd8(cell+(upper?0x140:0x12c))&bit))mask|=weight[i];
    }
    if(!rd32(center+4*513))return false;
    wr32(sp+24,((y+1)<<16)|(x+1));
    wr32(sp-4,sp+24);
    wr32(sp-8,upper?0x6a8f29:0x6a90f9);
    c->r[4]=sp-8; c->r[1]=0x8324e0; c->r[5]=mask;
    hot_00548070(c); hot_00548084(c); hot_0054808b(c); hot_005480a5(c);
    return true;
}
"""

def install(h):
    original=h.specialize
    def specialize(src,parts,main,kit,work,*args,**kwargs):
        original(src,parts,main,kit,work,*args,**kwargs)
        path=work/'main.cpp'
        code=path.read_text()
        if 'hot_006a8d80(' not in code:
            return
        verify(src,parts)
        code=h.replace_once(code,'#define cpu',FAST+'\n#define cpu')
        for pc,upper in [(0x6a8d80,'true'),(0x6a8f50,'false')]:
            label=f'case {pc}: L{pc}:'
            code=h.replace_once(code,label,label+f'''
if(i<=8192-47 && cell_ring(&cpu,{upper})){{i+=46; previous=0x5480a5; continue;}}''')
        path.write_text(code)
    h.specialize=specialize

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
