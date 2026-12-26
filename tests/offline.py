"""Install one profile, then cold-start Chrome with the local server stopped."""
import os
from pathlib import Path
import socket
import subprocess
import sys
from tempfile import TemporaryDirectory
import time

tree, game=sys.argv[1:3]
mission={'ra2':'all01t.map','yuri':'all02umd.map'}[game]
with socket.socket() as probe:
    probe.bind(('127.0.0.1',0))
    port=str(probe.getsockname()[1])
with TemporaryDirectory(prefix='offline-browser-') as folder:
    def browser(target=game,**extra):
        Path(folder,'DevToolsActivePort').unlink(missing_ok=True)
        env={**os.environ,'OFFLINE_TEST_DIR':folder,**extra}
        subprocess.run(['node','tests/browser-aot.mjs',target,port,'1024x768'],env=env,check=True)
    server=subprocess.Popen(['python3','tools/serve-stage.py',tree,'--port',port],stdout=subprocess.DEVNULL)
    try:
        time.sleep(1)
        assert server.poll() is None
        if '--switch' in sys.argv:
            browser('ra2' if game=='yuri' else 'yuri',INSTALL_ONLY='1')
        browser(INSTALL_ONLY='1')
    finally:
        server.terminate()
        server.wait()
    browser(MISSION=mission,TEST_SWITCH=str(int('--switch' in sys.argv)))
    browser(SKIRMISH='1')
