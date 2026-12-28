"""Assemble a static Pages tree with no Python routes or installation picker."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from hashlib import sha256
import json
import lzma
from pathlib import Path
import shutil
import tarfile
from tempfile import TemporaryDirectory
from zipfile import ZipFile

from package_zip import ROOT, MODULES, encode
from pages_assets import CHUNK, MIB

DECODER = 'b590b7ea774bd82e812d74c572d6c9fcd4abef4da752c974e8d335439f63e69c'


def publish_content(folder, target, versions):
    index = json.loads((folder/'index.json').read_bytes())
    files = index['files']
    required = {entry['digest'] for p in versions.values() for entry in p['required']}
    if index['chunkSize'] != CHUNK or set(files) != required:
        raise ValueError('Unexpected or missing game files')
    blocks = index['blocks'] = {}
    target.mkdir()

    @lru_cache(maxsize=8)
    def unpack(key):
        if len(key) != 64 or any(c not in '0123456789abcdef' for c in key):
            raise ValueError('Invalid chunk name')
        name = key+'.bin'
        data = (folder/name).read_bytes()
        if sha256(data).hexdigest() != key:
            raise ValueError('Compressed content digest mismatch')
        raw = lzma.decompress(data)
        if len(raw) > CHUNK:
            raise ValueError('Oversize resource')
        blocks[key] = dict(size=len(raw), digest=sha256(raw).hexdigest())
        (target/name).write_bytes(data)
        return raw

    for digest, entry in files.items():
        check = sha256()
        remaining, first = entry['size'], entry['offset']
        for key in entry['parts']:
            block = unpack(key)
            data = memoryview(block)[first:first+remaining]
            check.update(data)
            remaining -= len(data)
            first = 0
        if remaining or check.hexdigest() != digest:
            raise ValueError('Game file digest mismatch: '+digest)
    # Recorded intersection of first-mission and skirmish startup reads.
    hints = json.loads((ROOT/'tools/pages/warm.json').read_bytes())
    index['warm'] = {}
    for game, rows in hints.items():
        by_name = {f['path']: files[f['digest']]['parts'] for f in versions[game]['required']}
        index['warm'][game] = [by_name[name][part] for name, part in rows]
    return index


def package(desktop, content, decoder, output, jobs):
    if output.exists():
        raise ValueError('Output must not exist')
    output.parent.mkdir(exist_ok=True, parents=True)
    with TemporaryDirectory(dir=output.parent) as tmp, ZipFile(desktop) as zipfile:
        site = Path(tmp)/'site'
        site.mkdir()
        for name in zipfile.namelist():
            if name.startswith(('web/', 'licenses/')) or name == 'LICENSE':
                path = site/name.removeprefix('web/')
                if not path.resolve().is_relative_to(site):
                    raise ValueError('Invalid ZIP path')
                path.parent.mkdir(exist_ok=True, parents=True)
                path.write_bytes(zipfile.read(name))
        routes = json.loads((site/'engine-routes.json').read_bytes())
        (site/'engine-routes.json').unlink()
        if len(routes) != 5 or set(routes.values()) != {m+'.wasm' for m in MODULES}:
            raise ValueError('Unexpected engine set')
        checks = json.loads(zipfile.read('engines/checksums.json'))
        (site/'engines').mkdir()

        def engine(item):
            route, name = item
            data = zipfile.read('engines/'+name)
            if sha256(data).hexdigest() != checks[name]:
                raise ValueError('Unexpected engine: '+name)
            packed = lzma.compress(data, preset=6, check=lzma.CHECK_CRC32)
            if lzma.decompress(packed) != data:
                raise ValueError('Invalid XZ engine')
            (site/'engines'/(name+'.bin')).write_bytes(packed)
            return route, dict(name=name, size=len(data), key=sha256(packed).hexdigest(), digest=checks[name])

        with ThreadPoolExecutor(jobs) as pool:
            engines = [pool.submit(engine, item) for item in routes.items()]
            versions = json.loads((site/'versions.json').read_bytes())
            manifest = publish_content(content, site/'content', versions)
            manifest['engines'] = dict(job.result() for job in engines)
        (site/'packed.json').write_bytes(encode(manifest))
        if sha256(decoder.read_bytes()).hexdigest() != DECODER:
            raise ValueError('Expected xz-decompress 0.2.3 from npm')
        with tarfile.open(decoder) as tar:
            src = tar.extractfile('package/dist/package/xz-decompress.js')
            (site/'xz-decompress.js').write_bytes(src.read())
        for file in (ROOT/'tools/pages').iterdir():
            if file.is_file() and file.suffix in {'.mjs', '.js', '.txt'}:
                shutil.copyfile(file, site/file.name)
        (site/'.nojekyll').touch()
        files = [f for f in site.rglob('*') if f.is_file()]
        size = sum(f.stat().st_size for f in files)
        # Include tar headers, end markers and block padding in a conservative budget.
        if size > 850*MIB or size + (len(files)+100)*2048 > 1_000_000_000:
            raise ValueError(f'Pages site too large: {size} bytes')
        print(f'{len(files)} files, {size} bytes ({size/MIB:.2f} MiB)')
        site.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ('desktop','content','decoder','output'):
        parser.add_argument('--'+option, required=True, type=Path)
    parser.add_argument('-j', dest='jobs', type=int, default=2)
    package(**vars(parser.parse_args()))
