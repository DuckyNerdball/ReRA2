"""Extend a trusted AOT build using its local campaign-batch JSONL results."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re

from aot import collect, identity


def misses(rows, game, digest, compiled):
    for row in rows:
        if row['game'] != game or row['wasm'] != digest:
            raise ValueError('foreign batch results')
        if row.get('error') != 'missing-block':
            continue
        caller, target = int(row['caller'], 16), int(row['target'], 16)
        if caller not in compiled or target in compiled:
            raise ValueError('inconsistent batch and build manifest')
        yield row['mission'], caller, target


def tables(bodies, first, end):
    # Same constructor stores used by startup.virtual_entries.
    pattern = re.compile(r'MOV dword ptr \[.*?\],0x([0-9a-f]+) ')
    return {int(address,16) for body in bodies for address in pattern.findall(body)
            if first <= int(address,16) < end}


def dispatch(image, cs, caller, target, vtables, imports=None):
    offset = caller - image.base
    for ins in image.md.disasm(image.data[offset:offset+2048], caller):
        if ins.group(cs.CS_GRP_RET):
            return None
        if not (ins.group(cs.CS_GRP_CALL) or ins.group(cs.CS_GRP_JUMP)):
            continue
        if not ins.operands or ins.operands[0].type != cs.x86.X86_OP_MEM:
            return None
        mem = ins.operands[0].mem
        if mem.index:
            return None
        if mem.base and mem.disp % 4 == 0 and 0 <= mem.disp < 2048:
            slots = [mem.disp]
        elif not mem.base and (imports or {}).get(str(mem.disp)) == 'ole32.dll!OleSaveToStream':
            # web/storage.mjs calls IPersistStream::GetClassID and Save on
            # the guest instance while last_pc still points at this import.
            slots = [3*4, 6*4]
        else:
            return None
        for slot in slots:
            for table in sorted(vtables):
                start = table - image.base + slot
                if int.from_bytes(image.data[start:start+4], 'little') == target:
                    return f'{ins.address:#x} table {table:#x} slot {slot:#x}'
        return None


def complete(cache, extra, package, results, output):
    meta = json.loads((cache/'meta.json').read_bytes())
    if meta['launcher'] or meta != json.loads((package/'meta.json').read_bytes()):
        raise ValueError('wrong guest build')
    os.environ['GAME'] = meta['game']
    from startup import load, pefile, blocks, cs, VTABLE_START, VTABLE_END
    digest = hashlib.sha256((package/'debug.wasm').read_bytes()).hexdigest()
    manifest = json.loads((package/'src/manifest.json').read_bytes())
    compiled = {pc for part in manifest.values() for pc in part}
    known = collect(cache, extra)
    if not compiled <= known.keys():
        raise ValueError('missing input cache for the selected build')
    units = {pc: known[pc] for pc in compiled}
    _, tr, profile, blob, image = load(meta['game'], False)
    if profile['sha256'] != meta['sha256']:
        raise ValueError('installed image changed')
    with pefile.PE(data=blob) as pe:
        code = [(image.base+s.VirtualAddress, image.base+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
    vtables = tables(units.values(), VTABLE_START, VTABLE_END)
    needed = set()
    image.md.detail = True
    rows = map(json.loads, results.read_text().splitlines())
    for mission, caller, target in misses(rows, meta['game'], digest, compiled):
        if not any(lo <= target < hi for lo,hi in code):
            raise ValueError('target outside guest code')
        # Reuse previously accepted callbacks. A new address also needs an
        # observed indirect instruction and a matching slot in a known table.
        reason = 'cached' if target in known else dispatch(image, cs, caller, target, vtables, meta['imports'])
        if not reason:
            raise ValueError(f'unverified dispatch {caller:#x} -> {target:#x}')
        print(mission, hex(caller), hex(target), reason)
        needed.add(target)
    if needed:
        blocks(tr, image, meta['entry'], code, len(compiled)+8000, units,
               callbacks=sorted(needed), edges=set(), incremental=True)
    if not needed <= units.keys():
        raise ValueError('translation limit reached')
    fresh = {pc: units[pc] for pc in sorted(units.keys()-compiled)}
    if any(known[pc] != fresh[pc] for pc in fresh.keys() & known.keys()):
        raise ValueError('conflicting block')
    with output.open('x') as f:
        json.dump(dict(identity=identity(cache), blocks=fresh), f)
    print('distinct targets', len(needed), 'blocks', len(fresh))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ['cache','package','results','output']:
        parser.add_argument(key, type=Path)
    parser.add_argument('--merge', type=Path, action='append', default=[])
    args = parser.parse_args()
    complete(args.cache, args.merge, args.package, args.results, args.output)
