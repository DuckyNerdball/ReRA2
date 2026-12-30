"""Compare fused drawing, searches and Ares callbacks with original guest slices."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import (local_loops, RA2_LOOPS, YURI_LOOPS, SEARCH_PAIRS, SEARCH_DIGEST, TERRAIN_SCAN, RA2_DRAW_DIGESTS, RA2_DRAW_ROWS, BUILDING_SCAN,
                        extension_loops, LOOP_DIGESTS, YURI_ROWS, forward_region, path_bodies, search_loops, omega_blocks, YURI_HOT)
from guest_compiler import dispatch_hooks

header = r"""
#include <cassert>
#include <initializer_list>
#include "x86.h"
static uint8_t memory[0x3200000];
uint8_t *g_mem=memory;
extern "C" uint32_t guestCapacity(){return sizeof(memory);}
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
unsigned moBudget,moLast;
void recomp_backedge_poll(){}
void recomp_div_error(X86*,uint32_t){__builtin_trap();}
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
#define recomp_call(c,t) ((c)->eip=(t))
#define recomp_shim_call(c,t) ((c)->eip=(t))
"""

def verify(game):
    src = root/'generated/src'/game/'main'
    parts = json.loads((src/'manifest.json').read_text())
    targets = set().union(*parts.values()) - dispatch_hooks().keys()
    terrain = game=='ra2'
    if not terrain:
        targets -= omega_blocks(parts)-YURI_HOT
    groups = (TERRAIN_SCAN, BUILDING_SCAN, *RA2_DRAW_ROWS) if terrain else SEARCH_PAIRS
    paths, blocks = path_bodies(src,parts,targets,groups)
    assert len(paths)==len(groups)
    for group in groups:
        assert group[0] not in path_bodies(src,parts,targets|{group[1]+0x5000000},groups)[0]
    if not terrain:
        raw = ''.join(blocks[k] for k in sorted(blocks))
        assert sha256(raw.encode()).hexdigest()==SEARCH_DIGEST
    extra = {}
    if not terrain:
        extra, bodies = extension_loops(src,parts,set().union(*parts.values())-dispatch_hooks().keys())
        expected = {row[0] for row in YURI_ROWS}
        if game=='omega':
            expected -= {0x437e23,0x725947,0x70e140,0x7c5f00}
            expected.update((0x31217d5,0x3121840,0x4f8e34,0x70e17e,0x4d9978))
        assert extra.keys()==expected
        for site in (0x6cbcde,0x7177c0,0x4d99aa):
            filtered,_ = extension_loops(src,parts,set().union(*parts.values())-{site})
            assert not any(site in path for path in filtered.values())
    original = ''.join(f'void ref_{k:x}(X86 *c) {b}\n' for k,b in blocks.items())
    entries = ''.join(f'void fn_{k:08x}(X86 *RECOMP_CTX c) {blocks[k]}\n' for k in paths)
    if terrain:
        fast = header+entries
        for group in groups:
            digest = RA2_DRAW_DIGESTS[group[0]]
            assert sha256(''.join(blocks[k] for k in group).encode()).hexdigest()==digest
            fast = forward_region(fast,group,blocks,digest)
            assert forward_region(entries,group,blocks,'changed')==entries
    else:
        fast = search_loops(header+entries,paths,paths,blocks)
    if extra:
        if game=='omega':
            fast += (src/'extension.cpp').read_text()+'\n'
        original += ''.join(f'void ref_{k:x}(X86 *c) {b}\n' for k,b in bodies.items() if k not in blocks)
        for head,group in extra.items():
            digest = LOOP_DIGESTS[head]
            entry = f'void fn_{head:08x}(X86 *RECOMP_CTX c) {bodies[head]}\n'
            generated = forward_region(entry,group,bodies,digest)
            assert generated!=entry
            fast += generated
        paths.update(extra)
        assert all(blocks[k]==bodies[k] for k in blocks.keys() & bodies.keys())
        blocks.update(bodies)
    loops = {}
    hints = RA2_LOOPS if terrain else YURI_LOOPS
    examples = {0x785d30,0x787a5d} if terrain else {0x7cdaa0,0x7cf7cd,0x49919d}
    for name, group in parts.items():
        if not hints.intersection(group):
            continue
        text = (src/name).read_text()
        loops.update(local_loops(text,group,targets,hints))
        for pc in examples.intersection(group):
            assert not local_loops(text,group,targets-{pc},{pc})
            assert not local_loops(text,group,targets|{pc+0x5000000},{pc})
    assert loops.keys()==hints.intersection(targets)
    for head in sorted(examples):
        bodies = loops[head]
        assert not blocks.keys() & bodies.keys()
        blocks.update(bodies)
        paths[head] = tuple(bodies)
        entry = f'void fn_{head:08x}(X86 *RECOMP_CTX c) {bodies[head]}\n'
        fast += forward_region(entry,tuple(bodies),bodies)
        original += ''.join(f'void ref_{k:x}(X86 *c) {b}\n' for k,b in bodies.items())
    opt = ''.join(f'case {k}: fn_{k:08x}(&a);break;' for k in paths)
    ref = ''.join(f'case {k}: ref_{k:x}(&b);break;' for k in blocks)
    code = fast+original+'int main(){ for(unsigned head:{'+','.join(str(k)+'u' for k in paths)+'}){'
    code += r"""
  unsigned longest=0;
  bool frame=false,missing=false,alternate=false;
  for(unsigned seed=0;seed<20;seed++) for(unsigned budget=0;budget<=300;budget++){
    constexpr unsigned sp=2048, actor=4096, house=6144, sprite=8192, cell=12288;
    memset(memory,0,16384);
    X86 a={};
    a.eflags_df=1; a.eflags_misc=0x202; a.backedge_count=seed+1;
    a.r[4]=sp; a.eip=head;
    if(head==0x785d30 || head==0x7cdaa0){
      a.r[1]=actor;a.r[2]=house;
      memset(memory+actor,4,160);memset(memory+house,4,160);
      if(seed)wr8(house+seed,seed%2?0:5);
    }else if(head==0x787a5d || head==0x7cf7cd){
      a.r[0]=actor;a.r[1]=actor+2000;
      wr32(sp+4,0x200000);
      if(seed)wr32(actor+20*seed+12,0x1fffff);
    }else if(head==0x49919d){
      a.r[3]=actor;a.r[0]=house;a.r[5]=cell;a.r[7]=sprite;
      wr32(sp+0x20,128);
      wr32(0x887644,11000);wr32(0x87e8a4,11000);
      wr32(11000+28,seed==3?house+32:50000);wr32(11000+32,32);
      for(unsigned i=0;i<256;i++){wr8(actor+i,i%2?2:0);wr16(house+2*i,20);}
    }else if(head==0x4f8e34){
      a.r[6]=actor;
      wr32(actor+0x258,cell);wr32(actor+0x264,32);
      for(unsigned i=0;i<32;i++)wr32(cell+4*i,house);
      wr32(house+0x50,seed==1?2:-1);wr32(house+0x68,seed==2?actor:0);
      wr8(house+0x6d,seed==3);wr32(0x8809a0,seed==4?0:-1);
      wr32(0xa8e334,sprite);wr32(sprite,house);wr32(house+0xb4,4);
    }else if(head==0x4ec083){
      a.r[1]=actor;a.r[2]=128;a.r[6]=house;
      if(seed)wr32(actor+4*seed,house);
    }else if(head==0x66154d){
      a.r[2]=actor;a.r[7]=128;
      if(seed)wr8(actor+seed,1);
    }else if(head==0x3121840){
      wr32(sp+0x40,actor);wr32(sp+0x44,128);wr32(0x31c1ad4,house);
      if(seed)wr32(house+seed*4,1);
    }else if(head==0x4914d5){
      a.r[6]=actor;a.r[7]=128;a.r[2]=sprite;a.r[1]=cell;
      wr32(cell+4,house);wr8(house+1,243);
      for(unsigned i=0;i<128;i++)wr8(actor+i,(seed+i)%2);
    }else if(head==0x495120){
      a.r[1]=actor;a.r[2]=house;a.r[3]=sprite;a.r[5]=actor;a.r[7]=cell;
      wr32(0x887644,actor);wr32(0x87e8a4,actor);
      wr32(actor+28,seed==1?house+16:50000);wr32(actor+32,16);
      wr32(sp+0x28,128);wr32(sp+0x10,actor);wr32(sp+0x1c,10000);
      wr32(sp+0x2c,10500);wr32(actor+4,11000);wr16(11002,32);
      for(unsigned i=0;i<128;i++){wr16(house+i*2,i%5);wr8(10000+i,i%2);}
    }else if(head==0x437e23){
      a.r[7]=actor;a.r[5]=house;
      wr32(0x887644,cell);wr32(0x87e8a4,cell);wr32(cell+28,seed==2?0:50000);
      wr32(sp+0x80,seed==1?1:10);wr32(sp+0xa4,seed==3);wr32(sp+0xb0,seed==4);
    }else if(head==0x725947){
      wr32(0xb0f724,actor);wr32(0xb0f730,48);
      for(unsigned i=0;i<48;i++)wr32(actor+i*4,house);
      wr32(house,sprite);wr32(sprite+0x28,seed==2?0x12345:0x425150);
      a.r[6]=cell;a.r[7]=seed%2;
      if(seed==3)wr32(house+0xcc,cell);
    }else if(head==0x7c5f00){
      a.fpu_cw=seed==1?0x37f:0xf7f;a.fpu_tag=0xfffc;a.st[0]=-5.75;
      wr32(0x822d80,0xf7f);wr32(sp,0x20500);wr32(sp+4,seed==2?-1:1);
    }else if(head==0x6f3270){
      const unsigned methods[]={0x41c200,0x741490,0x459ee0,0x51faf0,0x123456};
      wr32(actor,house);wr32(house+0x88,methods[seed%5]);
      wr32(actor+0x520,125);wr32(actor+0x6c4,256);wr32(actor+0x6c0,384);
      a.r[1]=actor;wr32(sp,0x20500);
    }else if(head==0x6f8c10){
      a.r[1]=actor;wr32(sp,0x20500);wr32(actor+0x21c,house);
      wr32(0x8871e0,0x180000);wr8(0x181581,seed==4);
      wr8(house+0x1ec,seed==1);wr8(house+0x1ed,seed==2);wr32(0xa8b238,seed==3);
    }else if(head==0x70e140 || head==0x70e17e || head==0x31217d5){
      wr32(actor,house);wr32(house+0x84,0x6f3270);
      wr32(house+0x88,seed==1?0x123456:seed==2?0x51faf0:0x41c200);
      wr32(actor+0x520,sprite);wr32(actor+0x6c4,sprite);wr32(actor+0x6c0,sprite);
      wr32(sprite,sprite+64);wr32(sprite+64+0x40,0x41cfd0);
      wr32(sprite+0xdf8,2);wr32(0x31c1ad4,cell+512);wr32(cell+520,seed==3);
      if(head==0x70e17e){
        a.r[6]=actor;a.r[7]=seed;wr32(sp+8,0x20500);
        if(seed==3)wr32(house+0x88,0x459ee0);
        if(seed==4)wr32(house+0x88,0x741490);
      }else if(head==0x70e140){
        a.r[1]=actor;a.fpu_cw=0x37f;a.fpu_tag=0xffff;
        wr32(sp,0x20500);wr32(sp+4,seed==8?-1:seed);
        wr32(actor+0x150,seed==6?0xbf800000:0x3f800000);
        if(seed==4)wr32(house+0x88,0x741490);
        if(seed==3)wr32(house+0x88,0x459ee0);
      }else{
        if(seed==4)wr32(house+0x88,0x741490);
        if(seed>=4&&seed<=6)wr32(sprite+64+0x40,seed==4?0x465db0:seed==5?0x524d60:0x748180);
        a.r[6]=cell;a.r[3]=cell+256;
        for(unsigned i=0;i<64;i++)wr32(cell+4*i,actor);
      }
    }else if(head==0x4d9978){
      a.r[6]=actor;a.r[7]=seed==1?actor:house;a.r[3]=seed&1;
      wr32(actor+0x5d4,seed==2?house:0);wr32(actor+0x694,seed==3?sprite:0);
      wr32(sprite+0x6c,1);wr32(actor+0x218,seed==4?house:0);
      wr32(sp+28,0x20500);
    }else if(head==0x451b5e){
      a.r[1]=actor;a.r[2]=house;wr32(actor+4*seed,seed==19?0:house);
    }else if(head==0x5ffc98){
      a.r[1]=128;wr32(sp+0x14,actor);
      if(seed)wr8(actor+seed,1);
    }else if(head==0x496880){
      a.r[5]=actor;a.r[1]=house;a.r[2]=sprite;a.r[3]=127;a.r[6]=cell;
      wr32(sp+0x10,11000);wr16(11004,0x7bde);wr32(sp+0x28,15);
      wr32(0x887644,10500);wr32(10500+28,sprite+80);wr32(10500+32,80);
      for(int i=0;i<128;i++){
        wr8(actor+i,seed%2 && i%9==2?0:2);wr8(house+i,i%7-3);
        wr16(sprite+2*i,i%5?30:0);wr16(cell+2*i,65535-i);
      }
      if(seed==2){wr8(actor,0);wr8(actor+1,128);}
      if(seed==3)memset(memory+actor,0,128);
      if(seed==4)a.r[6]=house;
    }else if(head==0x411370){
      a.r[1]=actor;wr32(actor,house);wr32(actor+4,19);wr32(actor+0x10,2);wr32(actor+0x14,cell);
      wr32(house+0x70,seed==1?0x123456:0x4113b0);
      wr32(house+0x74,seed==2?0x123456:0x4113c0);
      wr32(house+0x7c,seed==3?0x123456:0x4112c0);
      wr32(sp,0x20500);wr32(sp+4,seed);wr32(sp+8,5);
    }else if(head==0x6a29d0){
      a.r[1]=actor;a.fpu_cw=seed==3?0x37f:0xf7f;a.fpu_tag=0xffff;
      wr32(0x7d8964,0xf7f);wr32(sp,0x20500);wr32(sp+4,sprite);wr32(sp+8,cell);
      wr32(sprite,seed*128);wr32(sprite+4,512);wr32(sprite+8,seed*4);
      wr32(0xabe568,1920);wr32(0xabe56c,1080);
    }else if(head==0x6a862a || head==0x6a862c){
      wr32(sp+0x1c,40);wr32(sp+0x20,39);wr32(sp+0x10,seed==1?0:5);
      wr32(0x8324e0+0xf0,seed==2?100:64);wr32(0x8324e0+0xf4,100);
      wr32(0x8324e0+0x138,0x180000);wr8(cell+0x11b,seed%3);
      for(int y=39;y<=40;y++)for(int x=40;x<=41;x++)wr32(0x180000+4*(512*y+x),cell);
    }else if(head==0x6a74f2 || head==0x6a76d4 || head==0x6a8477 ||
             head==0x6a74ee || head==0x6a76d0 || head==0x6a8473){
      const bool projection=head==0x6a8477 || head==0x6a8473;
      const auto coord=sp+(projection?0x60:0x10);
      a.r[0]=a.r[1]=a.r[7]=16;
      wr16(coord,seed==2?-6:40);wr16(coord+2,40);
      a.r[6]=actor;a.fpu_cw=seed==3?0x37f:0xf7f;a.fpu_tag=0xffff;
      wr32(0x7d8964,0xf7f);
      wr32(sp+(projection?0x10:(head==0x6a74f2 || head==0x6a74ee)?0x24:0x18),16);
      wr32(0x8324e0+0xf0,seed==5?100:64);wr32(0x8324e0+0xf4,100);
      wr32(0x8324e0+0x138,0x180000);
      wr32(0xabe568,1920);wr32(0xabe56c,1080);
      wr32(0xa40cd4,house);wr32(house,sprite);
      wr32(cell+0x44,seed==6?0:-1);wr32(cell+0x38,seed==7?0xffff:0);
      wr8(sprite+0x2b1,seed==8);wr32(sprite+0x2c0,seed>=9?3:0);
      wr32(sprite,actor);wr32(actor+0x9c,seed==9?0x123456:0x5293d0);
      wr32(sprite+0xa4,seed>=12?10000:0);wr8(sprite+0x2c4,seed==11);
      wr32(10000,2);wr32(10004,3);wr8(cell+0x11a,13);
      wr32(10000+0x14,seed==12?0:11000);wr32(11000+0x24,seed&4);
      for(unsigned i=0;i<16;i++)wr32(0x180000+4*((40-i)*512+40+i),seed==1?0:cell);
    }else if(head==0x43545c){
      wr32(0x839c6c,house);wr32(house+28,seed==2?0:50000);
      wr32(0x8315b4,sprite);wr32(sprite+28,50000);
      wr32(sp+0x88,seed);wr32(sp+0x20,10);wr32(sp+0xa0,seed==1?1:10);
      a.r[7]=actor;a.r[3]=seed==4;a.r[5]=house;
    }else if(head==0x48bee1 || head==0x48a6e3){
      a.r[1]=actor;a.r[3]=actor;a.r[6]=128;a.r[2]=head==0x48bee1?house:128;
      wr32(0x839c6c,house);wr32(house+28,50000);
      wr32(0x8315b4,sprite);wr32(sprite+28,50000);
      for(unsigned i=0;i<256;i++)wr8(actor+i,i%2?2:seed%2);
    }else if(head==0x6a9fac){
      constexpr unsigned vt=5760,vector=10240,camera=11000;
      wr32(0x8525ac,vector);wr32(0x83996c,camera);wr32(0x8525b8,35);
      for(int j=0;j<35;j++)wr32(vector+4*j,j%4?actor:house);
      wr32(actor,vt); wr32(house,7000); wr32(7000+0x2c,0x6e4b00);
      wr32(vt+0x2c,seed==1?0x123456:0x453c40);
      wr32(vt+0x124,0x450dd0);wr32(vt+0xa8,0x453c70);
      wr32(actor+0x88,128);wr32(actor+0x8c,128);
      wr32(actor+0x51c,seed==2);wr8(actor+0x5b7,seed==3);
      wr32(actor+0x50c,seed==4?50:900);wr32(actor+0x510,50);
      wr32(actor+0x514,20);wr32(actor+0x518,20);
      wr8(0xa40d13,seed==9);
      if(seed==5){wr32(actor+0x50c,10);wr32(actor+0x510,900);}
      if(seed==6)wr32(actor+0x50c,-40);
      if(seed==7){wr32(actor+0x50c,10);wr32(actor+0x510,-40);}
      if(seed==8)wr32(camera+180,3);
      if(seed==9)wr8(actor+0x5b7,1);
      if(seed==10)for(int j=0;j<35;j++)wr32(vector+4*j,house);
      if(seed==11 || seed==12){
        wr32(vector+4*6,12000);
        wr32(12000,seed==11?vt:13000);
        wr32(12000+0x88,128);wr32(12000+0x8c,128);
        wr32(12000+0x514,40);wr32(12000+0x518,40);
      }
      if(seed>=13){
        // Alternate different misses so replay depends on the previous
        // building's comparison, even across non-building entries.
        memcpy(memory+12000,memory+actor,0x5b8);
        wr32(12000+0x50c,seed==13?-40:50);
        wr32(12000+0x510,seed==14?-40:900);
        if(seed==15)wr8(12000+0x5b7,1);
        if(seed==16)wr32(12000+0x528,3);
        if(seed==17)wr32(12000+0x524,1);
        if(seed==18)wr32(12000+0x510,50);
        if(seed==19){wr32(actor+0x50c,50);wr32(actor+0x510,-40);wr32(12000+0x50c,900);}
        for(int j=2;j<35;j+=4)wr32(vector+4*j,12000);
      }
      wr32(sp+0x18,100);wr32(sp+0x1c,100);
      @BUILDING@
    }else if(head==0x48bf3d || head==0x48a71e || head==0x52d2c4){
      constexpr unsigned src=4096,z=4608,light=5120,dst=5632,h=6144,table=6656;
      for(int i=0;i<160;i++){
        wr8(src+i,seed%3==0&&i%7==1?0:2);wr8(h+i,i%5);
        wr16(z+2*i,i%3?100:0);wr16(table+2*i,i+47);
      }
      wr32(0x839c6c,7500);wr32(7500+28,z+80);wr32(7500+32,80);
      wr32(0x8315b4,7600);wr32(7600+28,light+80);wr32(7600+32,80);
      wr32(sp+0x10,7150);wr32(7154,table);wr32(sp+0x1c,7220);
      wr32(sp+0x20,127);wr32(sp+0x28,10);
      a.r[0]=z;a.r[1]=h;a.r[3]=src;a.r[5]=dst;a.r[7]=light;
      if(head==0x48a71e){
        a.r[1]=src;a.r[3]=h;a.r[5]=127;a.r[6]=dst;
        for(unsigned i=0;i<160;i++){wr16(dst+2*i,65535-i);wr8(h+i,i%7-3);}
        if(seed==2){wr8(src,0);wr8(src+1,128);}
        if(seed==3)memset(memory+src,0,160);
        // The depth write reads height again after the destination write.
        if(seed==4)a.r[6]=h;
      }
      if(head==0x52d2c4){
        wr32(0xa52f08,src);wr32(0xa52f0c,h);wr32(0xa52f10,table);
        wr32(0xa52f14,z);wr32(0xa52f18,light);wr32(0xa52f1c,dst);
        wr32(0xa52f20,7220);wr32(0xa52f54,seed==5?0xffff:10);
        wr32(0xa52f48,0x55a5);
        for(unsigned i=0;i<160;i++){
          wr16(light+2*i,i%3);wr16(7220+2*(i%3),4*(i%3));
        }
        if(seed==1)wr32(0xa52f18,light+4);
        if(seed==2)wr32(0xa52f14,z+4);
        if(seed==3)wr32(0xa52f08,0xa52f0c);
        if(seed==4)wr32(0xa52f1c,z);
        if(seed==6)wr32(0xa52f1c,h);
        a.r[0]=light;a.r[1]=z;a.r[6]=127;
      }
    }else if(head==0x6a9e5a){
      constexpr unsigned vt=4608,type=6656,vector=10240,camera=11000;
      wr32(0x8525ac,vector);wr32(0x83996c,camera);
      a.r[0]=12;wr32(sp+0x48,12);
      for(int j=0;j<=12;j++)wr32(vector+4*j,actor);
      wr32(actor,vt);wr32(vt+0x2c,seed==13?0x123456:0x6e4b00);
      wr32(vt+0x44,0x5d4f10);wr32(vt+0x124,0x6e4910);wr32(vt+0x84,0x6e4900);
      wr8(actor+0x7d,seed!=14);wr8(actor+0xb5,seed==15);
      wr32(actor+0xb0,house);wr32(house,type);wr32(type+0x9c,0x41c300);
      wr32(house+0xa4,seed==16?0:sprite);wr8(house+0x283,seed==17);
      wr32(actor+0xc0,seed==18?50:900);wr32(actor+0xc4,50);
      wr32(sp+0x18,100);wr32(sp+0x1c,100);
      wr16(sprite+2,13); wr16(sprite+4,30); wr16(sprite+6,seed%5);
      for(int i=0;i<3;i++){
        const auto p=sprite+8+i*24;
        wr16(p,seed+i*5);wr16(p+2,30-seed-i);
        wr16(p+4,seed%3?14:0);wr16(p+6,seed&1?7:0);
      }
      if(seed==1 || seed==7 || seed==11 || seed==19){
        // Right, bottom, left and top misses, including a different
        // object type between two terrain entries and an unknown exit.
        constexpr unsigned other=13000,methods=13500;
        wr16(sprite+6,2);
        wr32(actor+0xc0,seed==1?900:seed==11?-900:50);
        wr32(actor+0xc4,seed==7?900:seed==19?-900:50);
        wr32(other,methods);wr32(methods+0x2c,0x453c40);
        wr32(vector+44,other);
        if(seed==11){
          wr32(vector+20,14000);wr32(14000,14500);wr32(14500+0x2c,0x123456);
        }
        @PREFIX@
      }
    }else{
      a.r[6]=actor; a.r[3]=-4;
      wr32(sp+0x40,-4); wr32(sp+0x24,4); wr32(sp+0x54,-4);
      wr16(sp+0x62,-4); wr16(sp+0x58,30); wr16(sp+0x5a,30);
      wr32(sp+0x3c,seed==5?2:-1);
      wr32(sp+0x20,seed==6); wr32(sp+0x30,seed==7?-1:0);
      wr32(actor+0x21c,house); wr8(house+0x1ec,seed==1);
      wr8(house+0x1ed,seed==2); wr32(0xa8b238,seed==3);
      wr32(0x8871e0,0x180000);wr8(0x181581,seed==4);
      wr32(0x87f7e8+0xf4,seed==8?100:10);
      wr32(0x87f7e8+0xf8,100); wr32(0x87f7e8+0x13c,0x100000);
      for(unsigned y=26;y<=34;y++)for(unsigned x=26;x<=34;x++)
        wr32(0x100000+4*(y*512+x),seed==9?0:cell);
      wr32(cell+0xe8,seed==10?15000:0);
      wr32(cell+0xe4,seed==11?15000:0);
      wr32(actor+0x11c,seed==12?15000:0);
      // Stop after two or more vacant pairs, on either side of a ring.
      if(seed>=13 && seed<=16){
        unsigned x=seed%2?28:29,y=seed<15?26:34;
        if(head==0x6f976d){const auto tmp=x;x=y;y=tmp;}
        wr32(0x100000+4*(y*512+x),14000);
        wr32(14000+(seed%2?0xe8:0xe4),15000);
      }
      if(seed==17){wr32(0xa8b238,1);wr8(house+0x1ec,1);}
      if(seed==18)wr32(sp+0x30,50);
      if(seed==19){
        wr32(sp+0x40,3);a.r[3]=3;
      }
      @VACANT@
      wr32(0xabdc74,0);
    }
    X86 b=a;
    uint8_t before[16384],result[16384];
    memcpy(before,memory,sizeof(before));
    uint8_t globals[80],after[80];
    memcpy(globals,memory+0xa52f08,sizeof(globals));
    moBudget=budget; moLast=head;
    switch(head){@OPT@}
    const unsigned executed=1+budget-moBudget;
    assert(moBudget<=budget);
    if(executed>longest)longest=executed;
    memcpy(result,memory,sizeof(result));
    memcpy(after,memory+0xa52f08,sizeof(after));
    memcpy(memory+0xa52f08,globals,sizeof(globals));
    const auto outside=rd32(0xabdc74);
    memcpy(memory,before,sizeof(before));
    wr32(0xabdc74,0);
    for(unsigned i=0;i<executed;i++){
      if(i+1==executed)assert(b.eip==moLast);
      if(head==0x6a8477 || head==0x6a8473){
        frame|=b.eip==0x52b755;
        missing|=b.eip==0x52b761;
        alternate|=b.eip==0x52b730 && seed==9 && i+1==executed && a.eip==0x123456;
      }
      switch(b.eip){@REF@ default:assert(false);}
    }
    assert(!memcmp(&a,&b,sizeof(a)));
    assert(!memcmp(memory,result,sizeof(result)));
    assert(!memcmp(memory+0xa52f08,after,sizeof(after)));
    assert(outside==rd32(0xabdc74));
  }
  if(head==0x6a8477 || head==0x6a8473)assert(frame && missing && alternate);
  if(head==0x7c5f00)assert(longest==2);
  else if(head==0x6f3270)assert(longest==2);
  else if(head==0x6f8c10)assert(longest>=7);
  else if(head==0x411370)assert(longest==7);
  else if(head==0x6a29d0)assert(longest==8);
  // Alternate entries initialize the counter only once. Their backedges
  // branch to the original loop, which has its own budget assertion.
  else if(head==0x6a74ee || head==0x6a76d0)assert(longest==14);
  else if(head==0x6a8473)assert(longest==37);
  else if(head==0x6a862a)assert(longest==18);
  else if(head==0x6a862c)assert(longest==54);
  else if(head==0x70e140)assert(longest>=11);
  else if(head==0x437e23)assert(longest>=8);
  else if(head==0x43545c)assert(longest==7);
  else if(head==0x451b5e)assert(longest==42);
  else if(head==0x4d9978||head==0x70e17e)assert(longest>=10);
  else assert(longest>180u);
}}
""".replace('@OPT@',opt).replace('@REF@',ref)
    code = code.replace('@VACANT@', """
      if(seed==0 || seed==6 || seed==13 || seed==15 || seed==17){
        const unsigned cost=seed==6?41:seed==17?55:61;
        X86 probe=a;
        if(head==0x6f976d){
          assert(!vacant_pairs<true>(&probe,cost-1));
          assert(vacant_pairs<true>(&probe,cost)==cost && probe.r[3]==unsigned(-3));
        }else{
          assert(!vacant_pairs<false>(&probe,cost-1));
          assert(vacant_pairs<false>(&probe,cost)==cost && rd32(sp+64)==unsigned(-3));
          wr32(sp+64,-4);
        }
      }
    """ if not terrain else '')
    code = code.replace('@BUILDING@', """
      if(seed==0 || seed==5 || seed==6 || seed==7 || seed==9){
        X86 probe=a;
        // The initial non-building precedes two cached misses.
        const unsigned cost=4+(seed==6?18:seed==7?19:seed==0?16:17);
        assert(building_prefix(&probe,cost)==cost && probe.r[0]==2);
        wr32(sp+72,0);
      }
    """ if terrain else '')
    code = code.replace('@PREFIX@', """
        X86 probe=a;
        // An all-building tail must not trigger repeated lookahead.
        wr32(vector+48,other);
        assert(!terrain_prefix(&probe,300));
        wr32(vector+48,actor);
        assert(terrain_prefix(&probe,40)==4+(seed==1?33:seed==7?34:seed==11?35:36));
        assert(probe.r[0]==10);
        wr32(sp+0x48,12);
    """ if terrain else '')
    with TemporaryDirectory() as tmp:
        f=Path(tmp)/'compare.cpp'
        f.write_text(code)
        subprocess.run(['c++','-std=c++20','-O2','-I',root/'core/vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
        subprocess.run([f.with_suffix('')],check=True)
    print(game,'registers, memory and dispatch accounting OK')

for game in ('ra2','omega','yuri'):
    verify(game)
