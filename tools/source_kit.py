"""One-time export from a legacy translation and its matching data files."""
import argparse
import json
import re
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_site import digest, layout
from guest_compiler import CORE, ROOT
from static_data import migrate


def export(out, packages, stage, omega=None):
    if out.exists():
        raise FileExistsError(out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=out.parent) as tmp:
        kit = Path(tmp) / 'source'
        def copy(src, dest):
            path = kit / dest
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, path)

        for item in ('tools/guest_compiler.py', 'tools/verify_static.mjs', 'tools/aot_audit.py', 'tools/source_build.py', 'tools/hot_blocks.py',
                     'web/ddraw.cpp', 'web/expand565.cpp', 'web/battle.h', 'web/startup.cpp.in'):
            copy(ROOT / item, item)
        for item in ('LICENSE', 'runtime/guest_ddraw.hpp', 'runtime/ddraw_blit.hpp',
                     'vendor/recomp-kit/LICENSE', 'vendor/recomp-kit/runtime/x86.h',
                     'vendor/recomp-kit/runtime/intrinsics.h'):
            copy(CORE / item, Path('core') / item)

        for item in ('tools/source_site.py', 'tools/site_index.py', 'tools/serve-stage.py', 'tools/audit-stage.mjs',
                     'web/runtime.mjs', 'web/threads.mjs', 'web/rgb565.mjs', 'web/campaign.mjs', 'web/skirmish.mjs',
                     'web/maps.mjs', 'web/map-pack.mjs', 'web/battle-maps.mjs', 'web/random-map.mjs'):
            copy(ROOT / item, item)
        copy(ROOT / 'docs/source-kit.md', 'README.md')
        files, modules = layout(stage)
        hashes = {name: files[path] for name, path in modules.items()}
        for game, package in packages.items():
            for sub in ('main', 'launcher'):
                src = (package if sub == 'main' else package / sub) / 'src'
                if (package/sub/'manifest.json').is_file():
                    src = package/sub
                dest = Path('src') / game / sub
                parts = json.loads((src / 'manifest.json').read_text())
                for name in parts:
                    if Path(name).name != name or not name.startswith('blocks_') or not name.endswith('.cpp'):
                        raise ValueError(name)
                    copy(src / name, dest / name)
                copy(src / 'manifest.json', dest / 'manifest.json')
                if (src/'coverage.json').exists():
                    copy(src/'coverage.json', dest/'coverage.json')
                if sub == 'launcher':
                    copy(src / 'main.cpp', dest / 'main.cpp')
        if omega is not None:
            if not json.loads((stage/'versions.json').read_bytes()).get('mental-omega', {}).get('omega'):
                raise ValueError('expected an active local MO profile')
            for name in ('meta.json','license_ares.txt'):
                if digest(stage/'omega'/name) != digest(omega/name):
                    raise ValueError(f'MO profile mismatch: {name}')
            src = omega/'src'
            dest = Path('src/omega/main')
            manifest = json.loads((src/'manifest.json').read_bytes())
            for name in manifest:
                if not re.fullmatch(r'(blocks_[0-9a-f]{8}(_callback)?|extension|extra)\.cpp', name):
                    raise ValueError(name)
                copy(src/name, dest/name)
            copy(src/'manifest.json', dest/'manifest.json')
            if (src/'coverage.json').exists():
                copy(src/'coverage.json', dest/'coverage.json')
            copy(omega/'license_ares.txt', dest/'license_ares.txt')
            checks = json.loads((stage/'omega/checksums.json').read_bytes())
            hashes['omega'] = checks['debug.wasm']
            binary = stage/'omega/debug.wasm'
            if binary.exists() and digest(binary) != hashes['omega']:
                raise ValueError('MO profile mismatch: debug.wasm')
        (kit / 'targets.json').write_text(json.dumps(hashes, indent=2))
        migrate(kit, stage)
        kit.rename(out)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--omega', type=Path, help='translated local MO source directory')
    parser.add_argument('--stage', type=Path, default=Path('build/local-standalone'))
    for game in ('ra2', 'yuri'):
        parser.add_argument('--'+game, type=Path, default=Path('build/drag-'+game))
    args = parser.parse_args()
    export(args.output, {'ra2': args.ra2, 'yuri': args.yuri}, args.stage, args.omega)
