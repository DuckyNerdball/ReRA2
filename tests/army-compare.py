"""Compare two SOV01T movement replays without touching live saves."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import math
import os
import re
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]


def snapshot(lines, window=110):
    frames = []
    start = None
    dispatched = False
    for line in lines:
        if line.startswith('ROSTER '):
            match = re.fullmatch(r'ROSTER (\d+) (\d+) ([0-9a-f]{64})', line)
            if not match or int(match[1]) != len(frames) + 1:
                raise ValueError(f'bad roster at step {len(frames)+1}')
            frames.append((int(match[2]), match[3]))
        elif line.startswith('COPIED '):
            match = re.fullmatch(r'COPIED (1|7) 10000 pending 0', line)
            if not match or start is not None:
                raise ValueError('unexpected order batch')
            start = int(match[1])
        elif line.startswith('DISPATCH '):
            dispatched = line == 'DISPATCH 256 10000 0 0 16'
    if start is None or len(frames) != start + window - 1 or not dispatched:
        raise ValueError(f'incomplete army replay ({len(frames)} steps)')
    return frames


def visits(lines):
    readings = []
    tracked = None
    for line in lines:
        if not line.startswith('MOVE '):
            continue
        move = json.loads(line[5:])
        if tracked is None:
            tracked = 'visited' in move or 'atTarget' in move
        if ('visited' in move) != tracked or ('atTarget' in move) != tracked:
            raise ValueError('incomplete target census')
        if not tracked:
            continue  # Historical replays recorded only movement.
        current, total = move['atTarget'], move['visited']
        if not (0 <= current <= min(total, move['alive']) and total <= 10000):
            raise ValueError('invalid target occupancy')
        if readings and (move['frame'] <= readings[-1][0] or total < readings[-1][2]):
            raise ValueError('non-monotonic target census')
        readings.append((move['frame'], current, total))
    return readings


def post_rate(lines, last_step, window=110):
    """Reconstruct elapsed time from the drained queue to the final census."""
    def one(prefix):
        rows = [line.removeprefix(prefix) for line in lines if line.startswith(prefix)]
        if len(rows) != 1:
            raise ValueError(f'expected a single {prefix.strip()} record')
        return rows[0]

    frame, count, elapsed = one('DRAIN ').split()
    if int(frame) != last_step - window + 2 or int(count) != 10000:
        raise ValueError('orders did not drain on the first step after submission')
    moves = [json.loads(line[5:]) for line in lines if line.startswith('MOVE ')]
    if not moves or moves[-1]['frame'] != last_step or moves[-1]['pending'] != 0:
        raise ValueError('missing final movement sample or outstanding orders')
    duration = moves[-1]['ms'] - float(elapsed)
    if not math.isfinite(duration) or duration <= 0:
        raise ValueError('invalid movement duration')
    rate = 1000 * (last_step - int(frame)) / duration
    if not math.isclose(rate, float(one('POST steps/s '))):
        raise ValueError('reported rate disagrees with replay timings')
    return rate


def replay(module, fixture, launcher, save, log=None):
    with TemporaryDirectory(dir=ROOT/'build') as tmp:
        root = Path(tmp)
        (root/'launcher').mkdir()
        for name in ('assets.bin','meta.json','mount.json','pe.bin','server.bin',
                     'launcher/meta.json','launcher/pe.bin'):
            (root/name).symlink_to((fixture/name).resolve(strict=True))
        (root/'debug.wasm').symlink_to(module.resolve(strict=True))
        (root/'launcher/debug.wasm').symlink_to(launcher.resolve(strict=True))
        env = dict(CONSCRIPTS='10000', ARMY_STREAM='1', LOAD_SAVE=str(save.resolve(strict=True)))
        for key in ('PATH', 'HOME', 'TMPDIR', 'ARMY_CENSUS', 'ARMY_FORMATION', 'ARMY_GROUND'):
            if key in os.environ:
                env[key] = os.environ[key]
        cmd = ['node', ROOT/'tests/startup.mjs', '.']
        if log is not None:
            with log.open('x') as output:
                subprocess.run(cmd, cwd=root, env=env, stdout=output, check=True)
            return log.read_text().splitlines()
        run = subprocess.run(cmd, cwd=root,
                             env=env, stdout=subprocess.PIPE, text=True, check=True)
        return run.stdout.splitlines()


def chrome_pair(baseline, candidate, save, output, fixed_clock, window=110, baseline_web=None):
    """Measure concurrent, isolated Chrome profiles on the same local site."""
    output.mkdir(parents=True, exist_ok=False)
    env = {k:v for k,v in os.environ.items() if not k.startswith(('ARMY_', 'OFFLINE_'))}
    env.update(MISSION='sov01t.map', ARMY_SAVE=str(save.resolve(strict=True)), FOREGROUND='0')
    env['ARMY_WINDOW'] = str(window)
    if fixed_clock:
        env['ARMY_FIXED_CLOCK'] = '1'
    env.setdefault('TEST_STAGE', 'build/cloudflare/site')
    for key in ('BURST', 'STREAM', 'FORMATION', 'PLACED', 'CENSUS', 'GROUND', 'ROSTER'):
        env['ARMY_'+key] = '1'

    def measure(item):
        name, module = item
        run_env = dict(env, REPLAY_WEB=str(baseline_web.resolve(strict=True))) if name=='base' and baseline_web else env
        log = output/(name+'.log')
        with TemporaryDirectory(dir=output) as tmp, log.open('x') as f:
            root = Path(tmp).resolve()
            (root/'meta.json').write_text('{"game":"ra2"}')
            (root/'ra2.wasm').symlink_to(module.resolve(strict=True))
            subprocess.run([sys.executable, '-B', 'tests/render-stage.py', root/'ra2.wasm', '1024x768'],
                           cwd=ROOT, env=run_env, stdout=f, stderr=subprocess.STDOUT, check=True)
        return log.read_text().splitlines()

    with ThreadPoolExecutor(2) as pool:
        return list(pool.map(measure, [('base', baseline), ('candidate', candidate)]))


def compare(left, right, window=110):
    a, b = snapshot(left, window), snapshot(right, window)
    if len(a) != len(b):
        raise ValueError("replays started orders at different steps")
    for prefix in ('CLOCK ', 'START ', 'TARGETS ', 'CELLS 2 '):
        recorded = [[row for row in lines if row.startswith(prefix)] for lines in (left, right)]
        if recorded[0] != recorded[1]:
            raise ValueError(f'different initial orders or unit counts: {recorded}')
    for step, (before, after) in enumerate(zip(a, b), 1):
        if before != after:
            raise ValueError(f'first roster mismatch at step {step}: {before} != {after}')
    first, second = visits(left), visits(right)
    if first and second:
        if first != second:
            raise ValueError('different target visits or occupancy')
        print(f'Target cell at final step: {first[-1][1]}, ever observed there: {first[-1][2]}')
    # Older measurements have no position census. Compare it when both
    # runs provide one, including visits between two MOVE records.
    for prefix in ('DISTANCE ', 'FIRST_VISIT '):
        before, after = ([row for row in log if row.startswith(prefix)] for log in (left, right))
        if before and after and before != after:
            raise ValueError(f'different {prefix.strip()} observations')
    rates = [post_rate(lines, len(a), window) for lines in (left, right)]
    print(f'Post-drain steps/s: baseline {rates[0]:.3f}, candidate {rates[1]:.3f}')
    print(f'{len(a)} consecutive live E2 roster and position digests match')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('baseline', type=Path)
    parser.add_argument('candidate', type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--logs', action='store_true', help='compare existing Node or Chrome logs')
    mode.add_argument('--node-logs', type=Path, metavar='NEW_DIR',
                      help='retain both Node replays, including optional route samples')
    mode.add_argument('--chrome', type=Path, metavar='NEW_DIR',
                      help='run both modules concurrently in Chrome and retain logs here')
    parser.add_argument('--baseline-web', type=Path, help='use alternate browser host scripts for the baseline')
    parser.add_argument('--fixed-clock', action='store_true',
                        help='use Node guest timing for Chrome determinism checks only')
    parser.add_argument('--window', type=int, default=110,
                        help='expected burst observation length including the order step (Chrome or logs)')
    parser.add_argument('--fixture', type=Path, default=ROOT/'build/drag-ra2')
    parser.add_argument('--launcher', type=Path, default=ROOT/'build/source-wasm/ra2-launcher.wasm')
    parser.add_argument('--save', type=Path)
    args = parser.parse_args()
    if args.window < 110 or (args.window != 110 and not (args.chrome or args.logs)):
        parser.error('--window requires at least 110 steps, extended lengths require --chrome or --logs')
    if args.baseline_web and not args.chrome:
        parser.error('--baseline-web requires --chrome')
    if args.fixed_clock and not args.chrome:
        parser.error('--fixed-clock requires --chrome')
    if not args.save:
        fixture = 'zone' if args.chrome else 'placed'
        args.save = ROOT/f'build/benchmarks/sov01t-{fixture}.r2save'

    if args.node_logs:
        args.node_logs.mkdir(parents=True)

    def collect(path, name):
        if args.logs:
            return path.read_text().splitlines()
        return replay(path, args.fixture, args.launcher, args.save,
                      args.node_logs/name if args.node_logs else None)
    if args.chrome:
        compare(*chrome_pair(args.baseline, args.candidate, args.save, args.chrome, args.fixed_clock, args.window, args.baseline_web), window=args.window)
    else:
        compare(collect(args.baseline, 'base.log'), collect(args.candidate, 'candidate.log'), window=args.window)
