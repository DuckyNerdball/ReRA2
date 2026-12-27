"""Expand verified RA2/YR translations when exporting a private source kit."""
import argparse
import json
from pathlib import Path
import re
import shutil
import struct
from tempfile import TemporaryDirectory

from aot_audit import REQUIRED
from aot import dispatcher, guest_data
import startup

# Immediate pointers in translated instructions. A number inside .text alone
# is insufficient evidence: e.g. 0x646464 is also a palette colour.
LITERAL = re.compile(rb'/\* ([0-9a-f]{8}) (?:MOV [^,\n]+,|PUSH )0x([0-9a-f]{6,8}) \*/')
INDEXED = re.compile(rb'/\* [0-9a-f]{8} (?:CALL |JMP |MOV E[A-Z]{2},)dword ptr \[E[A-Z]{2}\*0x4 \+ 0x([0-9a-f]+)\] \*/')
# Non-padded starts verified against the locked profiles (CRT and callbacks).
EXTRA = {'ra2': {0x7852d4, 0x71d490, 0x4122c0},
         'yuri': {0x4f1700, 0x560480, 0x6137d0, 0x7cc1d4, 0x75a100, 0x412540, 0x7d9f66}}


def candidates(image, code, known, chunks, tables, extra):
    found = set()
    review = set()

    def consider(pc, table=False):
        if pc in known or not any(a <= pc < b for a,b in code):
            return
        off = pc-image.base
        padded = image.data[off-1] in (0xcc, 0xc3, 0x90) or image.data[off-3] == 0xc2
        seh_stub = image.data[off] == 0xb8 and image.data[off+5] == 0xe9
        if pc in extra or (not table and seh_stub) or (padded and
                           image.data[off] not in (0,0x90,0xcc)):
            found.add(pc)
        else:
            review.add(pc)

    indexed=set()
    for chunk in chunks:
        indexed.update(int(addr,16) for addr in INDEXED.findall(chunk))
        for m in LITERAL.finditer(chunk):
            consider(int(m[2],16))
    # An explicit indexed code reference can also name a writable table.
    # Only extend runs containing at least one already verified target.
    for address in indexed:
        off=address-image.base
        run=set()
        while 0<=off<=len(image.data)-4:
            pc,=struct.unpack_from('<I',image.data,off)
            if not any(a<=pc<b for a,b in code):
                break
            run.add(pc)
            off+=4
        if not run.isdisjoint(known):
            found.update(run.difference(known))
    # Grow runs of consecutive code pointers from a known, translated slot.
    # Do not promote arbitrary words in writable data to functions.
    for table in tables:
        for i,pc in enumerate(table):
            if (i and table[i-1] in known) or (i+1<len(table) and table[i+1] in known):
                consider(pc, True)
    return found, review-found


def expand(src, dest, game, launcher=False):
    if dest.exists():
        raise FileExistsError(dest)
    _,tr,profile,blob,image=startup.load(game,launcher)
    with startup.pefile.PE(data=blob,fast_load=True) as pe:
        code=[(image.base+s.VirtualAddress, image.base+s.VirtualAddress+s.Misc_VirtualSize)
              for s in pe.sections if s.Characteristics & 0x20000000]
        iat=pe.OPTIONAL_HEADER.DATA_DIRECTORY[12]
        tables=[]
        for s in pe.sections:
            if s.Name.rstrip(b'\0') != b'.rdata':
                continue
            tables.append(tuple(0 if iat.VirtualAddress <= s.VirtualAddress+4*i < iat.VirtualAddress+iat.Size else x
                                for i,(x,) in enumerate(struct.iter_unpack('<I',s.get_data()))))
    parts=json.loads((src/'manifest.json').read_bytes())
    units=dict.fromkeys(pc for pcs in parts.values() for pc in pcs)
    if int(profile['entry_va'],16) not in units:
        raise ValueError('wrong source profile')
    initial=set(units)
    required=set() if launcher else set(REQUIRED[game])
    chunks=((src/name).read_bytes() for name in parts)
    prior=src/'coverage.json'
    roots=set(json.loads(prior.read_bytes())['roots']) if prior.exists() else set()
    pending=set()
    limit=len(initial)+50000
    extra = ({0x4062ef,0x408004,0x40c5e4} if game=='ra2' else {0x4062ef,0x407f64,0x40bb24}) if launcher else EXTRA[game]
    while True:
        targets,review=candidates(image,code,units,chunks,tables,extra)
        targets.update(required-units.keys())
        pending.update(review)
        if not targets:
            break
        before=set(units)
        roots.update(targets)
        startup.blocks(tr,image,0,code,limit,units,sorted(targets),incremental=True,game=game)
        fresh=sorted(units.keys()-before)
        if len(units)>=limit or targets-units.keys():
            raise ValueError('incomplete AOT expansion')
        print(game, 'launcher' if launcher else 'main',len(targets),'roots',len(fresh),'blocks',flush=True)
        chunks=(units[pc].encode() for pc in fresh)
    fresh=sorted(units.keys()-initial)
    dest.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=dest.parent) as tmp:
        out=Path(tmp)/'src'
        shutil.copytree(src,out)
        header=(src/next(iter(parts))).read_text().split('void fn_',1)[0]
        for i in range(0,len(fresh),4096):
            pcs=fresh[i:i+4096]
            name=f'blocks_{pcs[0]:08x}_callback.cpp'
            with (out/name).open('x') as f:
                f.write(header+'\n'.join(units[pc] for pc in pcs))
            parts[name]=pcs
        (out/'manifest.json').write_text(json.dumps(parts))
        if launcher and fresh:
            (out/'main.cpp').write_text(dispatcher(sorted(units)))
        report=dict(profile=profile['sha256'], roots=sorted(roots), added=len(fresh),
                    review=sorted(pending-units.keys()))
        (out/'coverage.json').write_text(json.dumps(report,indent=2))
        raw=Path(tmp)/'mapped.bin'
        with startup.pefile.PE(data=blob) as pe:
            raw.write_bytes(pe.get_memory_mapped_image())
        (out/'pe.bin').write_bytes(guest_data(raw,out,image.base))
        out.rename(dest)
    print(game,len(fresh),'added,',len(report['review']),'unclassified literals')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game',choices=['ra2','yuri'])
    parser.add_argument('src',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    for sub in ('main','launcher'):
        expand(args.src/sub,args.output/sub,args.game,sub=='launcher')
