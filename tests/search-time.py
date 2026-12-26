"""Add timed search boundaries only to a disposable standalone RA2 build."""
import argparse
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory


def build(kit, dest, jobs):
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
    owner, = [name for name, pcs in parts.items() if events.keys() <= set(pcs)]
    text = (src/owner).read_text()
    for pc, args in events.items():
        signature=f'void fn_{pc:08x}(X86 *RECOMP_CTX c) {{'
        if text.count(signature)!=1:
            raise ValueError('unknown search boundary')
        text=text.replace(signature,signature+f'\n    {{uint32_t sp=c->r[4]; searchEvent({args});}}')
    text = '''extern "C" __attribute__((import_module("env"),import_name("searchEvent")))
void searchEvent(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
''' + text
    dest.mkdir(parents=True, exist_ok=False)
    with TemporaryDirectory(dir=dest) as tmp:
        root=Path(tmp)
        (root/'meta.json').write_text('{"game":"ra2","launcher":false}')
        for name in [*parts,'manifest.json']:
            if name!=owner:
                (root/name).symlink_to(src/name)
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
    args=parser.parse_args()
    build(args.kit.resolve(),args.output.resolve(),args.j)
