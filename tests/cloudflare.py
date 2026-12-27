"""Verify the no-movie export independently against the private source site."""
import csv
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
from cloudflare_build import allowed_mounts, objects_for
from source_site import digest


def read(path):
    return json.loads(path.read_bytes())


def check(source, output):
    site = output/'site'
    with (ROOT/'docs/plan/assets.csv').open() as f:
        movies = [row for row in csv.DictReader(f) if row['candidate_group']=='video']
    assert {m['file'] for m in movies} == {'movies01.mix','movies02.mix','movmd03.mix'}
    forbidden = [m[key] for m in movies for key in ('file','sha256')]
    forbidden.extend(('briefingMedia','campaign-media/','all01t-'))
    for path in site.rglob('*.json'):
        text = path.read_text()
        assert not any(s in text for s in forbidden), path
    assert not (site/'campaign-media').exists()
    assert not list(site.glob('all01t-*.bin'))
    before, after = (read(p/'versions.json') for p in (source, site))
    assert not after.get("mental-omega", {}).get("omega")
    assert not (site/"omega").exists()
    expected = set()
    for game in ('ra2','yuri'):
        original = read(source/before[game]['config'])
        original.pop('briefingMedia', None)
        config = read(site/after[game]['config'])
        assert config == original
        if 'menuClip' in config:
            clip = f'menu-{game}.bin'
            assert config['menuClip'] == './' + clip
            assert digest(source/clip) == digest(site/clip)
        assert before[game]['briefings'] == after[game]['briefings']
        expected.update(m['digest'] for m in original['menu']['mounts'])
    inventory = read(output/'inventory.json')
    assert digest(site/'versions.json') == inventory['indexSHA256']
    assert {entry['sha256'] for entry in inventory['entries']} == expected
    assert sum(entry['size'] for entry in inventory['entries']) == inventory['bytes']
    assert {p.name for p in (site/'objects').rglob('*') if p.is_file()} == expected
    # A renamed movie or an unknown object in a base profile must fail closed.
    for row in movies:
        key = row['sha256']
        mount = dict(path='ra2.mix', digest=key, size=int(row['bytes']))
        try:
            objects_for(row['source'], dict(mounts=[mount],objects={key:{}}), allowed_mounts())
        except ValueError:
            continue
        raise AssertionError('accepted renamed movie')
    print('Cloud export verified:',len(expected),'objects, no campaign videos or archive references')


if __name__ == '__main__':
    check(*map(Path,sys.argv[1:]))
