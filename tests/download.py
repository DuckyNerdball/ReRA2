"""Run the download build against temporary installation directories on loopback."""
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
from threading import Thread
from http.server import ThreadingHTTPServer
from contextlib import redirect_stdout

from hashlib import file_digest

def digest(path):
    with path.open('rb') as stream:
        return file_digest(stream, 'sha256').hexdigest()


def check(source, package):
    site = package / 'site'
    versions = json.loads((site / 'versions.json').read_bytes())
    assert versions['ra2']['onlineOrigin'] == versions['yuri']['onlineOrigin']
    omega = versions.get('mental-omega', {})
    extended = bool(omega.get('omega'))
    assert (site / 'omega').exists() == extended
    if extended:
        assert (site / 'omega/debug.wasm').is_file()
        assert not (site / 'omega/files').exists()
        assert any(not f.get('base') for f in omega['required'])
        assert any(f.get('base') for f in omega['required'])
    assert not (site / 'objects').exists()
    assert not any(f.suffix.lower() in ('.img','.exe','.dll','.mix') for f in package.rglob('*'))
    modules = [f.relative_to(site) for f in site.rglob('*.wasm')]
    assert len(modules) == (5 if extended else 4)
    assert all(digest(site / name) == digest(source / name) for name in modules)
    spec = importlib.util.spec_from_file_location('serve', package / 'serve.py')
    server = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(server)
    with ThreadingHTTPServer(('127.0.0.1',0),server.Handler) as http, open(os.devnull,'w') as sink:
        http.root = site.resolve()
        thread = Thread(target=http.serve_forever,daemon=True)
        thread.start()
        try:
            with redirect_stdout(sink):
                for game,mission in [('ra2','sov01t.map'),('yuri','all07smd.map')]:
                    with TemporaryDirectory(dir=source.parent) as tmp:
                        for item in versions[game]['required']:
                            sha = item['digest']
                            os.link(source/'objects/sha256'/sha[:2]/sha, Path(tmp)/item['path'].upper())
                        env = dict(os.environ, DOWNLOAD_TEST_FOLDER=str(Path(tmp).resolve()),
                                   CHECK_MODULES='1', MISSION=mission, SAMPLE_MS='1400')
                        subprocess.run(['node','tests/browser-aot.mjs',game,str(http.server_port),'1024x768'],
                                       env=env,check=True)
        finally:
            http.shutdown()
            thread.join()


if __name__ == '__main__':
    check(Path(sys.argv[1]),Path(sys.argv[2]))
