"""Build an isolated RA2 path-search counter from the independent C++ kit."""
import argparse
from collections import Counter
import os
import runpy
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory


def build(kit, dest, jobs, reuse=False):
    sys.path.insert(0, str(kit/'tools'))
    import aot
    import hot_blocks
    specialize = hot_blocks.specialize

    def with_counters(src, parts, main, headers, work, *args, **kwargs):
        specialize(src, parts, main, headers, work, *args, **kwargs)
        header = work/'x86.h'
        watch = 'static inline void recomp_watch(uint32_t a, uint32_t n, uint64_t v) {'
        header.write_text(hot_blocks.replace_once(header.read_text(), watch, watch + """
    extern uint32_t pathStack, pathStores;
    if (pathStack && (pathStack-a > 512u || pathStack-a < n)) ++pathStores;"""))
        dispatch = work/'main.cpp'
        loop = 'for (int i=0; i<8192; ++i)'
        code = hot_blocks.replace_once(dispatch.read_text(), loop,
            'extern uint32_t pathEpoch, pathIndex; ++pathEpoch; ' + loop)
        for pc in ('00427814', '00427837'):
            call = f'hot_{pc}(&cpu);'
            if call not in code:
                raise ValueError(f'expected hot dispatch at {pc}')
            code = code.replace(call, 'pathIndex=i; ' + call)
        dispatch.write_text(code)

    src = kit/'src/ra2/main'
    parts = json.loads((src/'manifest.json').read_text())
    probes = {0x427370:'begin', 0x42767e:'expand', 0x427814:'query', 0x427837:'result'}
    if reuse:
        probes = {0x427814:"begin", 0x427837:"end"}
    owner, = [name for name, pcs in parts.items() if probes.keys() <= set(pcs)]
    text = (src/owner).read_text()
    for pc, name in probes.items():
        signature = f'void fn_{pc:08x}(X86 *RECOMP_CTX c) {{'
        if text.count(signature) != 1:
            raise ValueError(f'unknown translation at {pc:x}')
        # The hot dispatcher also copies these bodies. Declare the hook
        # inside the function so both translation units use the same state.
        hook = 'reuse' if reuse else 'path'
        text = text.replace(signature, signature + f'\n    extern void {hook}_{name}(X86*); {hook}_{name}(c);')
    dest.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=dest) as tmp:
        root = Path(tmp)
        (root/'meta.json').write_text('{"game":"ra2","launcher":false}')
        for name in [*parts, 'manifest.json']:
            if name != owner:
                (root/name).symlink_to(src/name)
        probe = Path(__file__).with_name('query-reuse.cpp' if reuse else 'path-count.cpp')
        (root/owner).write_text(text + probe.read_text())
        exports = aot.EXPORTS
        aot.EXPORTS = [*exports, 'queryReuse' if reuse else 'pathStats']
        if not reuse:
            hot_blocks.specialize = with_counters
        try:
            aot.compile_guest(root, root, jobs, 2, fast_army=True, peer=True,
                              simd_display=True, core=kit/'core',path_queries=reuse,audio=reuse,bulk=reuse)
        finally:
            hot_blocks.specialize = specialize
            aot.EXPORTS = exports
        (root/'debug.wasm').replace(dest/'ra2.wasm')
        if reuse:
            (root/'meta.json').replace(dest/'meta.json')


def summarize(lines):
    """PATH N covers the interval ending at the first observation of tick N."""
    total = Counter()
    peak = (0, 0)
    max_checks = 0
    n = 0
    for line in lines:
        if not line.startswith('PATH '):
            continue
        _, tick, data = line.split(' ', 2)
        row = json.loads(data)
        if int(tick) != n + 1 or row['invalid'] or row['waiting']:
            raise ValueError(f'unpaired or missing observation near tick {tick}')
        n += 1
        if not (0 <= row['disagreements'] <= row['revisits'] <= row['checks']
                and 0 <= row['repeated'] <= row['expanded']
                and 0 <= row['infantry'] <= row['checks']):
            raise ValueError(f'inconsistent counters at tick {tick}')
        if not (0 <= row['repeatStored'] <= min(row['stored'], row['revisits'])
                and row['stored'] <= row['checks']
                and 0 <= row['changedSaved'] <= row['checks']
                and 0 <= row['changedRegs'] <= row['revisits']
                and 0 <= row['changedFlags'] <= row['revisits']
                and 0 <= row['differentCost'] <= row['comparable'] <= row['revisits']):
            raise ValueError(f'inconsistent side effects at tick {tick}')
        peak = max(peak, (row['checks'], n))
        max_checks = max(max_checks, row.pop('maxChecks'))
        total.update(row)
    if n != 110 or not total['checks'] or not total['searches']:
        raise ValueError('expected 110 SOV01T observations with active pathfinding')
    return dict(total, peakChecks=peak[0], peakEndingTick=peak[1], maxChecks=max_checks)


def replay(dest, save):
    compare = runpy.run_path(str(Path(__file__).with_name('army-compare.py')))
    root = compare['ROOT']/'build'
    os.environ.update(ARMY_GROUND='1', ARMY_FORMATION='1', ARMY_CENSUS='1')
    def collect(module, name):
        lines = compare['replay'](module, root/'drag-ra2', root/'source-wasm/ra2-launcher.wasm', save)
        (dest/name).write_text('\n'.join(lines)+'\n')
        return lines

    baseline = collect(root/'source-wasm/ra2.wasm', 'base.log')
    measured = collect(dest/'ra2.wasm', 'run.log')
    compare['compare'](baseline, measured)
    print(json.dumps(summarize(measured)))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit', type=Path)
    parser.add_argument('dest', type=Path)
    parser.add_argument('-j', type=int, default=5)
    parser.add_argument('--save', type=Path, help='run paired 10k replays on a zone save after building')
    parser.add_argument('--reuse',action='store_true',help='build the Chrome per-tick argument probe')
    args = parser.parse_args()
    if args.save and args.reuse:
        parser.error('--reuse requires the browser runner')
    build(args.kit.resolve(), args.dest.resolve(), args.j, args.reuse)
    if args.save:
        replay(args.dest.resolve(), args.save)
