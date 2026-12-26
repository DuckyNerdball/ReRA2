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
    'ra2': ('ra2', False, {'fast_army': True, 'peer': True}),
    'yuri': ('yuri', False, {'static_arena': True, 'fast_yuri': True, 'peer': True}),
}


def build(output, names, jobs, development=False, path_queries=False, scans=False, render_probe=False, simd_display=False):
    if (render_probe or simd_display) and (not development or not set(names).intersection({"ra2","yuri"})):
        raise ValueError("display experiments require a development build with a main module")
    if (path_queries or scans) and (not development or 'ra2' not in names):
        raise ValueError('experimental optimizations require a development build of ra2')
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
            aot.compile_guest(src, tmp, jobs, 2, core=ROOT / 'core',
                              render_probe=render_probe and not launcher, simd_display=simd_display and not launcher,
                              path_queries=path_queries and name=='ra2', scans=scans and name=='ra2', **flags)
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
    parser.add_argument('--path-queries', action='store_true',
                        help='try the guarded infantry getter and neighbor lookup optimizations in a development build')
    parser.add_argument('--reference-scans', action='store_true',
                        help='batch RA2 reference scans in a development build')
    parser.add_argument('--render-probe', action='store_true',
                        help='export native redraw for isolated main-module diagnostics')
    parser.add_argument('--simd-display', action='store_true',
                        help='use in-module SIMD pixel comparisons in development builds')
    args = parser.parse_args()
    build(args.output.resolve(), args.target or TARGETS, args.j, args.development, args.path_queries, args.reference_scans, args.render_probe, args.simd_display)
