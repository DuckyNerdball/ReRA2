"""Translate direct successors missing from a trusted diagnostic trace."""
import argparse
import json
import os
from pathlib import Path
import re

from aot import collect, identity


def successors(units):
    # The translator emits both direct branches and post-call continuations.
    pattern = re.compile(r'(?:recomp_(?:call|jump)\(c, 0x|TAIL_FN\()([\da-f]+)(?:u)?\)')
    return {int(pc,16) for body in units.values() for pc in pattern.findall(body)} - units.keys()


def array_constructors(bodies):
    # RA2's vector constructor loads its fourth argument into EBX at
    # 0x40aed8 and calls it at 0x40aeec. Require all pushes in one block.
    for body in bodies:
        if 'CALL 0x40aed0 ' not in body:
            continue
        before = body.split('CALL 0x40aed0 ',1)[0]
        pushes = re.findall(r'/\* [0-9a-f]+ PUSH ([^*]+?) \*/',before)
        if len(pushes)>=4 and re.fullmatch(r'0x[0-9a-f]+',pushes[-4]):
            yield int(pushes[-4],16)


def complete(cache, extra, output, virtual=False):
    meta=json.loads((cache/'meta.json').read_bytes())
    os.environ['GAME']=meta['game']
    from startup import load, pefile, blocks, virtual_entries, RA2_CALLBACKS
    _, tr, profile, blob, image = load(meta['game'],False)
    if profile['sha256']!=meta['sha256'] or meta['launcher']:
        raise ValueError('expected a matching game trace')
    with pefile.PE(data=blob) as pe:
        code=[(image.base+s.VirtualAddress,image.base+s.VirtualAddress+s.Misc_VirtualSize)
              for s in pe.sections if s.Characteristics & 0x20000000]
    units=collect(cache,extra)
    original=set(units)
    pending=units
    while True:
        targets=successors(pending)
        if virtual:
            # Contiguous function pointers in tables stored by translated
            # constructors. Stop each table at its first non-code entry.
            targets.update(virtual_entries(image,code,pending.values(),2048))
            if meta['game']=='ra2':
                targets.update(array_constructors(pending.values()))
                for body in pending.values():
                    if 'PUSH 0x' in body:
                        targets.update(int(p,16) for p in re.findall(r'PUSH 0x([0-9a-f]+) ',body)
                                       if int(p,16) in RA2_CALLBACKS)
        needed=sorted(p for p in targets-units.keys() if any(a<=p<b for a,b in code))
        if not needed:
            break
        before=len(units)
        keys=set(units)
        blocks(tr,image,meta['entry'],code,before+200000,units,
               callbacks=needed,edges=set(),incremental=True)
        pending={p:units[p] for p in units.keys()-keys}
        if len(units)==before:
            raise ValueError(f'unresolved target {needed[0]:#x}')
    fresh={pc:units[pc] for pc in sorted(units.keys()-original)}
    with output.open('x') as out:
        json.dump(dict(identity=identity(cache),blocks=fresh),out)
    print('input',len(original),'added',len(fresh),'total',len(units))


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('cache',type=Path)
    p.add_argument('output',type=Path)
    p.add_argument('--merge',type=Path,action='append',default=[])
    p.add_argument('--virtual',action='store_true',help='include constructor-referenced virtual tables')
    args=p.parse_args()
    complete(args.cache,args.merge,args.output,args.virtual)
