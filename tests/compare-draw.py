"""Compare complete RGB565 output with the same game time and immutable files."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

TEST = Path(__file__).resolve().with_name('startup.mjs')


def trace(package, module, mission, redraw=""):
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        for name in ('launcher', 'mount.json', 'assets.bin', 'meta.json', 'server.bin', 'pe.bin'):
            (folder/name).symlink_to((package/name).resolve(strict=True))
        (folder/'debug.wasm').symlink_to(module.resolve(strict=True))
        run = subprocess.run(['node', TEST, '.'], cwd=tmp, capture_output=True, text=True,
                             env=dict(os.environ, MISSION=mission, PIXEL_TRACE='0' if redraw else '1', REDRAW_TRACE=redraw))
        if run.returncode:
            raise RuntimeError((run.stdout+run.stderr)[-1200:])
        if redraw:
            lines = run.stdout.splitlines()
            stats, = [line for line in lines if line.startswith('REDRAW ')]
            states = [json.loads(line[6:]) for line in lines if line.startswith('STATE ')]
            if len(states) != 121:
                raise ValueError(len(states))
            print(mission, redraw, stats, flush=True)
            return states
        row, = [json.loads(line[7:]) for line in run.stdout.splitlines() if line.startswith('PIXELS ')]
        if row['lastTick']-row['firstTick']!=120 or row['frames']<2:
            raise ValueError(row)
        print(module, row, flush=True)
        return row


if __name__=='__main__':
    package = Path(sys.argv[1])
    reference, candidate = (Path(name) for name in sys.argv[2:4])
    mission = sys.argv[4]
    if sys.argv[3] == '--redraw':
        baseline = trace(package, reference, mission, 'baseline')
        extra = trace(package, reference, mission, 'extra')
        for a, b in zip(baseline, extra, strict=True):
            if a != b:
                raise SystemExit(f"First divergence at {a['sim']}: {[k for k in a if a[k]!=b[k]]}")
        print('121 simulation samples matched')
    elif trace(package,reference,mission)!=trace(package,candidate,mission):
        raise SystemExit('Guest timing or primary pixels diverged')
