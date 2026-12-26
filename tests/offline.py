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
    if '--update' not in sys.argv:
        browser(SKIRMISH='1')
    if '--update' in sys.argv:
        import hashlib
        import json
        import shutil
        sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
        from stage import offline_index, write

        def update(root,broken):
            proc=subprocess.Popen(['python3','tools/serve-stage.py',str(root),'--port',port],
                                  stdout=subprocess.DEVNULL)
            try:
                time.sleep(1)
                assert proc.poll() is None
                browser(INSTALL_ONLY='1',BROKEN_UPDATE='1' if broken else '')
            finally:
                proc.terminate()
                proc.wait()

        with TemporaryDirectory(dir=Path(tree).parent) as scratch:
            root=Path(scratch)/'candidate'
            shutil.copytree(tree,root,copy_function=os.link)
            profile=json.loads((root/'versions.json').read_bytes())[game]
            old=profile.pop('offline')['digest']
            path=root/profile['config']
            config=json.loads(path.read_bytes())
            release=config['release']=profile['release']='update-test'
            program=path.parent.name
            content=config['saves']['content']
            signature=hashlib.sha256(f'{game}/{release}/{program}/{content}'.encode()).hexdigest()
            profile['saves']['build']=config['saves']['build']=signature
            # Break hard links before writing any candidate metadata.
            for item in (path,root/'versions.json',root/f'offline-{game}.json'):
                item.unlink()
            write(path,config)
            index={game:profile}
            offline_index(root,index)
            write(root/'versions.json',index)
            path.write_bytes(b'{}')
            update(root,True)
            browser(MISSION=mission,EXPECT_SNAPSHOT=old,OFFLINE_RESUME='1')
            write(path,config)
            update(root,False)
            browser(MISSION=mission,EXPECT_SNAPSHOT=profile['offline']['digest'],EXPECT_EMPTY_SAVES='1')
