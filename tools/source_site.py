"""Separate the active private release's data, then assemble it with rebuilt modules."""
import argparse
from hashlib import file_digest, sha256
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_build import TARGETS
from site_index import refresh_offline, write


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


def reindex(site, versions, game):
    """Bind a developer's changed modules to a fresh profile and save namespace."""
    entry = versions[game]
    cfg = site / relative(entry['config'])
    config = json.loads(cfg.read_bytes())
    main = site / relative(config['wasm'])
    code = main.parent
    if code.parent != site/'builds' or cfg.parent != site/'profiles'/game/code.name:
        raise ValueError('unexpected build layout')
    checks = json.loads((code/'checksums.json').read_bytes())
    original = checks[main.name]
    for path in (main, code/'launcher/debug.wasm'):
        with path.open('rb') as f:
            if f.read(8) != b'\0asm\1\0\0\0':
                raise ValueError(f'invalid Wasm header: {path}')
        checks[path.relative_to(code).as_posix()] = digest(path)
    # Match stage.build_profile, which names the main module debug.wasm
    # before publishing it under the game-specific filename.
    inputs = checks.copy()
    inputs['debug.wasm'] = inputs.pop(main.name)
    build = sha256(json.dumps(inputs, sort_keys=True).encode()).hexdigest()
    if build == code.name:
        raise ValueError('changed module retained its old identity')
    saves = config['saves']
    signature = '/'.join([game, entry['release'], build, saves['content']])
    saves['build'] = sha256(signature.encode()).hexdigest()
    entry.update(config=f'./profiles/{game}/{build}/config.json', saves=saves,
                 development=dict(baseBuild=code.name, baseMain=original))
    config['wasm'] = f'./builds/{build}/{game}.wasm'
    # Preserve selectable missions, without stale prefetch hints or a claim
    # that these campaigns have been verified on the developer's module.
    entry.pop('workingSet', None)
    (cfg.parent/'common.json').unlink(missing_ok=True)
    hints = cfg.parent/'campaign'
    if hints.is_dir():
        shutil.rmtree(hints)
    write(code/'checksums.json', checks)
    write(cfg, config)
    code.rename(code.with_name(build))
    cfg.parent.rename(cfg.parent.with_name(build))


def omega_inputs(root, extracting):
    """Keep local-only MO inputs outside the web and download inventories."""
    index = json.loads((root/'versions.json').read_bytes())
    if not index.get('mental-omega', {}).get('omega'):
        return {}
    base = root/'omega'
    resources = json.loads((base/'files.json').read_bytes())
    ids = [n for group in ('base', 'patch') for _, n in resources[group]]
    if not ids or any(type(i) is not int for i in ids) or sorted(ids) != list(range(len(ids))):
        raise ValueError('invalid local MO resource ids')
    names = ['files.json', 'meta.json', 'license_ares.txt', 'debug.wasm']
    names.extend(f'files/{i}.bin' for i in ids)
    if extracting:
        return {name: digest(base/name) for name in names}
    checks = json.loads((base/'checksums.json').read_bytes())
    if set(checks) != set(names):
        raise ValueError('incomplete MO manifest')
    return checks


def assemble(data, output, wasm=None, development=False, simd_display=False):
    if simd_display and not development:
        raise ValueError('SIMD display requires development assembly')
    if development and wasm is None:
        raise ValueError('development assembly requires --wasm')
    if output.exists():
        raise FileExistsError(output)
    files, modules = layout(data)
    omega = omega_inputs(data, wasm is None)
    if omega:
        files.update({Path('omega')/name: checksum for name, checksum in omega.items()})
    sources = {path: data / path for path in files if path.suffix != '.wasm'}
    if wasm is not None:
        if omega:
            sources[Path('omega/debug.wasm')] = wasm/'omega.wasm'
        sources.update({path: wasm / (name+'.wasm') for name, path in modules.items()})
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        site = Path(tmp) / 'site'
        changed = set()
        owners = {path: TARGETS[key][0] for key, path in modules.items()}
        for path, src in sources.items():
            dest = site / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, dest)
            if digest(dest) != files[path]:
                if development and path == Path('omega/debug.wasm') and omega:
                    with dest.open('rb') as f:
                        if f.read(8) != b'\0asm\1\0\0\0':
                            raise ValueError('invalid MO Wasm header')
                    omega['debug.wasm'] = digest(dest)
                    continue
                if not development or path not in owners:
                    raise ValueError(f'release mismatch: {src}')
                changed.add(owners[path])
        if omega:
            write(site/'omega/checksums.json', omega)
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
            if simd_display:
                # Verify all original inputs first. These host files
                # must use matching scheduler and display interfaces.
                for name in ('runtime.mjs', 'threads.mjs', 'rgb565.mjs'):
                    shutil.copyfile(Path(__file__).resolve().parents[1]/'web'/name, site/name)
            if changed or simd_display:
                for game in sorted(changed):
                    reindex(site, versions, game)
                write(site/'versions.json', versions)
                refresh_offline(site)
                print('Development profiles:', ', '.join(sorted(changed)))
        site.rename(output)
    print(len(sources), 'verified inputs,', len(modules) + bool(omega) if wasm else 0, 'Wasm modules')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path)
    parser.add_argument('output', type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--extract-data', action='store_true')
    mode.add_argument('--wasm', type=Path)
    parser.add_argument('--development', action='store_true',
                        help='reindex changed Wasm modules in a separate development site')
    parser.add_argument('--simd-display', action='store_true',
                        help='install the matching SIMD display host from this kit')
    args = parser.parse_args()
    assemble(args.data, args.output, args.wasm, args.development, args.simd_display)
