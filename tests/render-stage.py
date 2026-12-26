"""Run the existing timing harness against a private, isolated RA2 module."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import runpy
from threading import Thread
from http.server import ThreadingHTTPServer
from contextlib import redirect_stdout
import tempfile

source = Path('build/local-standalone')
module = Path(sys.argv[1])
size = sys.argv[2]
with tempfile.TemporaryDirectory(dir='build') as tmp:
    stage = Path(tmp)
    shutil.copytree(source,stage,dirs_exist_ok=True,copy_function=os.link)
    profile = json.loads((stage/'versions.json').read_bytes())['ra2']
    path = stage/profile['config']
    config = json.loads(path.read_bytes())
    config.pop('campaignModules',None)
    movies = os.environ.get('BRIEFING')=='1'
    if not movies:
        config.pop('briefingMedia',None)
    path.unlink()
    path.write_text(json.dumps(config))
    wasm = stage/config['wasm']
    wasm.unlink()
    shutil.copyfile(module,wasm)
    for name in ('runtime.mjs','launcher.mjs'):
        (stage/name).unlink()
        shutil.copyfile(Path('web')/name,stage/name)
    handler = runpy.run_path('tools/serve-stage.py')['Handler']
    with ThreadingHTTPServer(('127.0.0.1',0),handler) as server:
        server.root = stage.resolve()
        thread = Thread(target=server.serve_forever,daemon=True)
        thread.start()
        try:
            env = dict(os.environ, LANGUAGE='en', SPEED='4', SAMPLE_MS='12000',
                       MISSION=os.environ.get('MISSION','sov05u.map'))
            with open(os.devnull,'w') as quiet, redirect_stdout(quiet):
                port = str(server.server_port)
                args = (['tests/briefing-browser.mjs',size,port] if movies else
                        ['tests/browser-aot.mjs','ra2',port,size])
                subprocess.run(['node',*args],env=env,check=True)
        finally:
            server.shutdown()
            thread.join()
