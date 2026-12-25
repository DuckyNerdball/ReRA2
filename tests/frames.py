"""Validate the C6 tables, including uncertainty from asynchronous sampling."""
import csv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / 'reports' / 'C6'


def read(name):
    with (ROOT / name).open() as f:
        rows = [{k: int(v) if v else None for k, v in r.items()} for r in csv.DictReader(f)]
    previous = -1
    for r in rows:
        assert previous < r['earliest'] <= r['observed'], (name, r)
        previous = r['observed']
    return rows


def check_damage(name):
    rows = read(name)
    assert len(rows) == 101, name
    assert [r['hp'] for r in rows[:-1]] == list(range(300, 0, -3)), name
    assert rows[-1]['hp'] in (0, None), name
    intervals = [b['observed']-a['observed'] for a,b in zip(rows[1:],rows[2:])]
    print(name, 'observed spacing', min(intervals), max(intervals))
    return sum(r['earliest'] != r['observed'] for r in rows)


def check_tank(name, step):
    rows = read(name)
    assert rows[0]['progress'] is None and rows[0]['hp'] is None
    start = rows[1]['observed']
    assert rows[1]['earliest'] == start
    offsets = []
    for i in range(55):
        row = rows[i+1]
        assert row['progress'] == i and row['hp'] == 300, (name,row)
        assert (row['x'],row['y'],row['z']) == (0,0,0)
        target = start + i*step
        if not row['earliest'] <= target <= row['observed']:
            offsets.append((i,row['earliest']-target,row['observed']-target))
    if offsets:
        print(name, 'stage and offset bounds from uniform spacing:', offsets)
    end = rows[55]['observed']
    assert rows[55]['earliest'] <= start + 54*step <= end
    deployed = rows[56]
    assert deployed['progress'] is None and deployed['hp'] == 300
    assert deployed['x'] and deployed['y']
    assert deployed['earliest'] == deployed['observed'] == end+1
    return rows[55]['earliest']-start, end-start


if __name__ == '__main__':
    for game, step in [('ra2',8), ('yuri',12)]:
        for engine in ('native','wasm'):
            prefix = f'{game}-{engine}'
            gaps = check_damage(prefix+'-damage.csv')
            elapsed = check_tank(prefix+'-tank.csv',step)
            print(prefix, 'uncertain hit frames', gaps, 'production ticks', elapsed)
