"""Compare complete RGB565 output with the same game time and immutable files."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

TEST = Path(__file__).resolve().with_name('startup.mjs')


def trace(package, module, mission):
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        for name in ('launcher', 'mount.json', 'assets.bin', 'meta.json', 'server.bin', 'pe.bin'):
            (folder/name).symlink_to((package/name).resolve(strict=True))
        (folder/'debug.wasm').symlink_to(module.resolve(strict=True))
        run = subprocess.run(['node', TEST, '.'], cwd=tmp, capture_output=True, text=True,
                             env=dict(os.environ, MISSION=mission, PIXEL_TRACE='1'))
        if run.returncode:
            raise RuntimeError((run.stdout+run.stderr)[-1200:])
        row, = [json.loads(line[7:]) for line in run.stdout.splitlines() if line.startswith('PIXELS ')]
        if row['lastTick']-row['firstTick']!=120 or row['frames']<2:
            raise ValueError(row)
        print(module, row, flush=True)
        return row


if __name__=='__main__':
    package = Path(sys.argv[1])
    reference, candidate = (Path(name) for name in sys.argv[2:4])
    mission = sys.argv[4]
    if trace(package,reference,mission)!=trace(package,candidate,mission):
        raise SystemExit('Guest timing or primary pixels diverged')
