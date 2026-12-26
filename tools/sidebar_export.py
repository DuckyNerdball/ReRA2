"""Extend a private translation cache once, before exporting a standalone kit."""
from pathlib import Path
import json
import sys
from startup import SIDEBAR_CALLBACKS, GAME, blocks, load, pefile


def extend(package):
    src = package/'src'
    manifest = src/'manifest.json'
    parts = json.loads(manifest.read_bytes())
    known = {pc for pcs in parts.values() for pc in pcs}
    targets = [pc for pc in SIDEBAR_CALLBACKS[GAME] if pc not in known]
    if not targets:
        return
    _, tr, profile, blob, image = load(GAME)
    if json.loads((package/'meta.json').read_bytes())['sha256'] != profile['sha256']:
        raise ValueError('translation cache and game differ')
    with pefile.PE(data=blob, fast_load=True) as pe:
        code = [(image.base+s.VirtualAddress, image.base+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
    units = dict.fromkeys(known)
    limit = len(known)+4096
    blocks(tr, image, int(profile['entry_va'],16), code, limit, units,
           callbacks=targets, incremental=True)
    fresh = sorted(units.keys()-known)
    if not set(targets).issubset(fresh) or len(units)>=limit:
        raise ValueError('incomplete sidebar callback translation')
    name = f'blocks_{fresh[0]:08x}.cpp'
    header = (src/next(iter(parts))).read_text().split('void fn_',1)[0]
    with (src/name).open('x') as out:
        out.write(header+'\n'.join(units[pc] for pc in fresh))
    parts[name] = fresh
    manifest.with_suffix('.new').write_text(json.dumps(parts))
    manifest.with_suffix('.new').replace(manifest)
    print(GAME, name, len(fresh), 'new blocks')


if __name__ == '__main__':
    extend(Path(sys.argv[1]))
