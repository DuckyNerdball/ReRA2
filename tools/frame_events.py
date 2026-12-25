"""Extract observed simulation transitions from the local C6 JSONL probe."""
import argparse
import csv
import json
import sys


def frames(path, start, end):
    # Concurrent localhost requests can finish in a different order.
    with open(path, 'rb') as stream:
        for line in stream:
            number = int(line[1:line.index(b',')])
            if start <= number <= end:
                yield json.loads(line)


def transitions(rows, kind, target, profile):
    data = {}
    yr = profile == 'yuri'
    for tick, _, units, _, factories in rows:
        unit = next((r for r in units if r[0] == target), None)
        if unit and len(unit) == 48:
            # Earlier diagnostic retained all words through offset 0xbc.
            pos = 39 if yr else 34
            unit = [target, unit[27], *unit[pos:pos+3]]
        health = unit[1] if unit else None
        if kind == 'damage':
            data[tick] = (health,)
        else:
            progress = {r[2] if len(r) == 4 else r[22 if yr else 21]:
                        r[1] if len(r) == 4 else r[9] for r in factories}
            data[tick] = (progress.get(target), health, *(unit[2:5] if unit else [None]*3))
    previous = None
    last = None
    for tick, state in sorted(data.items()):
        if state != last:
            yield [previous + 1 if previous is not None else tick, tick, *state]
        last, previous = state, tick


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('profile', choices=['ra2', 'yuri'])
    parser.add_argument('path')
    parser.add_argument('kind', choices=['damage', 'tank'])
    parser.add_argument('object', type=lambda s: int(s, 0))
    parser.add_argument('start', type=int)
    parser.add_argument('end', type=int)
    args = parser.parse_args()
    out = csv.writer(sys.stdout, lineterminator='\n')
    fields = ['hp'] if args.kind == 'damage' else ['progress', 'hp', 'x', 'y', 'z']
    out.writerow(['earliest', 'observed', *fields])
    out.writerows(transitions(frames(args.path, args.start, args.end),
                              args.kind, args.object, args.profile))
