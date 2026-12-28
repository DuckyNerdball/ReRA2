"""Create a deterministic browser player ZIP from compiled engines and the checked-in UI."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
PROFILE = ROOT/'profiles/desktop'
TOOLS = ROOT/'tools'
GAMES = ('ra2', 'yuri')
MODULES = {*GAMES, 'ra2-launcher', 'yuri-launcher', 'omega'}


def encode(data):
    return (json.dumps(data, sort_keys=True, separators=(',', ':'), ensure_ascii=False)+'\n').encode()


def package(engines, output):
    checks = json.loads((engines/'checksums.json').read_bytes())
    manifest = json.loads((engines/'manifest.json').read_bytes())
    if (manifest['version'] != 1 or set(manifest['modules']) != MODULES or
            set(checks) != {name+'.wasm' for name in MODULES} | {'manifest.json'}):
        raise ValueError('Expected the five ReRA2 modules')
    files = {}
    for name, checksum in checks.items():
        source = engines/name
        if sha256(source.read_bytes()).hexdigest() != checksum:
            raise ValueError(f'Invalid checksum for {name}')
        files['engines/'+name] = source
    files['engines/checksums.json'] = engines/'checksums.json'
    for name in ('start.bat','start.sh','start.py','discovery.py','README.txt'):
        files[name] = TOOLS/'download'/name
    files['requirements.txt'] = b'zeroconf==0.148.0\nifaddr==0.2.0\n'
    files['lan.py'] = TOOLS/'lan.py'
    files['serve.py'] = TOOLS/'serve-stage.py'
    files['LICENSE'] = ROOT/'LICENSE'
    files['licenses/RecompCore.txt'] = ROOT/'core/LICENSE'
    files['licenses/recomp-kit.txt'] = ROOT/'core/vendor/recomp-kit/LICENSE'
    files['licenses/license_ares.txt'] = ROOT/'generated/src/omega/main/license_ares.txt'
    for pattern in ('*.mjs','*.png'):
        for path in (ROOT/'web').glob(pattern):
            files['web/'+path.name] = path
    for path in (PROFILE/'map-previews').glob('*/*.png'):
        files['web/'+path.relative_to(PROFILE).as_posix()] = path
    start, tag, tail = (ROOT/'web/index.html').read_text().partition('<script type="module">')
    if not tag or tail.count('</script>') != 1 or 'await home(' not in tail:
        raise ValueError('Unexpected web bootstrap')
    files['web/index.html'] = (start+'<script type="module" src="./host.mjs"></script>'+tail.split('</script>')[1]).encode()
    files['web/host.mjs'] = TOOLS/'download/host.mjs'
    files['web/omega/files.json'] = PROFILE/'omega-files.json'
    files['web/omega/meta.json'] = encode(manifest['modules']['omega']['meta'])
    routes = {'omega/debug.wasm':'omega.wasm'}
    versions = json.loads((PROFILE/'versions.json').read_bytes())
    for game in GAMES:
        profile = versions[game]
        base = 'builds/'+game+'/'
        for prefix, name in [('', game), ('launcher/', game+'-launcher')]:
            entry = manifest['modules'][name]
            if entry['file'] != name+'.wasm' or entry['meta']['game'] != game or bool(entry['meta']['launcher']) != bool(prefix):
                raise ValueError('Wrong module for '+name)
            routes[base+prefix+('debug.wasm' if prefix else entry['file'])] = entry['file']
            files['web/'+base+prefix+'meta.json'] = encode(entry['meta'])
        profile['config'] = './'+base+'config.json'
        clip = 'menu-'+game
        files['web/'+clip+'.bin'] = PROFILE/(clip+'.webm')
        files['web/'+base+'config.json'] = encode(dict(
            profile=game, release=profile['release'], saves=profile['saves'], volume=profile.pop('volume'),
            wasm='./'+base+game+'.wasm', menuClip='./'+clip+'.bin'))
    # MO multiplayer peers compare the same engine and content identities
    # in both the standalone ZIP and the Pages build derived from it.
    files['web/omega/checksums.json'] = encode({
        'debug.wasm': checks['omega.wasm'],
        'files.json': sha256((PROFILE/'omega-files.json').read_bytes()).hexdigest(),
        'required': sha256(encode(versions['mental-omega']['required'])).hexdigest(),
    })
    files['web/versions.json'] = encode(versions)
    files['web/engine-routes.json'] = encode(routes)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        archive = Path(tmp)/output.name
        with ZipFile(archive,'w') as z:
            for name, src in sorted(files.items()):
                if isinstance(src, Path) and (src.is_symlink() or not src.is_file()):
                    raise ValueError(src)
                data = src.read_bytes() if isinstance(src, Path) else src
                if name == 'start.bat':
                    data = data.replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')
                item = ZipInfo(name)
                item.create_system = 3
                item.external_attr = (0o100755 if name == 'start.sh' else 0o100644) << 16
                z.writestr(item, data, compress_type=ZIP_DEFLATED)
        archive.replace(output)
    print(output.name, output.stat().st_size, sha256(output.read_bytes()).hexdigest())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--engines', type=Path, default=ROOT/'build/engines')
    parser.add_argument('--output', type=Path, default=ROOT/'build/ReRA2-wasm.zip')
    args = parser.parse_args()
    package(args.engines, args.output)
