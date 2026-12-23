import sys
import tempfile
import subprocess
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools'))
from inventory import ROOT, IMAGES, files, json, hashlib

with tempfile.TemporaryDirectory() as tmp:
    for game in ('ra2', 'yuri'):
        target = Path(tmp)/game
        target.mkdir()
        index = json.loads((ROOT/f'private/{game}.json').read_text())['files']
        with (IMAGES/f'{game}.img').open('rb') as f:
            for path, _, size, chunks in files(f, {}):
                name = path.split('/',1)[-1].lower()
                if name in ('ra2.ini', 'ra2.mix', 'ra2md.mix', 'ra2md.ini'):
                    data = b''.join(chunks)[:size]
                    assert hashlib.sha256(data).hexdigest() == index[name]['sha256']
                    (target/name).write_bytes(data)
    for phase in ('write','restart'):
        subprocess.run(['node', ROOT/'tests/files.mjs', tmp, phase], check=True)
