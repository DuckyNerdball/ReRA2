"""Analyse isolated browser slice counts against the actual RA2 translation."""
import argparse
from collections import Counter
import json
from pathlib import Path

from hot_blocks import HOT, army_blocks, chained_targets


def ranked(samples, parts):
    available = {pc for group in parts.values() for pc in group}
    existing = HOT | army_blocks(parts)
    counts = {int(key, 16): value for key, value in samples.items()}
    if not counts or any(type(n) is not int or n <= 0 for n in counts.values()):
        raise ValueError("expected positive slice counts")
    if not counts.keys() <= available:
        raise ValueError("sampled PCs missing from translation")
    return counts, sorted(counts.keys() - existing, key=lambda pc: (-counts[pc], pc))


def chains(src, parts):
    hot = HOT | army_blocks(parts)
    links = set()
    for name, pcs in parts.items():
        if hot.isdisjoint(pcs):
            continue
        text = (src / name).read_text()
        for pc in hot.intersection(pcs):
            start = text.index(f'void fn_{pc:08x}(')
            body = text[start:text.index('\n}', start)]
            links.update((pc, dst) for dst in chained_targets(body, pc, True) & hot)
    return links


def remaining(edges, counts, links):
    observed = Counter()
    pending = Counter()
    for pair, n in edges.items():
        src, dst = (int(t, 16) for t in pair.split('>'))
        if type(n) is not int or n <= 0:
            raise ValueError('expected positive edge counts')
        observed[src] += n
        if (src, dst) not in links:
            pending[src, dst] += n
    if observed != counts:
        raise ValueError('edge and block counts disagree')
    return pending


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("samples", type=Path)
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    parts = json.loads(args.manifest.read_bytes())
    phases = json.loads(args.samples.read_bytes())
    if 'edges' in phases:
        links = chains(args.manifest.parent, parts)
    print("Cumulative slice coverage including existing hot blocks")
    for phase in ("setup", "orders", "movement"):
        counts, extra = ranked(phases[phase], parts)
        total = sum(counts.values())
        if 'edges' in phases:
            pending = remaining(phases['edges'][phase], counts, links)
            print(phase, 'outside single-block chains (before trace execution):', f'{pending.total()/total:.1%}',
                  ' '.join(f'{a:x}>{b:x}({n})' for (a,b),n in pending.most_common(10)))
        active = total - sum(counts[pc] for pc in extra)
        print(phase, total, "samples,", len(counts), "distinct blocks")
        for n in (0, 64, 256, 512, 1024, 2048):
            covered = active + sum(counts[pc] for pc in extra[:n])
            print(f"  +{n:4d} {covered / total:6.1%}")
        print("Next PCs:", " ".join(f"{pc:x}({counts[pc]})" for pc in extra[:10]))


if __name__ == "__main__":
    main()
