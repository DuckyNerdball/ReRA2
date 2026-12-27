"""Build a private local host from a verified four-module site, without MIX objects."""
import argparse
import json
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory
from urllib.parse import urlsplit

from source_site import digest, layout, relative

TOOLS = Path(__file__).resolve().parent
PREVIEW = 'http://127.0.0.1:8943'


def lobby_origin(value):
    url = urlsplit(value)
    if (not re.fullmatch(r'(?:https://[a-zA-Z0-9.-]+|http://127[.]0[.]0[.]1)(?::[0-9]+)?/?', value)
            or not url.hostname or url.port == 0):
        raise ValueError('Expected an HTTPS lobby origin or HTTP on 127.0.0.1')
    default = 443 if url.scheme == 'https' else 80
    return f'{url.scheme}://{url.hostname}' + (f':{url.port}' if url.port and url.port != default else '')


def build(source, output, online_origin=PREVIEW, *, local_omega=False, campaign_media=True):
    online_origin = lobby_origin(online_origin)
    if output.exists():
        raise FileExistsError(output)
    files, modules = layout(source)
    versions = json.loads((source / 'versions.json').read_bytes())
    if not local_omega:
        versions.get('mental-omega', {}).pop('omega', None)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as temp:
        root = Path(temp) / 'ReRA2'
        site = root / 'site'
        for path, checksum in files.items():
            if path.parts[0] in ('objects', 'releases') or path.name.startswith('offline-'):
                continue
            if not campaign_media and path.parts[0] == 'campaign-media':
                continue
            dest = site / path
            dest.parent.mkdir(exist_ok=True, parents=True)
            shutil.copyfile(source / path, dest)
            if digest(dest) != checksum:
                raise ValueError(f'changed build input: {path}')
        for game in ('ra2', 'yuri'):
            version = versions[game]
            config = json.loads((site / relative(version['config'])).read_bytes())
            if not campaign_media:
                config.pop('briefingMedia', None)
                (site / relative(version['config'])).write_text(json.dumps(config, separators=(',', ':')))
            mounts = config['menu']['mounts']
            if not mounts or len({f['path'] for f in mounts}) != len(mounts):
                raise ValueError('invalid installation list')
            version['onlineOrigin'] = online_origin
            version['required'] = mounts
            version['optional'] = config.get('briefingMedia', {}).get('archive', {}).get('mounts', [])
            for key in ('offline', 'workingSet'):
                version.pop(key, None)
        expected = {site / path for path in modules.values()}
        if local_omega:
            profile = versions['mental-omega']
            if not profile.get('omega'):
                raise ValueError('Missing local Ares build')
            base = source / 'omega'
            manifest = json.loads((base / 'checksums.json').read_bytes())
            target = site / 'omega'
            target.mkdir()
            for name in ('debug.wasm', 'meta.json', 'license_ares.txt', 'files.json', 'checksums.json'):
                if name != 'checksums.json' and digest(base / name) != manifest[name]:
                    raise ValueError('Modified MO module or index')
                shutil.copyfile(base / name, target / name)
            expected.add(target / 'debug.wasm')
            catalog = json.loads((base / 'files.json').read_bytes())
            merged = dict(catalog['base'] + catalog['patch'])
            profile['required'] = [dict(item, base=True) for item in versions['yuri']['required']]
            profile['required'].extend(dict(path=name, digest=manifest[f'files/{i}.bin'])
                                       for name, i in merged.items())
        (site / 'versions.json').write_text(json.dumps(versions, separators=(',', ':')))
        html = site / 'index.html'
        start, tag, tail = html.read_text().partition('<script type="module">')
        if not tag or tail.count('</script>') != 1 or 'await home(' not in tail:
            raise ValueError('unknown web bootstrap')
        html.write_text(start + '<script type="module" src="./host.mjs"></script>' + tail.split('</script>')[1])
        shutil.copyfile(TOOLS / 'download/host.mjs', site / 'host.mjs')
        for name in ('start.py', 'discovery.py', 'requirements.txt'):
            shutil.copyfile(TOOLS / 'download' / name, root / name)
        shutil.copyfile(TOOLS / 'serve-stage.py', root / 'serve.py')
        shutil.copyfile(TOOLS / 'lan.py', root / 'lan.py')
        if set(site.rglob('*.wasm')) != expected:
            raise ValueError('unexpected download module set')
        root.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--online-origin', default=PREVIEW, type=lobby_origin,
                        help='Internet lobby origin (default: local preview on port 8943)')
    parser.add_argument('--local-omega', action='store_true', help='Include private Ares runtime, require local 3.3.6 files')
    args = parser.parse_args()
    build(args.source, args.output, args.online_origin, local_omega=args.local_omega)
