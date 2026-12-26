"""Experimental bulk prefix of both RA2 audio loops, with a translated final byte."""
import argparse
from pathlib import Path
import sys

BATCH = r"""
    // Reserve the final byte for translated execution to recreate the exact
    // flags, temporary stack bytes, last return address and remaining budget.
    auto batch=[&]()->int {
        if(budget<42)return 0;
        const uint32_t sp=c->r[4],obj=c->r[6],src=c->r[5],dst=c->r[7];
        if(sp<0x1000c || sp>GUEST_SIZE-32 || obj<0x10000 || obj>GUEST_SIZE-0xbc)return 0;
        const uint32_t countAddr=sp+(stereo?28:24), count=rd32(countAddr);
        if(count<2)return 0;
        const uint32_t state=stereo?rd32(sp+20):obj+0xb4;
        const uint32_t channels=stereo?rd32(obj+0xa4):1;
        if(channels<1 || channels>2 || state<0x10000 || state>GUEST_SIZE-8)return 0;
        uint32_t bytes=budget/21-1;
        if(bytes>=count)bytes=count-1;
        const uint32_t out=bytes*4*channels;
        if(src<0x10000 || src>GUEST_SIZE-bytes || dst<0x10000 || dst>GUEST_SIZE-out)return 0;
        // The stack, codec state and output are the only writable ranges.
        // Refuse overlap with each other and with every invariant input.
        auto apart=[](uint32_t a,uint32_t n,uint32_t b,uint32_t m){return a+n<=b || b+m<=a;};
        auto safe=[&](uint32_t a,uint32_t n){
            return apart(a,n,src,bytes) && apart(a,n,0x7ccfe0,64+89*4) &&
                   (!stereo || apart(a,n,obj+0xa4,4));
        };
        if(!safe(sp-12,44) || !safe(state,8) || !safe(dst,out) ||
           !apart(sp-12,44,state,8) || !apart(sp-12,44,dst,out) || !apart(state,8,dst,out))return 0;
        uint32_t index=rd32(state+4), sample=rd32(state);
        if(index>88)return 0;
        int cost=0;
        for(uint32_t j=0;j<bytes;++j){
            uint32_t data=rd8(src+j);
            for(uint32_t half=0;half<2;++half,data>>=4){
                const uint32_t bits=data&15;
                const int32_t step=rd32(0x7cd020+index*4);
                uint32_t delta=uint32_t(step>>3);
                if(bits&1)delta+=uint32_t(step>>2);
                if(bits&2)delta+=uint32_t(step>>1);
                if(bits&4)delta+=uint32_t(step);
                sample+=(bits&8)?0u-delta:delta;
                if(int32_t(sample)>32767)sample=32767;
                if(int32_t(sample)<-32768)sample=0xffff8000u;
                wr16(dst+(j*2+half)*2*channels,sample);
                index+=rd32(0x7ccfe0+bits*4);
                cost+=int32_t(index)<0?8:9;
                if(int32_t(index)<0)index=0;
                else if(index>88)index=88;
            }
        }
        wr32(state,sample); wr32(state+4,index); wr32(countAddr,count-bytes);
        c->r[5]=src+bytes; c->r[7]=dst+out;
        return cost+3*bytes;
    };
    int n=batch();
"""


def install(h):
    if h.AUDIO_DIGEST!='8281680bd70c7f95f2d9a9f4f270dcea10a37ee8ff87846e1bcf8aa8371e206e':
        raise ValueError('changed audio translations')
    original=h.audio_loop
    def optimize(loop):
        body,case=original(loop)
        stereo='true' if loop[0]==0x40ab4c else 'false'
        return h.replace_once(body,'int n=0;',f'constexpr bool stereo={stereo};'+BATCH),case
    h.audio_loop=optimize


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
