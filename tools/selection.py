"""Add observed box-selection callbacks to a trusted local AOT package."""
import argparse
import json
import os
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from aot import compile_guest, dispatcher


def extend(source, destination, jobs, drag=False):
    meta = json.loads((source/'meta.json').read_bytes())
    game = meta['game']
    if game not in ('ra2','yuri') or (not drag and game!='ra2'):
        raise ValueError('unsupported selection profile')
    os.environ['GAME'] = game
    from startup import blocks, load, pefile, RA2_CALLBACKS
    _, tr, profile, blob, image = load(game,False)
    if meta['launcher'] or meta['sha256']!=profile['sha256']:
        raise ValueError('expected a matching game package')
    with pefile.PE(data=blob) as pe:
        code = [(image.base+s.VirtualAddress,image.base+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
    src = source/'src'
    parts = json.loads((src/'manifest.json').read_bytes())
    units = {pc:None for pcs in parts.values() for pc in pcs}
    old = set(units)
    # Verify both the callback argument and the observed indirect call.
    if drag and game=='ra2':
        target, caller = 0x62ead0, 0x781de9
        push, call, callee = 0x6295b8, 0x6295c1, 0x781d46
        indirect, signature = 0x781deb, bytes.fromhex('ff 55 14')
    elif drag:
        target, caller = 0x4ac2b0, 0x6da729
        push, call, callee = 0x4abce6, 0x4abceb, 0x6d9ff0
        indirect, signature = 0x6da72b, bytes.fromhex('ff d0')
    else:
        target, caller = 0x49c3f0, 0x6aad27
        push, call, callee = 0x49be56, 0x49be5b, 0x6aa610
        indirect, signature = push, bytes.fromhex('68 f0 c3 49 00')
        if target not in RA2_CALLBACKS or 0x49be50 not in old:
            raise ValueError('unexpected RA2 source')
    def matches(pc, expected):
        start=pc-image.base
        return image.data[start:start+len(expected)]==expected
    if (target in old or caller not in old or callee not in old or
        not matches(push,b'\x68'+target.to_bytes(4,'little')) or
        not matches(call,b'\xe8'+(callee-call-5).to_bytes(4,'little',signed=True)) or
        not matches(indirect,signature)):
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
    parser.add_argument('--drag',action='store_true',help='additional skirmish selection callback')
    args = parser.parse_args()
    extend(args.source,args.destination,args.j,args.drag)
