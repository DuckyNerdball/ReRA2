"""Compare two fixed-clock SOV01T movement replays without touching live saves."""
import argparse
import os
import re
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]


def snapshot(lines):
    frames = []
    start = None
    dispatched = False
    for line in lines:
        if line.startswith('ROSTER '):
            match = re.fullmatch(r'ROSTER (\d+) (\d+) ([0-9a-f]{64})', line)
            if not match or int(match[1]) != len(frames) + 1:
                raise ValueError(f'bad roster at step {len(frames)+1}')
            frames.append((int(match[2]), match[3]))
        elif line.startswith('COPIED '):
            match = re.fullmatch(r'COPIED (1|7) 10000 pending 0', line)
            if not match or start is not None:
                raise ValueError('unexpected order batch')
            start = int(match[1])
        elif line.startswith('DISPATCH '):
            dispatched = line == 'DISPATCH 256 10000 0 0 16'
    if start is None or len(frames) != start + 109 or not dispatched:
        raise ValueError(f'incomplete army replay ({len(frames)} steps)')
    return frames


def replay(module, fixture, launcher, save):
    with TemporaryDirectory(dir=ROOT/'build') as tmp:
        root = Path(tmp)
        (root/'launcher').mkdir()
        for name in ('assets.bin','meta.json','mount.json','pe.bin','server.bin',
                     'launcher/meta.json','launcher/pe.bin'):
            (root/name).symlink_to((fixture/name).resolve(strict=True))
        (root/'debug.wasm').symlink_to(module.resolve(strict=True))
        (root/'launcher/debug.wasm').symlink_to(launcher.resolve(strict=True))
        env = dict(CONSCRIPTS='10000', ARMY_STREAM='1', LOAD_SAVE=str(save.resolve(strict=True)))
        for key in ('PATH', 'HOME', 'TMPDIR', 'ARMY_CENSUS', 'ARMY_FORMATION', 'ARMY_GROUND'):
            if key in os.environ:
                env[key] = os.environ[key]
        run = subprocess.run(['node', ROOT/'tests/startup.mjs', '.'], cwd=root,
                             env=env, stdout=subprocess.PIPE, text=True, check=True)
        return run.stdout.splitlines()


def compare(left, right):
    a, b = snapshot(left), snapshot(right)
    if len(a) != len(b):
        raise ValueError("replays started orders at different steps")
    for step, (before, after) in enumerate(zip(a, b), 1):
        if before != after:
            raise ValueError(f'first roster mismatch at step {step}: {before} != {after}')
    print(f'{len(a)} consecutive live E2 roster and position digests match')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('baseline', type=Path)
    parser.add_argument('candidate', type=Path)
    parser.add_argument('--logs', action='store_true', help='compare existing startup logs')
    parser.add_argument('--fixture', type=Path, default=ROOT/'build/drag-ra2')
    parser.add_argument('--launcher', type=Path, default=ROOT/'build/source-wasm/ra2-launcher.wasm')
    parser.add_argument('--save', type=Path, default=ROOT/'build/benchmarks/sov01t-placed.r2save')
    args = parser.parse_args()
    def collect(path):
        if args.logs:
            return path.read_text().splitlines()
        return replay(path, args.fixture, args.launcher, args.save)
    compare(collect(args.baseline), collect(args.candidate))
