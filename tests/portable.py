"""Smoke-test the exact ZIP with its platform launcher from a path containing spaces."""
from hashlib import sha256
from http.client import HTTPConnection
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
from tempfile import TemporaryDirectory
import time
from zipfile import ZipFile


def smoke(archive):
    with TemporaryDirectory(prefix='ReRA2 test ') as tmp:
        root = Path(tmp)
        with ZipFile(archive) as z:
            assert b'GNU AFFERO GENERAL PUBLIC LICENSE' in z.read('LICENSE')
            for notice in ('RecompCore.txt', 'recomp-kit.txt', 'license_ares.txt'):
                assert z.read('licenses/' + notice)
            assert z.getinfo('start.sh').external_attr >> 16 & 0o111
            assert b'\r\n' in z.read('start.bat')
            assert len(z.namelist()) == len(set(z.namelist()))
            for name in z.namelist():
                assert '..' not in Path(name).parts and not Path(name).is_absolute()
                assert not name.lower().endswith(('.mix','.dll','.exe','.sav','.map','.img','.cpp','.inc'))
                assert not any(x in name for x in ('objects/', 'campaign-media/', 'omega/files/'))
                if name.endswith('.bin'):
                    assert name in ('web/menu-ra2.bin','web/menu-yuri.bin')
            z.extractall(tmp)
        engines = root/'engines'
        modules = {'ra2.wasm','ra2-launcher.wasm','yuri.wasm','yuri-launcher.wasm','omega.wasm'}
        assert {f.name for f in engines.iterdir()} == modules | {'manifest.json','checksums.json'}
        sums = json.loads((engines/'checksums.json').read_bytes())
        assert len(list(root.rglob('*.wasm'))) == 5
        with socket.socket() as s:
            s.bind(('127.0.0.1',0))
            port = s.getsockname()[1]
        win = os.name == 'nt'
        cmd = ['cmd', '/d', '/c', 'start.bat'] if win else ['sh','start.sh']
        env = dict(os.environ, RERA2_SITE_PORT=str(port), RERA2_LAN_PORT='0')
        proc = subprocess.Popen([*cmd,'--no-browser'], cwd=root, env=env)
        try:
            def fetch(path):
                conn = HTTPConnection('127.0.0.1',port,timeout=15)
                try:
                    conn.request('GET','/'+path.removeprefix('./'))
                    res = conn.getresponse()
                    assert res.status == 200, (path,res.status)
                    if path.endswith('.wasm'):
                        assert res.getheader('Content-Type') == 'application/wasm'
                    return res.read()
                finally:
                    conn.close()
            for _ in range(200):
                assert proc.poll() is None, 'launcher stopped'
                try:
                    assert b'src="./host.mjs"' in fetch('')
                    break
                except ConnectionRefusedError:
                    time.sleep(.1)
            else:
                raise RuntimeError('launcher timeout')
            versions = json.loads(fetch('versions.json'))
            assert set(versions) == {'ra2','yuri','mental-omega'}
            for game in ('ra2','yuri'):
                cfg = json.loads(fetch(versions[game]['config']))
                assert cfg['profile'] == game and versions[game]['required']
                assert fetch(cfg['menuClip'])
                base = cfg['wasm'].rsplit('/',1)[0]
                for prefix in ('','launcher/'):
                    assert json.loads(fetch(base+'/'+prefix+'meta.json'))['game'] == game
            for name in ('host.mjs','home.mjs','runtime.mjs','omega/meta.json','omega/files.json'):
                assert fetch(name)
            routes = json.loads(fetch('engine-routes.json'))
            assert set(routes.values()) == modules
            for url, name in routes.items():
                assert sha256(fetch(url)).hexdigest() == sums[name]
            print('Portable ZIP and all five engine routes passed:',cmd)
        finally:
            if win:
                subprocess.run(['taskkill','/pid',str(proc.pid),'/t','/f'],check=False)
            else:
                proc.terminate()
            proc.wait(timeout=15)


if __name__ == '__main__':
    smoke(sys.argv[1])
