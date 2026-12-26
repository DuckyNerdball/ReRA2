"""Separate the active private release's data, then assemble it with rebuilt modules."""
import argparse
from hashlib import file_digest
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_build import TARGETS


def digest(path):
    with path.open('rb') as f:
        return file_digest(f, 'sha256').hexdigest()


def relative(name):
    path = Path(name)
    if path.is_absolute() or '..' in path.parts or not path.parts or '\\' in name:
        raise ValueError(f'unsafe release path {name}')
    return path


def layout(stage):
    versions = json.loads((stage / 'versions.json').read_text())
    files = {Path('versions.json'): digest(stage / 'versions.json')}
    modules = {}
    for game in ('ra2', 'yuri'):
        version = versions[game]
        index = relative(f"releases/{version['release']}/index.json")
        files[index] = files[Path('versions.json')]
        manifest = Path(f'offline-{game}.json')
        files[manifest] = version['offline']['digest']
        if digest(stage / manifest) != files[manifest]:
            raise ValueError(f'invalid manifest: {game}')
        pack = json.loads((stage / manifest).read_text())
        for name, checksum in pack['files'].items():
            path = relative(name)
            if path.suffix not in ('.json', '.mjs', '.bin', '.png', '.html', '.wasm'):
                raise ValueError(path)
            if files.setdefault(path, checksum) != checksum:
                raise ValueError(f'conflicting digests: {path}')
        config = relative(version['config'])
        if digest(stage / config) != files[config]:
            raise ValueError(config)
        profile = json.loads((stage / config).read_text())
        main = relative(profile['wasm'])
        targets = {game: main, game+'-launcher': main.parent/'launcher/debug.wasm'}
        if 'campaignModules' in profile or 'resumeMissions' in profile:
            raise ValueError('expected one main Wasm per game')
        for key, path in targets.items():
            if TARGETS[key][0] != game or key in modules or path.suffix != '.wasm':
                raise ValueError(key)
            modules[key] = path
        menus = [profile['menu']]
        if profile.get('briefingMedia'):
            menus.append(profile['briefingMedia']['archive'])
        for menu in menus:
            for checksum in menu['objects']:
                if len(checksum) != 64 or any(c not in '0123456789abcdef' for c in checksum):
                    raise ValueError(checksum)
                files[Path('objects/sha256') / checksum[:2] / checksum] = checksum
    if modules.keys() != TARGETS.keys() or set(modules.values()) != {p for p in files if p.suffix == '.wasm'}:
        raise ValueError('unexpected module set')
    return files, modules


def assemble(data, output, wasm=None):
    if output.exists():
        raise FileExistsError(output)
    files, modules = layout(data)
    sources = {path: data / path for path in files if path.suffix != '.wasm'}
    if wasm is not None:
        sources.update({path: wasm / (name+'.wasm') for name, path in modules.items()})
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        site = Path(tmp) / 'site'
        for path, src in sources.items():
            dest = site / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, dest)
            if digest(dest) != files[path]:
                raise ValueError(f'release mismatch: {src}')
        # Offline config embeds the mount table. The standalone audit also
        # consumes a separate copy alongside each versioned config.
        if wasm is not None:
            versions = json.loads((site / 'versions.json').read_text())
            for game in ('ra2', 'yuri'):
                cfg = site / relative(versions[game]['config'])
                menu = json.loads(cfg.read_text())['menu']
                cfg.with_name('mounts.json').write_text(
                    json.dumps(menu, sort_keys=True, ensure_ascii=False, separators=(',', ':')) + '\n',
                    encoding='utf-8')
        site.rename(output)
    print(len(sources), 'verified inputs,', len(modules) if wasm else 0, 'Wasm modules')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path)
    parser.add_argument('output', type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--extract-data', action='store_true')
    mode.add_argument('--wasm', type=Path)
    args = parser.parse_args()
    assemble(args.data, args.output, args.wasm)
