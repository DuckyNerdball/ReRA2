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


def complete(cache, extra, output):
    meta=json.loads((cache/'meta.json').read_bytes())
    os.environ['GAME']=meta['game']
    from startup import load, pefile, blocks
    _, tr, profile, blob, image = load(meta['game'],False)
    if profile['sha256']!=meta['sha256'] or meta['launcher']:
        raise ValueError('expected a matching game trace')
    with pefile.PE(data=blob) as pe:
        code=[(image.base+s.VirtualAddress,image.base+s.VirtualAddress+s.Misc_VirtualSize)
              for s in pe.sections if s.Characteristics & 0x20000000]
    units=collect(cache,extra)
    original=set(units)
    while True:
        needed=sorted(p for p in successors(units) if any(a<=p<b for a,b in code))
        if not needed:
            break
        before=len(units)
        blocks(tr,image,meta['entry'],code,before+200000,units,
               callbacks=needed,edges=set(),incremental=True)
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
    args=p.parse_args()
    complete(args.cache,args.merge,args.output)
