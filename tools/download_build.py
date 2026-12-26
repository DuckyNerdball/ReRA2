"""Build a private local host from a verified four-module site, without MIX objects."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_site import digest, layout, relative

TOOLS = Path(__file__).resolve().parent


def build(source, output):
    if output.exists():
        raise FileExistsError(output)
    files, modules = layout(source)
    versions = json.loads((source / 'versions.json').read_bytes())
    versions.get('mental-omega', {}).pop('omega', None)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as temp:
        root = Path(temp) / 'ReRA2'
        site = root / 'site'
        for path, checksum in files.items():
            if path.parts[0] in ('objects', 'releases') or path.name.startswith('offline-'):
                continue
            dest = site / path
            dest.parent.mkdir(exist_ok=True, parents=True)
            shutil.copyfile(source / path, dest)
            if digest(dest) != checksum:
                raise ValueError(f'changed build input: {path}')
        for game in ('ra2', 'yuri'):
            version = versions[game]
            config = json.loads((site / relative(version['config'])).read_bytes())
            mounts = config['menu']['mounts']
            if not mounts or len({f['path'] for f in mounts}) != len(mounts):
                raise ValueError('invalid installation list')
            version['required'] = mounts
            version['optional'] = config.get('briefingMedia', {}).get('archive', {}).get('mounts', [])
            for key in ('offline', 'workingSet'):
                version.pop(key, None)
        (site / 'versions.json').write_text(json.dumps(versions, separators=(',', ':')))
        html = site / 'index.html'
        start, tag, tail = html.read_text().partition('<script type="module">')
        if not tag or tail.count('</script>') != 1 or 'await home(' not in tail:
            raise ValueError('unknown web bootstrap')
        html.write_text(start + '<script type="module" src="./host.mjs"></script>' + tail.split('</script>')[1])
        shutil.copyfile(TOOLS / 'download/host.mjs', site / 'host.mjs')
        shutil.copyfile(TOOLS / 'download/start.py', root / 'start.py')
        shutil.copyfile(TOOLS / 'serve-stage.py', root / 'serve.py')
        shutil.copyfile(TOOLS / 'lan.py', root / 'lan.py')
        if set(site.rglob('*.wasm')) != {site / path for path in modules.values()}:
            raise ValueError('download must contain exactly the four shared modules')
        root.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    build(args.source, args.output)
