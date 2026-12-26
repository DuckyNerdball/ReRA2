"""Compare fused sample loops to the kit's decoded blocks using synthetic input."""
from hashlib import sha256
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from hot_blocks import AUDIO_DIGEST, AUDIO_PCS, AUDIO_LOOPS, audio_loop

kit = root/'build/standalone-src'
text = (kit/'src/ra2/main/blocks_00401000.cpp').read_text()
code = ['''
#include <cassert>
#include "x86.h"
static uint8_t arena[0x800000];
uint8_t *g_mem=arena;
uint32_t g_watch_len, g_watch_base, g_dirty_count;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){assert(false);}
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_return(c) ((void)0)
''']
body_hash = sha256()
for pc in sorted(AUDIO_PCS):
    start = text.index(f'void fn_{pc:08x}(')
    body = text[start:text.index('\n}',start)+2]
    body_hash.update(body.encode())
    code.append(body.replace('void fn_', 'inline void hot_'))
assert body_hash.hexdigest() == AUDIO_DIGEST
code.append('void dispatch(X86 *c){switch(c->eip){')
for pc in sorted(AUDIO_PCS):
    code.append(f'case {pc}: hot_{pc:08x}(c); return;')
code.append('default: assert(false);}}')
for loop in AUDIO_LOOPS:
    code.append(audio_loop(loop)[0])
code.append('int step(X86 &cpu,uint32_t &previous,int i){int start=i; for(;i<8192;++i){if(i!=start)break; switch(cpu.eip){')
for loop in AUDIO_LOOPS:
    code.append(f'case {loop[0]}: '+audio_loop(loop)[1]+' break;')
code.append('''}
    previous=cpu.eip;
    dispatch(&cpu);
}return i-start;}
int main(){
    constexpr uint32_t base=0x110000, sp=base+96, obj=base+192, state=obj+0xb4;
    uint8_t expected[640];
    for(unsigned i=0;i<89;++i)wr32(0x7cd020+i*4,7+367*i);
    for(unsigned i=0;i<16;++i)wr32(0x7ccfe0+i*4,(i&7)<4?-1:2*((i&7)-3));
    for(bool stereo:{false,true})for(unsigned index=0;index<89;index++)
    for(unsigned b=0;b<256;b++)for(unsigned mode=0;mode<4;mode++){
        X86 c{};
        c.eip=stereo?0x40ab4c:0x40aa97;
        c.r[4]=sp; c.r[5]=base; c.r[6]=obj; c.r[7]=base+448;
        c.r[1]=0x12345678; c.r[3]=0x87654321;
        const int budget=mode==0?21:mode==3?8192:1+(b+index*13)%123;
        // The output can overlap the compressed input. A channel pointer
        // can even alias the return slot, forcing an early exit.
        if(mode==2)c.r[7]=base+1;
        auto reset=[&](){
            memset(arena+base,0xcc,sizeof(expected));
            for(unsigned i=0;i<8;i++)wr8(base+i,b+i*37);
            wr32(obj+0xa4,2);
            wr32(sp,index);
            wr32(sp+0x14,mode==2?sp-4:state);
            wr32(sp+(stereo?0x1c:0x18),1+(b%7));
            wr32(state,mode==3 ? (b&1 ? 0x7fffffffu : 0x80000000u) : (b&1 ? 32767 : -32768));
            wr32(state+4,index);
        };
        reset();
        X86 ref=c;
        uint32_t last=0,previous=0;
        int n=step(c,previous,8192-budget);
        assert(n>0 && n<=budget);
        if(budget<21)assert(n==1);
        else if(mode==2 && stereo)assert(n==9 || n==10);
        else {
            assert(n>=19);
            if(mode==3)assert(c.eip==(stereo?0x40ab8f:0x40aad2));
        }
        memcpy(expected,arena+base,sizeof(expected));
        reset();
        for(int j=0;j<n;++j){last=ref.eip; dispatch(&ref);}
        assert(last==previous && !memcmp(&ref,&c,sizeof(c)));
        assert(!memcmp(expected,arena+base,sizeof(expected)));
    }
}
''')
with TemporaryDirectory() as tmp:
    src=Path(tmp)/'loops.cpp'
    src.write_text('#include <initializer_list>\n'+'\n'.join(code))
    binary=src.with_suffix('')
    subprocess.run(['c++','-std=c++17','-O2','-I',kit/'core/vendor/recomp-kit/runtime',src,'-o',binary],check=True)
    subprocess.run([binary],check=True)
print('182272 audio loop cases passed')
