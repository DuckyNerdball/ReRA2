"""Bind a private resource set to the first source-built engines, without program images."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_site import digest, layout, relative, reindex
from site_index import refresh_offline, write

ROOT = Path(__file__).resolve().parents[1]


def convert(data, engines, output):
    if output.exists():
        raise FileExistsError(output)
    files, paths = layout(data)
    versions = json.loads((data/'versions.json').read_bytes())
    if versions.get('mental-omega', {}).get('omega'):
        paths['omega'] = Path('omega/debug.wasm')
        for name, checksum in json.loads((data/'omega/checksums.json').read_bytes()).items():
            if name in ('files.json', 'license_ares.txt') or name.startswith('files/'):
                files[Path('omega')/relative(name)] = checksum
    checks = json.loads((engines/'checksums.json').read_bytes())
    if checks['manifest.json'] != digest(engines/'manifest.json'):
        raise ValueError('invalid engine manifest')
    manifest = json.loads((engines/'manifest.json').read_bytes())
    if manifest['version'] != 1 or manifest['modules'].keys() != paths.keys():
        raise ValueError('engine set mismatch')
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        site = Path(tmp)/'site'
        for path, expected in files.items():
            if path.parts[0] == 'builds' or path.suffix == '.wasm':
                continue
            dest = site/path
            dest.parent.mkdir(exist_ok=True, parents=True)
            shutil.copyfile(data/path, dest)
            if digest(dest) != expected:
                raise ValueError(f'changed resource: {path}')
        for name in ('runtime.mjs', 'startup.mjs', 'omega-runtime.mjs'):
            shutil.copyfile(ROOT/'web'/name, site/name)
        for name, path in paths.items():
            dest = site/path
            dest.parent.mkdir(exist_ok=True, parents=True)
            shutil.copyfile(engines/(name+'.wasm'), dest)
            if digest(dest) != checks[name+'.wasm']:
                raise ValueError(f'changed module: {name}')
            write(dest.with_name('meta.json'), manifest['modules'][name]['meta'])
        for game in ('ra2', 'yuri'):
            code = paths[game].parent
            main = paths[game].name
            # reindex checks both Wasm headers and replaces the previous hash.
            write(site/code/'checksums.json', {
                main: files[paths[game]],
                'meta.json': digest(site/code/'meta.json'),
                'launcher/meta.json': digest(site/code/'launcher/meta.json'),
            })
            config = site/relative(versions[game]['config'])
            write(config.with_name('mounts.json'), json.loads(config.read_bytes())['menu'])
            reindex(site, versions, game)
        if 'omega' in paths:
            base = site/'omega'
            write(base/'checksums.json', {p.relative_to(base).as_posix(): digest(p)
                                           for p in base.rglob('*') if p.is_file()})
        write(site/'versions.json', versions)
        refresh_offline(site)
        site.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('data', 'engines', 'output'):
        parser.add_argument(arg, type=Path)
    args = parser.parse_args()
    convert(args.data, args.engines, args.output)
