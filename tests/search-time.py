"""Add timed search boundaries only to a disposable standalone RA2 build."""
import argparse
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from contextlib import nullcontext
from unittest.mock import patch


def build(kit, dest, jobs, queries=False, components=False, origins=False, requests=False):
    origins=origins or requests
    sys.path.insert(0, str(kit/'tools'))
    import aot
    src = kit/'src/ra2/main'
    parts = json.loads((src/'manifest.json').read_text())
    # The entry pushes 4 registers and reserves 0x4c bytes. Both return
    # blocks still have this frame, including the expansion counter at +40.
    events = {
        0x427370: '0, sp, rd32(sp+12), rd32(rd32(sp+4)), rd32(rd32(sp+8)), rd32(sp+20)',
        0x427d0f: '1, sp+92, rd32(sp+40), c->r[7], 0, 0',
        0x427d2e: '2, sp+92, rd32(sp+40), 0, 0, 0',
    }
    declaration = '''extern "C" __attribute__((import_module("env"),import_name("searchEvent")))
void searchEvent(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
'''
    profiling=nullcontext()
    if queries or components:
        import hot_blocks
        original=hot_blocks.specialize

        def instrument(src,parts,main,headers,work,*args,**kwargs):
            original(src,parts,declaration+main,headers,work,*args,**kwargs)
            header=work/'x86.h'
            with header.open('a') as out:
                out.write("""
#ifdef __cplusplus
inline unsigned querySeed[3]={1,1,1}, queryTotal[3], querySample;
#endif
""")
        profiling=patch.object(hot_blocks,'specialize',instrument)
        # Pairs of empty and real intervals use the same host timer and
        # probability. Sampling every call would dominate the guest work.
        intervals=[(0x427814,0x427837)]
        if components:
            intervals.extend([(0x42784f,0x42786c),(0x4278fb,0x427912)])
        for tag,(entry,exit_pc) in enumerate(intervals):
            events[entry]=f"""++queryTotal[{tag}];
                unsigned &seed=querySeed[{tag}];
                seed=seed*1664525u+1013904223u;
                querySample=seed>>24;
                if(querySample<2){{
                    searchEvent(3,sp,{tag},0,0,0);
                    if(!querySample)searchEvent(4,sp,0,0,0,0);
                }}"""
            events[exit_pc]='if(querySample==1)searchEvent(5,sp,0,0,0,0);'
        for pc in (0x427d0f,0x427d2e):
            events[pc]=events[pc].rsplit(',',1)[0]+', queryTotal[0]'
    owner, = [name for name, pcs in parts.items() if events.keys() <= set(pcs)]
    text = (src/owner).read_text()
    for pc, args in events.items():
        signature=f'void fn_{pc:08x}(X86 *RECOMP_CTX c) {{'
        if text.count(signature)!=1:
            raise ValueError('unknown search boundary')
        code=args if pc not in (0x427370,0x427d0f,0x427d2e) else f'searchEvent({args});'
        if origins and pc==0x427370:
            # 6 arguments + return PC, then 0x20 locals and four saved registers.
            code+=' searchEvent(7,sp,rd32(sp+0x4c),rd32(sp+16),rd32(sp+24),rd32(sp+0x58));'
            if requests:
                # From the inner stack to the caller of 4c3000:
                # 0x4c + 7 args + return + 0x14 locals + 2 saved registers
                # + 6 args + return + 0x1f9c locals + 4 saved registers.
                # +0x68 now contains arg6 (the outer slot was reused at 42a3e2).
                code+=' searchEvent(9,sp,rd32(sp+0x88),rd32(sp+0x2050),rd32(c->r[1]+0x3c),rd32(sp+0x68));'
        if (queries or components) and pc==0x427370:
            code='queryTotal[0]=queryTotal[1]=queryTotal[2]=0; '+code
        if components and pc in (0x427d0f,0x427d2e):
            code='searchEvent(6,sp+92,queryTotal[1],queryTotal[2],0,0); '+code
        text=text.replace(signature,signature+f'\n    {{uint32_t sp=c->r[4]; {code}}}')
    text = declaration + text
    dest.mkdir(parents=True, exist_ok=False)
    with profiling, TemporaryDirectory(dir=dest) as tmp:
        root=Path(tmp)
        (root/'meta.json').write_text('{"game":"ra2","launcher":false}')
        for name in [*parts,'manifest.json']:
            if name!=owner:
                (root/name).symlink_to(src/name)
        if requests:
            entry,=[name for name,pcs in parts.items() if 0x4c3000 in pcs]
            if entry==owner:
                raise ValueError('expected separate movement caller translation')
            signature='void fn_004c3000(X86 *RECOMP_CTX c) {'
            block=(src/entry).read_text()
            if block.count(signature)!=1:
                raise ValueError('unknown movement caller')
            hook=' searchEvent(8,c->r[4],rd32(c->r[4]),c->r[1],rd32(c->r[1]+0x4d0),rd32(c->r[4]+8));'
            (root/entry).unlink()  # temporary link only
            (root/entry).write_text(declaration+block.replace(signature,signature+hook))
        (root/owner).write_text(text)
        aot.compile_guest(root,root,jobs,2,fast_army=True,peer=True,simd_display=True,
                          core=kit/'core',path_queries=True,audio=True,bulk=True)
        (root/'debug.wasm').rename(dest/'ra2.wasm')
        (root/'meta.json').rename(dest/'meta.json')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('-j',type=int,default=8)
    parser.add_argument('--queries',action='store_true')
    parser.add_argument('--components',action='store_true')
    parser.add_argument('--origins',action='store_true')
    parser.add_argument('--requests',action='store_true')
    args=parser.parse_args()
    build(args.kit.resolve(),args.output.resolve(),args.j,args.queries,args.components,args.origins,args.requests)
