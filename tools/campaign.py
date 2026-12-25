"""Check only the plaintext campaign descriptors in the pinned local images."""
import hashlib
import json
import re

from inventory import ROOT, IMAGES, TARGETS, files


def inventory(game):
    data = json.loads((ROOT / 'private' / f'{game}.json').read_bytes())['files']
    report = ROOT / 'reports'
    maps = json.loads((report / f'A4-{game}.json').read_bytes())['campaign_archives']
    candidates = json.loads((report / f'A4-{game}-tasks.json').read_bytes())['candidates']
    source = 'ra2.mix' if game == 'ra2' else 'ra2md.mix'
    counts = {}
    scenarios = []
    with (IMAGES / f'{game}.img').open('rb') as disk:
        for path, _, size, chunks in files(disk, {}):
            name = path.partition('/')[2].lower()
            if name != source and name not in maps:
                continue
            payload = b''.join(chunks)[:size]
            if hashlib.sha256(payload).hexdigest() != data[name]['sha256']:
                raise ValueError('Changed installation: ' + name)
            if name == source:
                if payload.count(b'[Battles]') != 1:
                    raise ValueError('Ambiguous battle table')
                # Bound the scan to the local text record, never parse a MIX index.
                offset = payload.index(b'[Battles]')
                record = payload[offset:offset+8192].split(b'\0', 1)[0]
                names = re.findall(rb'(?im)^Scenario=([a-z0-9]+\.map)\r?$', record)
                scenarios = sorted(n.decode().lower() for n in names)
            else:
                counts[name] = payload.count(b'[Basic]\r\n')
    extra = [n for n in scenarios if n in ('e31.map', 'e32.map')]
    retail = [n for n in scenarios if n not in extra]
    labels = retail if game == 'ra2' else [n[:5]+'md' for n in retail]
    if sorted(counts) != sorted(maps) or sorted(candidates) != labels:
        raise ValueError('Review campaign candidates for ' + game)
    return dict(source=source, missions=retail, development=extra, basic_sections=counts)


if __name__ == '__main__':
    print(json.dumps({game: inventory(game) for game in TARGETS}, indent=2, sort_keys=True))
