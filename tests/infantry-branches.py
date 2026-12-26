"""Isolated AOT experiment for two alternative SOV01T passability paths."""
import argparse
from pathlib import Path
import sys

# Reuse the instruction sequence, never the value. Each query can observe
# changed guest state and must recheck every indirect target and return.
QUERY = (0x6d8540,0x6d8554,0x713420,0x713435,0x6d855f,0x6d857e,
         0x6c12c0,0x506950,0x6d8589,0x6df5c0,0x6d8590)
BRANCHES = (
    (0x50338a,0x5033bb,0x5033c5,0x5033de,0x6cd670,0x6d85a0,0x6c12c0,
     0x506950,0x6d85ab,0x6df680,0x6d85b2,0x6d85c9) + QUERY +
    (0x6d85d6,0x6cd678,0x6cd67c,0x6cd681,0x5033e9,0x5033f1) + QUERY +
    (0x5033fe,0x733a90,0x733a9a,0x733aa7,0x503405,0x503988),
    (0x50375d,0x503761,0x50377d,0x453c40,0x503784,0x6c16f0,0x6c1704,
     0x6c12c0,0x506950,0x6c170e,0x6df680,0x6c1715,0x6c1760) + QUERY +
    (0x6c176a,0x6c176f) + QUERY + (0x6c177b,) + QUERY + (0x6c178f,) + QUERY +
    (0x6c17a8,0x6c17da,0x6c17e2,0x50378f,0x50379c,0x5037e5,0x5037f9,0x503802),
)


def install(h):
    original = h.army_blocks

    def include(parts):
        required = set().union(*BRANCHES)
        if not required.issubset(set().union(*parts.values())):
            raise ValueError('missing infantry branch translations')
        return original(parts) | required

    h.army_blocks = include
    h.ARMY_TRACES += BRANCHES


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('-j', type=int, default=8)
    args = parser.parse_args()
    sys.path.insert(0, str(args.kit.resolve()/'tools'))
    import hot_blocks
    import source_build
    install(hot_blocks)
    source_build.build(args.output.resolve(), ['ra2'], args.j, development=True)
