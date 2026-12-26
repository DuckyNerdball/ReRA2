"""Add the observed RA2 box-selection callback to a trusted local AOT package."""
import argparse
import json
import os
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from aot import compile_guest, dispatcher


def extend(source, destination, jobs):
    os.environ['GAME'] = 'ra2'
    from startup import blocks, load, pefile, RA2_CALLBACKS
    meta = json.loads((source/'meta.json').read_bytes())
    _, tr, profile, blob, image = load('ra2',False)
    if meta['game']!='ra2' or meta['launcher'] or meta['sha256']!=profile['sha256']:
        raise ValueError('expected a matching RA2 game package')
    with pefile.PE(data=blob) as pe:
        code = [(image.base+s.VirtualAddress,image.base+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
    src = source/'src'
    parts = json.loads((src/'manifest.json').read_bytes())
    units = {pc:None for pcs in parts.values() for pc in pcs}
    old = set(units)
    # At 49be56 the guest passes this function to 6aa610 as an argument.
    # The indirect call in block 6aad27 is reached when a unit is in the box.
    target = 0x49c3f0
    if (target not in RA2_CALLBACKS or target in old or not {0x49be50,0x6aad27} <= old or
        image.data[0x49be56-image.base:0x49be60-image.base] != bytes.fromhex('68 f0 c3 49 00 e8 b0 e7 20 00')):
        raise ValueError('unexpected selection callback or already translated')
    blocks(tr,image,meta['entry'],code,len(old)+8000,units,
           callbacks=[target],edges=set(),incremental=True)
    added = sorted(units.keys()-old)
    if target not in added or len(added)>=8000:
        raise ValueError('incomplete callback translation')
    header = (src/next(iter(parts))).read_text().split('void fn_',1)[0]
    name = f'blocks_{target:08x}_callback.cpp'
    if destination.exists() or source.resolve() in destination.resolve().parents:
        raise ValueError('use a new sibling directory')
    with TemporaryDirectory(dir=destination.parent) as tmp:
        out = Path(tmp)/'package'
        shutil.copytree(source,out)
        src = out/'src'
        (src/name).write_text(header+'\n'.join(units[pc] for pc in added))
        parts[name] = added
        (src/'manifest.json').write_text(json.dumps(parts))
        (src/'main.cpp').write_text(dispatcher(sorted(units)))
        compile_guest(src,out,jobs,2)
        out.rename(destination)


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path)
    parser.add_argument('destination',type=Path)
    parser.add_argument('-j',type=int,default=4)
    args = parser.parse_args()
    extend(args.source,args.destination,args.j)
