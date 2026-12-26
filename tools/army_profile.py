"""Analyse isolated browser slice counts against the actual RA2 translation."""
import argparse
import json
from pathlib import Path

from hot_blocks import HOT, army_blocks


def ranked(samples, parts):
    available = {pc for group in parts.values() for pc in group}
    existing = HOT | army_blocks(parts)
    counts = {int(key, 16): value for key, value in samples.items()}
    if not counts or any(type(n) is not int or n <= 0 for n in counts.values()):
        raise ValueError("expected positive slice counts")
    if not counts.keys() <= available:
        raise ValueError("sampled PCs missing from translation")
    return counts, sorted(counts.keys() - existing, key=lambda pc: (-counts[pc], pc))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("samples", type=Path)
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    parts = json.loads(args.manifest.read_bytes())
    phases = json.loads(args.samples.read_bytes())
    print("Cumulative slice coverage including existing hot blocks")
    for phase in ("setup", "orders", "movement"):
        counts, extra = ranked(phases[phase], parts)
        total = sum(counts.values())
        active = total - sum(counts[pc] for pc in extra)
        print(phase, total, "samples,", len(counts), "distinct blocks")
        for n in (0, 64, 256, 512, 1024, 2048):
            covered = active + sum(counts[pc] for pc in extra[:n])
            print(f"  +{n:4d} {covered / total:6.1%}")
        print("Next PCs:", " ".join(f"{pc:x}({counts[pc]})" for pc in extra[:10]))


if __name__ == "__main__":
    main()
