"""Decode consecutive full RA2 groups within the current slice, preserving guest exits."""
import argparse
from hashlib import sha256
from pathlib import Path
import sys

PCS=(0x40aa81,0x40aad2,0x40ab15,0x40ab25,0x40ab2f,0x40ab8f,0x40abad)
DIGEST='23db1de8d94dce9375e081ba2ab8162b58bb775cf797375cf56cb39b0da466f0'
GROUPS=r"""
template<bool stereo>
static int audio_groups(X86 *c,uint32_t &last,int budget){
    constexpr unsigned channels=stereo?2:1, worst=stereo?172:85;
    const uint32_t sp=c->r[4], obj=c->r[6], src=c->r[5];
    if(budget<int(worst) || sp<0x1000c || sp>GUEST_SIZE-32 ||
       obj<0x10000 || obj>GUEST_SIZE-0xc4)return 0;
    if(stereo && (c->r[0]!=2 || rd32(obj+0xa4)!=2))return 0;
    const uint32_t left=rd32(sp+(stereo?16:20)),offset=rd32(obj+0x94);
    const uint32_t dst=rd32(obj+0x90)+offset;
    if(!left || left>0x7fffffff)return 0;
    uint32_t count=stereo?(left+7)/8:left;
    if(count>budget/worst)count=budget/worst;
    const uint32_t bytes=count*channels*4;
    if(src<0x10000 || src>GUEST_SIZE-bytes || dst<0x10000 || dst>GUEST_SIZE-4*bytes)return 0;
    auto apart=[](uint32_t a,uint32_t n,uint32_t b,uint32_t m){return a+n<=b || b+m<=a;};
    auto safe=[&](uint32_t a,uint32_t n){
        return apart(a,n,src,bytes) && apart(a,n,0x7ccfe0,64+89*4);
    };
    if(!safe(sp-12,44) || !safe(obj,0xc4) || !safe(dst,bytes*4) ||
       !apart(sp-12,44,obj,0xc4) || !apart(sp-12,44,dst,bytes*4) ||
       !apart(obj,0xc4,dst,bytes*4))return 0;
    if(rd32(obj+0xb8)>88 || (stereo && rd32(obj+0xc0)>88))return 0;

    // Earlier groups leave only channel states, PCM, counters and stack
    // scratch behind. Execute the final byte normally to restore all flags,
    // scratch, and the last guest PC, including the outer-loop backedge.
    int blocks=(count-1)*(stereo?4:1)+(stereo?2:0);
    for(unsigned channel=0;channel<channels;++channel){
        const uint32_t state=obj+0xb4+8*channel;
        uint32_t sample=rd32(state), index=rd32(state+4);
        for(unsigned g=0;g<count;++g){
            for(unsigned j=0;j<4;++j){
                const unsigned pos=(g*channels+channel)*4+j;
                if(pos+1==bytes)break;
                uint32_t data=rd8(src+pos);
                blocks+=3;
                for(unsigned k=0;k<2;++k,data>>=4){
                    const unsigned bits=data&15;
                    const int32_t step=rd32(0x7cd020+index*4);
                    uint32_t delta=uint32_t(step>>3);
                    if(bits&1)delta+=uint32_t(step>>2);
                    if(bits&2)delta+=uint32_t(step>>1);
                    if(bits&4)delta+=uint32_t(step);
                    sample+=(bits&8)?0u-delta:delta;
                    if(int32_t(sample)>32767)sample=32767;
                    if(int32_t(sample)<-32768)sample=0xffff8000u;
                    wr16(dst+2*((g*8+j*2+k)*channels+channel),sample);
                    index+=rd32(0x7ccfe0+bits*4);
                    blocks+=int32_t(index)<0?8:9;
                    if(int32_t(index)<0)index=0;
                    else if(index>88)index=88;
                }
            }
        }
        wr32(state,sample);wr32(state+4,index);
    }
    wr32(obj+0x94,offset+16*channels*(count-1));
    c->r[5]=src+bytes-1;
    c->r[7]=dst+bytes*4-2*channels-2;
    if(stereo){
        wr32(sp+16,left-8*(count-1));wr32(sp+20,obj+0xbc);
        wr32(sp+24,1);wr32(sp+28,1);
        blocks+=audio_0040ab4c(c,last,21);
        hot_0040ab8f(c);hot_0040abad(c);
        last=0x40abad;return blocks+2;
    }
    wr32(sp+20,left-count+1);wr32(sp+24,1);
    blocks+=audio_0040aa97(c,last,21);
    hot_0040aad2(c);last=0x40aad2;return blocks+1;
}
"""


def install(h):
    original=h.specialize
    def specialize(src,parts,main,headers,work,hot,**kwargs):
        text=(src/'blocks_00401000.cpp').read_text()
        digest=sha256()
        for pc in PCS:
            start=text.index(f'void fn_{pc:08x}(')
            digest.update(text[start:text.index('\n}',start)+2].encode())
        if digest.hexdigest()!=DIGEST or not kwargs['audio']:
            raise ValueError('changed group translations')
        original(src,parts,main,headers,work,hot.union(PCS),**kwargs)
        file=work/'main.cpp'
        code=h.replace_once(file.read_text(),'#define cpu',GROUPS+'\n#define cpu')
        for pc,stereo in [(0x40aa81,'false'),(0x40ab15,'true')]:
            marker=f'case {pc}: L{pc}:'
            code=h.replace_once(code,marker,marker+f'''
            {{int n=audio_groups<{stereo}>(&cpu,previous,8192-i);if(n){{i+=n-1;continue;}}}}''')
        file.write_text(code)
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
