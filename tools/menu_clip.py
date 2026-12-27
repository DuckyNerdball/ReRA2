"""Prepare the pinned silent menu loop for a private local staging tree."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess

# Use only the full-size silent loop in the user's local language archive.
LOOPS = {
    'ra2': ('language.mix', 52913656, 37740228,
            '870c3bcc596e8690c55077a4c651f88d0dbc35f2a786c6c4891df8ffdb9ce192'),
    'yuri': ('langmd.mix', 84643142, 75361138,
             'a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789'),
}


def menu_clip(package, output):
    mount = json.loads((package/'mount.json').read_text())
    if mount['game'] not in LOOPS or mount['image'] != 'assets.bin':
        raise ValueError('expected a local RA2 or Yuri package')
    name, length, offset, digest = LOOPS[mount['game']]
    [(start, end)] = mount['entries'][name]
    if end - start != length:
        raise ValueError(f'unexpected {name} size')
    with (package/'assets.bin').open('rb') as image:
        image.seek(start)
        archive = image.read(length)
    if hashlib.sha256(archive).hexdigest() != digest:
        raise ValueError(f'unrecognized {name}')
    size, frames, _, _, w, h, rate, divisor, _, tracks = struct.unpack_from('<10I', archive, offset + 4)
    if (frames, w, h, rate, divisor, tracks) != (431, 632, 570, 15, 1, 0):
        raise ValueError('unexpected menu loop')
    subprocess.run(['ffmpeg', '-n', '-loglevel', 'error', '-f', 'bink', '-i', 'pipe:0',
                    '-map', '0:v:0', '-an', '-c:v', 'libvpx-vp9', '-b:v', '0', '-crf', '22',
                    '-threads', '3', '-row-mt', '1', '-speed', '4', '-pix_fmt', 'yuv420p', output],
                   input=archive[offset:offset+size+8], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    menu_clip(args.package, args.output)
