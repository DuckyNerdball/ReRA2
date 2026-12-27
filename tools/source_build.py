"""Compile the private source kit using only Python and Emscripten."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import aot
from aot_audit import require_complete

ROOT = Path(__file__).resolve().parents[1]
TARGETS = {
    'ra2-launcher': ('ra2', True, {}),
    'yuri-launcher': ('yuri', True, {}),
    'ra2': ('ra2', False, {'fast_army': True, 'peer': True}),
    'yuri': ('yuri', False, {'static_arena': True, 'fast_yuri': True, 'peer': True}),
}


def build(output, names, jobs, development=False, path_queries=None, scans=False, render_probe=False, audio=None, profile_names=False, limit_inlining=False, pixels=False, bulk=None, lookahead=False):
    if lookahead and (not development or 'ra2' not in names or path_queries is False):
        raise ValueError('movement lookahead requires RA2 development with path queries')
    if bulk is not None and (not development or not set(names).intersection({'ra2','yuri','omega'})):
        raise ValueError('bulk strings require a development build with a main module')
    if pixels and (not development or 'yuri' not in names):
        raise ValueError('pixel loops require a development build of yuri')
    if profile_names and not development:
        raise ValueError('Wasm function names require a development build')
    if render_probe and (not development or not set(names).intersection({"ra2","yuri"})):
        raise ValueError("display experiments require a development build with a main module")
    if (path_queries is not None or scans or audio is not None or limit_inlining) and (not development or 'ra2' not in names):
        raise ValueError('experimental optimizations require a development build of ra2')
    if jobs < 1:
        raise ValueError('jobs must be positive')
    expected = json.loads((ROOT / 'targets.json').read_text())
    output.mkdir(parents=True, exist_ok=True)
    for name in names:
        omega = name == 'omega'
        if omega and name not in expected:
            raise ValueError('kit does not include the local MO profile')
        game, launcher, flags = ('yuri', False, {'static_arena': True, 'fast_yuri': True}) if omega else TARGETS[name]
        src = ROOT / 'src' / ('omega' if omega else game) / ('launcher' if launcher else 'main')
        bulk_enabled = not launcher and bulk is not False
        report = require_complete(src)
        print('Compiling', name, report['blocks'], 'audited blocks', flush=True)
        with TemporaryDirectory(dir=output) as tmp:
            tmp = Path(tmp)
            (tmp / 'meta.json').write_text(json.dumps(dict(game=game, launcher=launcher)))
            aot.compile_guest(src, tmp, jobs, 2, core=ROOT / 'core',
                              render_probe=render_probe and not launcher, simd_display=not launcher,
                              path_queries=path_queries is not False and name=='ra2', scans=scans and name=='ra2',
                              audio=audio is not False and name=='ra2', profile_names=profile_names,
                              limit_inlining=limit_inlining and name=='ra2', pixels=omega or (pixels and name=='yuri'),
                              bulk=bulk_enabled, lookahead=lookahead and name=='ra2', **flags)
            wasm = tmp / 'debug.wasm'
            digest = sha256(wasm.read_bytes()).hexdigest()
            if digest != expected[name] and not development:
                raise ValueError(f'{name} differs from release: {digest}, check source and Emscripten version')
            wasm.replace(output / (name + '.wasm'))
            print(name, digest, 'MATCH' if digest == expected[name] else 'DEVELOPMENT', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--target', choices=[*TARGETS, "omega"], action='append')
    parser.add_argument('-j', type=int, default=5)
    parser.add_argument('--development', action='store_true',
                        help='allow changed source to produce non-release modules')
    parser.add_argument('--path-queries', action=argparse.BooleanOptionalAction, default=None,
                        help='toggle guarded infantry getters and neighbor lookups in a development build')
    parser.add_argument('--path-lookahead', action='store_true',
                        help='experiment with chained movement cost queries in RA2 development builds')
    parser.add_argument('--limit-inlining', action='store_true',
                        help='limit Binaryen single-caller inlining in RA2 development builds')
    parser.add_argument('--profile-names', action='store_true',
                        help='retain Wasm function names for CPU sampling in a private development build')
    strings = parser.add_mutually_exclusive_group()
    strings.add_argument('--bulk-strings', action='store_true', default=None,
                         help='enable bulk memory in a development build (default for main modules)')
    strings.add_argument('--scalar-strings', action='store_false', dest='bulk_strings',
                         help='use scalar guest string operations for development comparisons')
    parser.add_argument('--pixel-loops', action='store_true',
                        help='keep Yuri pixel-loop registers local in a development build')
    parser.add_argument('--audio-loops', action=argparse.BooleanOptionalAction, default=None,
                        help='toggle fused RA2 sample decoding loops in a development build')
    parser.add_argument('--reference-scans', action='store_true',
                        help='batch RA2 reference scans in a development build')
    parser.add_argument('--render-probe', action='store_true',
                        help='export native redraw for isolated main-module diagnostics')
    args = parser.parse_args()
    build(args.output.resolve(), args.target or TARGETS, args.j, args.development, args.path_queries, args.reference_scans, args.render_probe,
          args.audio_loops, args.profile_names, args.limit_inlining, args.pixel_loops, args.bulk_strings, args.path_lookahead)
