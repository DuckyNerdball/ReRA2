"""Pack only the approved, non-cinematic game files from a local stage."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
import lzma
from pathlib import Path
from tempfile import TemporaryDirectory

from package_zip import PROFILE, encode

MIB = 1 << 20
CHUNK = 8 * MIB


def inputs(stage):
    versions = json.loads((PROFILE/'versions.json').read_bytes())
    files = json.loads((stage/'omega/files.json').read_bytes())
    omega = dict(files['base'] + files['patch'])
    seen = {}
    for game, profile in versions.items():
        for item in profile['required']:
            digest = item['digest']
            if digest in seen:
                continue
            name = item['path']
            if game == 'mental-omega' and not item.get('base'):
                path = stage/'omega/files'/f'{omega[name]}.bin'
            else:
                path = stage/'objects/sha256'/digest[:2]/digest
            if sha256(path.read_bytes()).hexdigest() != digest:
                raise ValueError(f'Unexpected content for {game}/{name}')
            seen[digest] = path
            yield game, name, digest, path


def pack(stage, output, jobs):
    if output.exists():
        raise ValueError('Choose a new output directory')
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        root = Path(tmp)/'content'
        root.mkdir()
        index = {}
        # Group small files by game and directory type. Maps need not be
        # downloaded when opening a campaign. Big archives remain seekable.
        groups = {}
        chunks = []
        for game, name, digest, path in inputs(stage):
            size = path.stat().st_size
            entry = index[digest] = dict(size=size, offset=0, parts=[])
            if size >= MIB:
                for offset in range(0, size, CHUNK):
                    chunks.append([(path, offset, entry)])
            else:
                groups.setdefault((game, name.startswith('mapsmo/')), []).append((path, 0, entry))
        for group in groups.values():
            batch, used = [], 0
            for item in group:
                entry = item[2]
                if used + entry['size'] > 2*MIB:
                    chunks.append(batch)
                    batch, used = [], 0
                entry['offset'] = used
                used += entry['size']
                batch.append(item)
            if batch:
                chunks.append(batch)

        def compress(batch):
            data = bytearray()
            for path, offset, _ in batch:
                with path.open('rb') as f:
                    f.seek(offset)
                    data.extend(f.read(CHUNK))
            payload = lzma.compress(data, check=lzma.CHECK_CRC32, preset=6)
            if lzma.decompress(payload) != data:
                raise ValueError('XZ round trip failed')
            key = sha256(payload).hexdigest()
            (root/(key+'.bin')).write_bytes(payload)
            return key

        with ThreadPoolExecutor(jobs) as pool:
            for batch, key in zip(chunks, pool.map(compress, chunks)):
                for _, _, entry in batch:
                    entry['parts'].append(key)
        (root/'index.json').write_bytes(encode(dict(chunkSize=CHUNK, files=index)))
        print(len(index), 'files,', len(chunks), 'chunks,',
              sum(p.stat().st_size for p in root.iterdir())/MIB, 'MiB')
        root.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('stage', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('-j', type=int, default=4)
    args = parser.parse_args()
    pack(args.stage, args.output, args.j)
