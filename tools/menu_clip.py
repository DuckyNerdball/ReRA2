"""Prepare the pinned silent menu loop for a private local staging tree."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess

LANGMD = 'a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789'
OFFSET = 75361138


def menu_clip(package, output):
    mount = json.loads((package/'mount.json').read_text())
    if mount['game'] != 'yuri' or mount['image'] != 'assets.bin':
        raise ValueError('expected a local Yuri package')
    [(start, end)] = mount['entries']['langmd.mix']
    if end - start != 84643142:
        raise ValueError('unexpected langmd.mix size')
    with (package/'assets.bin').open('rb') as image:
        image.seek(start)
        archive = image.read(end - start)
    if hashlib.sha256(archive).hexdigest() != LANGMD:
        raise ValueError('unrecognized langmd.mix')
    size, frames, _, _, w, h, rate, divisor, _, tracks = struct.unpack_from('<10I', archive, OFFSET + 4)
    if (frames, w, h, rate, divisor, tracks) != (431, 632, 570, 15, 1, 0):
        raise ValueError('unexpected menu loop')
    subprocess.run(['ffmpeg', '-n', '-loglevel', 'error', '-f', 'bink', '-i', 'pipe:0',
                    '-map', '0:v:0', '-an', '-c:v', 'libvpx-vp9', '-b:v', '0', '-crf', '22',
                    '-threads', '3', '-row-mt', '1', '-speed', '4', '-pix_fmt', 'yuv420p', output],
                   input=archive[OFFSET:OFFSET+size+8], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    menu_clip(args.package, args.output)
