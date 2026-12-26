"""Compile the private source kit using only Python and Emscripten."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import aot

ROOT = Path(__file__).resolve().parents[1]
TARGETS = {
    'ra2-launcher': ('ra2', True, {}),
    'yuri-launcher': ('yuri', True, {}),
    'ra2': ('ra2', False, {}),
    'yuri': ('yuri', False, {}),
    'all01t': ('ra2', False, {'fast_ra2': True}),
    'sov01t': ('ra2', False, {'fast_army': True}),
    'all07smd': ('yuri', False, {'static_arena': True}),
}


def build(output, names, jobs, development=False):
    if jobs < 1:
        raise ValueError('jobs must be positive')
    expected = json.loads((ROOT / 'targets.json').read_text())
    output.mkdir(parents=True, exist_ok=True)
    for name in names:
        game, launcher, flags = TARGETS[name]
        src = ROOT / 'src' / game / ('launcher' if launcher else 'main')
        print('Compiling', name, flush=True)
        with TemporaryDirectory(dir=output) as tmp:
            tmp = Path(tmp)
            (tmp / 'meta.json').write_text(json.dumps(dict(game=game, launcher=launcher)))
            aot.compile_guest(src, tmp, jobs, 2, core=ROOT / 'core', **flags)
            wasm = tmp / 'debug.wasm'
            digest = sha256(wasm.read_bytes()).hexdigest()
            if digest != expected[name] and not development:
                raise ValueError(f'{name} differs from release: {digest}, check source and Emscripten version')
            wasm.replace(output / (name + '.wasm'))
            print(name, digest, 'MATCH' if digest == expected[name] else 'DEVELOPMENT', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--target', choices=TARGETS, action='append')
    parser.add_argument('-j', type=int, default=5)
    parser.add_argument('--development', action='store_true',
                        help='allow changed source to produce non-release modules')
    args = parser.parse_args()
    build(args.output.resolve(), args.target or TARGETS, args.j, args.development)
