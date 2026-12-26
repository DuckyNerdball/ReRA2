"""Export trusted local translations for private offline builds."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_site import layout
from aot import CORE, ROOT


def export(out, packages, stage):
    if out.exists():
        raise FileExistsError(out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=out.parent) as tmp:
        kit = Path(tmp) / 'source'
        def copy(src, dest):
            path = kit / dest
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, path)

        for item in ('tools/aot.py', 'tools/source_build.py', 'tools/hot_blocks.py',
                     'web/ddraw.cpp', 'web/expand565.cpp', 'web/battle.h', 'web/startup.cpp.in'):
            copy(ROOT / item, item)
        for item in ('LICENSE', 'runtime/guest_ddraw.hpp', 'runtime/ddraw_blit.hpp',
                     'vendor/recomp-kit/LICENSE', 'vendor/recomp-kit/runtime/x86.h',
                     'vendor/recomp-kit/runtime/intrinsics.h'):
            copy(CORE / item, Path('core') / item)

        for item in ('tools/source_site.py', 'tools/site_index.py', 'tools/serve-stage.py', 'tools/audit-stage.mjs',
                     'web/runtime.mjs', 'web/rgb565.mjs', 'web/campaign.mjs', 'web/skirmish.mjs', 'web/battle-maps.mjs', 'web/random-map.mjs'):
            copy(ROOT / item, item)
        copy(ROOT / 'docs/source-kit.md', 'README.md')
        files, modules = layout(stage)
        hashes = {name: files[path] for name, path in modules.items()}
        for game, package in packages.items():
            for sub in ('main', 'launcher'):
                src = (package if sub == 'main' else package / sub) / 'src'
                dest = Path('src') / game / sub
                parts = json.loads((src / 'manifest.json').read_text())
                for name in parts:
                    if Path(name).name != name or not name.startswith('blocks_') or not name.endswith('.cpp'):
                        raise ValueError(name)
                    copy(src / name, dest / name)
                copy(src / 'manifest.json', dest / 'manifest.json')
                if sub == 'launcher':
                    copy(src / 'main.cpp', dest / 'main.cpp')
        (kit / 'targets.json').write_text(json.dumps(hashes, indent=2))
        kit.rename(out)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--stage', type=Path, default=Path('build/local-standalone'))
    for game in ('ra2', 'yuri'):
        parser.add_argument('--'+game, type=Path, default=Path('build/drag-'+game))
    args = parser.parse_args()
    export(args.output, {'ra2': args.ra2, 'yuri': args.yuri}, args.stage)
