"""Compare fused sample loops to the kit's decoded blocks using synthetic input."""
from hashlib import sha256
from pathlib import Path
import runpy
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
if '--batch' in sys.argv:
    import hot_blocks
    runpy.run_path(str(root/'tests/audio-batch.py'))['install'](hot_blocks)
from hot_blocks import (AUDIO_DIGEST, AUDIO_PCS, AUDIO_LOOPS, audio_loop, AUDIO_GROUP_PCS,
                        AUDIO_GROUPS, OMEGA_AUDIO_DIGEST, OMEGA_AUDIO_PCS, omega_audio_layout,
                        omega_blocks)

omega = '--omega' in sys.argv
if omega and '--batch' in sys.argv:
    raise ValueError('the experimental byte batch only supports RA2')
if omega:
    AUDIO_DIGEST, AUDIO_PCS = OMEGA_AUDIO_DIGEST, OMEGA_AUDIO_PCS
    AUDIO_LOOPS = [tuple(pc+0xe0 for pc in loop) for loop in AUDIO_LOOPS]
    assert AUDIO_PCS <= omega_blocks({'blocks':AUDIO_PCS})
    for pc in AUDIO_PCS:
        # A missing target or a callback anywhere in the group must
        # prevent whole-group decoding, even if the loop head is intact.
        assert not AUDIO_PCS <= omega_blocks({'blocks':AUDIO_PCS-{pc}})
        assert not AUDIO_PCS <= omega_blocks({'blocks':AUDIO_PCS|{pc+0x5000000}})

kit = root/'build/standalone-src'
text = (kit/'src'/('omega' if omega else 'ra2')/'main/blocks_00401000.cpp').read_text()
code = ['''
#include <cassert>
#include "x86.h"
static uint8_t arena[0x840000];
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
extra=set() if omega else set(AUDIO_GROUP_PCS)
for pc in sorted(extra-AUDIO_PCS):
    start=text.index(f'void fn_{pc:08x}(')
    code.append(text[start:text.index('\n}',start)+2].replace('void fn_', 'inline void hot_'))
code.append('void dispatch(X86 *c){switch(c->eip){')
for pc in sorted(AUDIO_PCS|extra):
    code.append(f'case {pc}: hot_{pc:08x}(c); return;')
code.append('default: assert(false);}}')
for loop in AUDIO_LOOPS:
    code.append(audio_loop(loop)[0])
code.append(omega_audio_layout(AUDIO_GROUPS) if omega else AUDIO_GROUPS)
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
    // Reject unsafe batches before mutating counters, guest data or state.
    for(bool stereo:{false,true})for(int mode=0;mode<10;++mode){
        memset(arena+base,0,640);
        X86 c={};
        c.eip=stereo?0x40ab15:0x40aa81;
        c.r[4]=sp;c.r[6]=obj;c.r[5]=base;c.r[0]=2;
        wr32(obj+0xa4,2);wr32(obj+0x90,base+448);
        wr32(sp+(stereo?16:20),1);
        switch(mode){
            case 0:c.r[5]=sp;break;
            case 1:c.r[5]=state;break;
            case 2:c.r[5]=base+448;break;
            case 3:wr32(obj+0x90,sp-8);break;
            case 4:wr32(obj+0x90,obj);break;
            case 5:wr32(obj+0x90,0x7cd020);break;
            case 6:wr32(state+4,89);break;
            case 7:wr32(sp+(stereo?16:20),0);break;
            case 8:wr32(sp+(stereo?16:20),0xffffffffu);break;
            case 9:c.r[4]=0;break;
        }
        X86 ref=c;
        memcpy(expected,arena+base,sizeof(expected));
        uint32_t previous=77;
        int n=stereo?audio_groups<true>(&c,previous,8192):audio_groups<false>(&c,previous,8192);
        assert(!n && previous==77 && !memcmp(&ref,&c,sizeof(c)));
        assert(!memcmp(expected,arena+base,sizeof(expected)));
    }
    for(bool stereo:{false,true})for(unsigned index=0;index<89;index++)
    for(int budget:{84,85,86,170,171,172,173,344,4096,8192})
    for(unsigned length:{1u,2u,7u,8u,9u,31u,200u,1024u}){
        X86 c={};
        c.eip=stereo?0x40ab15:0x40aa81;
        c.r[4]=sp;c.r[6]=obj;c.r[5]=base+653;c.r[0]=2;
        c.r[1]=0x1155ff77;c.r[3]=0x1234abcd;
        uint8_t snapshot[4096];
        auto reset=[&](){
            memset(arena+base,0x79,sizeof(snapshot));
            for(int i=0;i<400;++i)wr8(base+653+i,i*19+index);
            wr32(obj+0xa4,stereo?2:1);wr32(obj+0x90,base+1199);wr32(obj+0x94,4);
            wr32(sp+(stereo?16:20),length);
            wr32(state,32767);wr32(state+4,index);wr32(state+8,-32768);wr32(state+12,88-index);
        };
        reset();
        X86 ref=c;
        uint32_t last=0,previous=0;
        int n=stereo?audio_groups<true>(&c,previous,budget):audio_groups<false>(&c,previous,budget);
        assert((n==0)==(budget<(stereo?172:85)) && n<=budget);
        memcpy(snapshot,arena+base,sizeof(snapshot));
        reset();
        for(int j=0;j<n;++j){last=ref.eip;dispatch(&ref);}
        assert(last==previous && !memcmp(&ref,&c,sizeof(c)));
        assert(!memcmp(snapshot,arena+base,sizeof(snapshot)));
    }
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
    // Full slices, including partial batches, odd pointers and a channel
    // stride of one. Both dispatchers must stop on the same guest block.
    for(bool stereo:{false,true})for(unsigned channels:{1u,2u})
    for(int budget:{41,42,43,62,63,64,4096,8191,8192})
    for(unsigned length:{2u,3u,17u,389u,390u,391u,512u}){
        X86 cpu={};
        cpu.eip=stereo?0x40ab4c:0x40aa97;
        cpu.r[4]=sp; cpu.r[5]=base+641; cpu.r[6]=obj; cpu.r[7]=base+1201;
        uint8_t snapshot[5500];
        auto reset=[&](){
            memset(arena+base,0xaa,sizeof(snapshot));
            for(unsigned i=0;i<length;i++)wr8(base+641+i,i*17+length);
            wr32(obj+0xa4,channels); wr32(sp+0x14,state);
            wr32(sp+(stereo?0x1c:0x18),length);
            wr32(state,32760);wr32(state+4,length%89);
        };
        reset();
        X86 ref=cpu;
        uint32_t last=0,previous=0;
        int n=step(cpu,previous,8192-budget);
        assert(n<=budget && n>=19);
        memcpy(snapshot,arena+base,sizeof(snapshot));
        reset();
        for(int j=0;j<n;++j){last=ref.eip; dispatch(&ref);}
        assert(last==previous && !memcmp(&ref,&cpu,sizeof(cpu)));
        assert(!memcmp(snapshot,arena+base,sizeof(snapshot)));
    }
}
''')
if omega:
    # Relocate only the fixtures, never the original translated blocks.
    code[-1]=omega_audio_layout(code[-1])
with TemporaryDirectory() as tmp:
    src=Path(tmp)/'loops.cpp'
    src.write_text('#include <initializer_list>\n'+'\n'.join(code))
    binary=src.with_suffix('')
    subprocess.run(['c++','-std=c++17','-O2','-I',kit/'core/vendor/recomp-kit/runtime',src,'-o',binary],check=True)
    subprocess.run([binary],check=True)
print('196784 audio loop cases passed')
