"""Compile a private peer-test variant from a pinned direct-skirmish package."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from aot import compile_guest


def build(source, dest, jobs):
    dest.mkdir()
    for name in ('meta.json', 'mount.json', 'pe.bin', 'server.bin', 'assets.bin', 'launcher', 'src'):
        (dest/name).symlink_to((source/name).resolve())
    compile_guest(dest/'src', dest, jobs, 2, peer=True)
    record = {k:sha256((d/'debug.wasm').read_bytes()).hexdigest()
              for k,d in [('source',source),('wasm',dest)]}
    (dest/'peer.json').write_text(json.dumps(record))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('destination', type=Path)
    parser.add_argument('-j', type=int, default=6)
    args = parser.parse_args()
    build(args.source, args.destination, args.j)
