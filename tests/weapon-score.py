"""Compare weapon scoring with each retail and Ares guest instruction path."""
from pathlib import Path
import json
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import score_blocks, weapon_score, omega_blocks

def verify(game):
    src=root/'generated/src'/game/'main'
    parts=json.loads((src/'manifest.json').read_text())
    targets=set().union(*parts.values())-omega_blocks(parts)
    bodies=score_blocks(src,parts,targets)
    assert bodies
    assert not score_blocks(src,parts,targets-{0x750025})
    assert not score_blocks(src,parts,targets|{0x56f3970})
    code=r"""
#include <cassert>
#include <cstdio>
#include "x86.h"
static uint8_t memory[0x1000000];
extern "C" uint32_t guestCapacity(){return sizeof(memory);}
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
void recomp_backedge_poll(){}
void recomp_div_error(X86*,uint32_t){__builtin_trap();}
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
"""
    if game=='omega':
        code+=(src/'extension.cpp').read_text()
    code+=weapon_score(bodies)
    for pc,body in bodies.items():
        code+=f'void ref_{pc:x}(X86 *c) {body}\n'
    cases=''.join(f'case {pc}: ref_{pc:x}(&b); break;'for pc in bodies)
    code+=r"""
int main(){
  constexpr unsigned obj=0x20000,vt=0x30000,type=0x40000,primary=0x50000,secondary=0x60000;
  for(unsigned n=0;n<512;n++){
    const unsigned sp=0x10000+256+n%32*4;
    const unsigned getters[]={0x459ee0,0x51faf0,0x741490,0x41c200};
    const bool building=(n%4)==0 && (n&4);
    X86 a={};
    for(unsigned i=0;i<8;i++)a.r[i]=n*237+i;
    a.r[1]=obj;a.r[4]=sp;a.eip=0x6f3970;
    a.fpu_cw=0x37f;a.fpu_sw=n*291;a.fpu_top=n%8;a.fpu_tag=n*37;
    x86_set_eflags(&a,0x202u^(n*0x113u));
    memset(memory+sp-256,n*11,512);
    wr32(sp,0x20500);wr32(sp+4,-1);
    wr32(obj,vt);wr32(obj+0x520,type);wr32(obj+0x6c0,type);wr32(obj+0x6c4,type);
    wr32(vt+0x84,0x6f3270);wr32(vt+0x88,getters[n%4]);
    wr32(vt+0x3f8,building?0x4526f0:0x70e140);wr32(vt+0x400,0x458dd0);
    wr32(type+0x808,n&32?0:-1);wr32(type+0x898,primary);wr32(type+0x8b4,n&8?secondary:0);
    wr8(type+0x157b,(n&16)!=0);wr8(type+0x157c,0);
    wr32(primary+0x98,n*7927);wr32(primary+0xa4,n*0x713937u);
    wr32(secondary+0x98,n*0x1c33717u);wr32(secondary+0xa4,n*1033);
    wr32(0x7e37b4,0x3f800000);wr32(obj+0x150,n&64?0:0xbf800000);
    uint8_t before[512],after[512];
    auto reject=[&](unsigned addr,unsigned value){
        unsigned old=rd32(addr);wr32(addr,value);
        X86 copy=a;
        memcpy(before,memory+sp-256,512);
        assert(!weapon_score(&copy));
        assert(!memcmp(&copy,&a,sizeof(a)));
        assert(!memcmp(before,memory+sp-256,512));
        wr32(addr,old);
    };
    reject(sp+4,0);reject(type+0x808,1);reject(vt+0x84,0x111);
    reject(vt+0x88,0);reject(vt+0x3f8,0x123456);reject(type+0x898,0);
    reject(obj,sp);reject(type+0x8b4,sp-100);reject(type+0x898,0xfffffff0);
    reject(obj+0x150,0x3f800000);reject(obj+0x150,0x7fc00000);
    if(building){
        reject(obj+0x702,1);reject(vt+0x400,0);
        reject(type+0x157b,0x101);
    }
    X86 b=a;
    memcpy(before,memory+sp-256,512);
    unsigned cost=weapon_score(&a);
    assert(cost && cost<=155);
    memcpy(after,memory+sp-256,512);
    memcpy(memory+sp-256,before,512);
    unsigned used=0,last=0;
    while(b.eip!=0x20500){
        assert(++used<=155);
        last=b.eip;
        switch(b.eip){@CASES@ default:assert(false);}
    }
    assert(used==cost && last==0x6f3a78);
    assert(!memcmp(&a,&b,sizeof(a)));
    assert(!memcmp(memory+sp-256,after,512));
  }
}
""".replace('@CASES@',cases)
    with TemporaryDirectory() as tmp:
        f=Path(tmp)/'score.cpp'
        f.write_text(code)
        subprocess.run(['c++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
        subprocess.run([f.with_suffix('')],check=True)
    print(game,'weapon references, flags, x87, stack and block count OK')

for game in ('omega','yuri'):
    verify(game)
