"""Compare BLEED RED region exits with the unfused private translations."""
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from hot_blocks import OMEGA_REGIONS, fuse_regions

kit = Path(sys.argv[1]) if len(sys.argv)>1 else root/'generated'
src = kit/'src/omega/main'
core = root/'core' if kit == root/'generated' else kit/'core'
parts = json.loads((src/'manifest.json').read_bytes())
code = r"""
#include <cassert>
#include <initializer_list>
#include "x86.h"
static uint8_t memory[0xc00000];
uint8_t *g_mem=memory;
uint32_t g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch;
unsigned moBudget,moLast;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
#define recomp_return(c) ((void)0)
#define recomp_jump(c,t) ((c)->eip=(t))
"""
cases,heads=[],[]
for region in OMEGA_REGIONS:
    source=''
    for pc in region:
        owner,=[name for name,pcs in parts.items() if pc in pcs]
        text=(src/owner).read_text()
        pos=text.index(f'void fn_{pc:08x}(')
        source+=text[pos:text.index('\n}',pos)+2]+'\n'
        cases.append(f'case {pc}: fn_{pc:08x}(&b); break;')
    targets=set(region)
    for pc in region:
        assert fuse_regions(source,region,targets | {pc+0x5000000})==source
    fused=fuse_regions(source,region,targets)
    assert 'goto local_' in fused
    if region[0] == 0x707acd:
        assert 'moBudget-=2' in fused
        changed = source.replace('CMP dword', 'unreviewed CMP dword')
        assert 'moBudget-=2' not in fuse_regions(changed,region,targets)
    code+=source+fused.replace('void fn_', 'void opt_')
    entries = region if region[0] == 0x7579f0 else region[:1]
    for entry in entries:
        heads.append(f'case {entry}: opt_{entry:08x}(&a); break;')
code+='int main(){for(unsigned pc:{'+','.join(str(r[0])+'u' for r in OMEGA_REGIONS)+'}) {'
code+=r"""
  for(unsigned slices=1;slices<=(pc==0x7579f0?2u:1u);slices++)
  for(unsigned budget=0;budget<48;++budget)for(unsigned seed=0;seed<(pc==0x7579f0?8u:6u);++seed){
    memset(memory,0,8192);
    memset(memory+0xaa1000,0,512);
    wr32(0xaa10bc,3000); wr32(0xaa10b8,3200);
    wr32(0xaa10c8,3400); wr32(0xaa10cc,3600);
    wr32(0xaa10d0,3800); wr32(0xaa10c0,4000);
    // Exercise depth comparisons and both outcomes of the reference scans.
    memset(memory+0xb1d5e0,seed&1?255:0,65537);
    memset(memory+0xb2ff78,0,65537);
    X86 a={};
    a.eip=pc;
    a.r[0]=0; a.r[1]=256; a.r[2]=0x100; a.r[4]=512;
    a.r[5]=seed?1024:0; a.r[6]=2048; a.r[7]=1024;
    wr32(512+0x28,1);
    wr32(2048+0xe8,4); wr32(2048+0xe4,4096);
    wr32(512+0x4c,14);
    wr32(2048+0x304+4*seed,1024);
    wr8(2048,8); wr8(2049,3); wr8(2050,9); wr8(2051,4);
    wr8(0xb41181,37);
    if(pc==0x707acd){
        a.r[0]=4096; a.r[1]=seed==5?9:seed==4?1:8;
        a.r[3]=0x1234;
        for(unsigned j=0;j<9;j++)wr32(4096+4*j,(j&seed)?17:a.r[5]);
    }
    if(pc==0x7579f0){
        // Two rows, two layers, one empty span and both depth outcomes.
        wr32(256,3000); wr32(256+8,2048); wr32(256+0x10,1); wr32(256+0x14,2);
        wr8(256+0x30,seed?2:0); wr8(256+0x31,2); wr8(256+0x32,5);
        wr32(3004,0xffffffffu);
        wr8(2048,2); wr8(2049,3); wr8(2050,9); wr8(2051,4);
        wr16(256+0x2a,0x100); wr16(256+0x2e,0x100);
        if(seed>=6){
            // Keep crossing the inner backedge, then exit through the outer
            // loop. Alternate occluded and visible pixels across x wrap.
            a.r[7]=0xfa00;
            wr8(256+0x32,26); wr8(2049,24);
            for(unsigned i=0;i<24;i++){
                wr8(2050+i*2,9); wr8(2051+i*2,4);
                if(i%3==0) wr8(0xb1d5e0+0x400+((252+i)&255),255);
            }
        }
    }
    X86 b=a;
    uint8_t initial[8192],result[8192],planes[0x24000],before[0x24000];
    uint8_t tile[512], original[512];
    memcpy(original,memory+0xaa1000,sizeof(original));
    memcpy(before,memory+0xb1d5e0,sizeof(before));
    memcpy(initial,memory,sizeof(initial));
    // Yield anywhere in a span and resume from the saved PC with a
    // second slice. Compare both slices with a single uninterrupted trace.
    unsigned executed=0;
    for(unsigned pass=0;pass<slices;pass++){
      if(pass && (moBudget || a.eip<0x7579f0 || a.eip>0x757ba0))break;
      const auto allowance=pass?(seed>=6?8191u:13u):budget;
      moBudget=allowance; moLast=a.eip;
      switch(a.eip){
""" + '\n'.join(heads) + r"""
        default:assert(false);
      }
      assert(moBudget<=allowance);
      executed+=1+allowance-moBudget;
    }
    memcpy(result,memory,sizeof(result));
    memcpy(planes,memory+0xb1d5e0,sizeof(planes));
    memcpy(tile,memory+0xaa1000,sizeof(tile));
    memcpy(memory+0xaa1000,original,sizeof(original));
    memcpy(memory,initial,sizeof(initial));
    memcpy(memory+0xb1d5e0,before,sizeof(before));
    for(unsigned i=0;i<executed;i++){
      if(i+1==executed)assert(moLast==b.eip);
      switch(b.eip){
""" + '\n'.join(cases) + r"""
      default:assert(false);
      }
    }
    assert(!memcmp(memory+0xaa1000,tile,sizeof(tile)));
    assert(!memcmp(memory,result,sizeof(result)));
    assert(!memcmp(memory+0xb1d5e0,planes,sizeof(planes)));
    assert(!memcmp(&a,&b,sizeof(a)));
  }
}}
"""
with TemporaryDirectory() as tmp:
    f=Path(tmp)/'regions.cpp'
    f.write_text(code)
    subprocess.run(['c++','-std=c++20','-O2','-I',core/'vendor/recomp-kit/runtime',f,'-o',f.with_suffix('')],check=True)
    subprocess.run([f.with_suffix('')],check=True)
print('Omega regions match single-block execution across slice boundaries')
