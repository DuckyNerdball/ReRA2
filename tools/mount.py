"""Development only. Reference verified FAT extents without copying game data."""
import hashlib
import os
import json
from inventory import ROOT, IMAGES, files


def mount(tmp):
    index = json.loads((ROOT/'private/yuri.json').read_text())['files']
    image = IMAGES/'yuri.img'
    entries = {}
    with image.open('rb') as f:
        for path, _, size, chunks in files(f, {}):
            if '/' not in path:
                continue
            name = path.split('/',1)[1].lower()
            if os.environ.get('MEDIA')!='video' and name in ('movies01.mix','movies02.mix','movmd03.mix'):
                continue
            ranges = []
            digest = hashlib.sha256()
            for chunk in chunks:
                offset = f.tell()-len(chunk)
                n = min(size,len(chunk))
                digest.update(chunk[:n])
                if ranges and ranges[-1][1] == offset:
                    ranges[-1][1] += n
                else:
                    ranges.append([offset,offset+n])
                size -= n
            if size or digest.hexdigest() != index[name]['sha256']:
                raise ValueError(name)
            entries[name] = ranges
    (tmp/'mount.json').write_text(json.dumps(dict(image=str(image),entries=entries)))
