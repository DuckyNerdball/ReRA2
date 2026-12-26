"""Fuse the verified getter inside the two register traces, not only at dispatch."""
import argparse
from pathlib import Path
import sys


def fuse(h, body):
    # The enclosing segment already reserves the full budget. A failed
    # guard has no side effects, so let ordinary dispatch retry the PC.
    segment = '\n'.join(
        f'if(local.eip!={pc}) goto done;\nhot_{pc:08x}(&local); last={pc}; ++count;'
        for pc in h.PATH_CHECK)
    code = f"""if(local.eip!={h.PATH_CHECK[0]}) goto done;
    {{
        int consumed=path_check(&local,last);
        count+=consumed;
        if(consumed!=33) goto done;
    }}"""
    return h.replace_once(body, segment, code)


def install(h):
    original = h.register_trace
    check = h.path_check
    verified = False

    def verify(bodies):
        nonlocal verified
        helper = check(bodies)
        verified = bool(helper)
        return helper

    def optimize(trace, occupants=False):
        body, case = original(trace, occupants)
        if not verified or len(h.PATH_CHECK) != 33:
            raise ValueError('missing guarded path_check')
        return fuse(h, body), case

    h.register_trace = optimize
    h.path_check = verify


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
