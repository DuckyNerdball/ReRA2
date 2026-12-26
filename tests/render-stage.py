"""Run the existing timing harness against a private, isolated game module."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import runpy
import sys
from threading import Thread
from http.server import ThreadingHTTPServer
from contextlib import redirect_stdout
import tempfile

source = Path(os.environ.get('TEST_STAGE','build/local-standalone'))
module = Path(sys.argv[1])
size = sys.argv[2]
game = os.environ.get('GAME','ra2')
if game not in ('ra2','yuri') or json.loads((module.parent/'meta.json').read_bytes())['game']!=game:
    raise ValueError('unexpected module profile')
with tempfile.TemporaryDirectory(dir='build') as tmp:
    stage = Path(tmp)
    shutil.copytree(source,stage,dirs_exist_ok=True,copy_function=os.link)
    profile = json.loads((stage/'versions.json').read_bytes())[game]
    path = stage/profile['config']
    config = json.loads(path.read_bytes())
    config.pop('campaignModules',None)
    movies = os.environ.get('BRIEFING')=='1'
    if movies and game!='ra2':
        raise ValueError('briefing fixture requires RA2')
    if not movies:
        config.pop('briefingMedia',None)
    path.unlink()
    path.write_text(json.dumps(config))
    wasm = stage/config['wasm']
    wasm.unlink()
    shutil.copyfile(module,wasm)
    for name in ('runtime.mjs','launcher.mjs','startup.mjs','threads.mjs','rgb565.mjs'):
        (stage/name).unlink()
        shutil.copyfile(Path(os.environ.get('REPLAY_WEB','web'))/name,stage/name)
    if os.environ.get('LOAD_PROFILE')=='1' or os.environ.get('FIELD_PROFILE')=='1':
        runtime=stage/'runtime.mjs'
        marker='      if (stats) stats.wasmMs+=performance.now()-begin'
        text=runtime.read_text()
        if text.count(marker)!=1:
            raise ValueError('unrecognized dispatch loop')
        startup = '!host.get(address)' if os.environ.get('LOAD_PROFILE')=='1' else 'false'
        runtime.write_text(text.replace(marker,marker+"""
      if(stats && (window.fieldProfile || """+startup+""")){
        const profile=window.fieldProfile ?? (window.loadProfile??={slices:{},imports:{}})
        const counts=pc===0x20504?profile.slices:profile.imports
        const key=pc===0x20504?x.last().toString(16):name
        counts[key]=(counts[key]??0)+1
      }"""))
    if os.environ.get('ARMY_SAVE'):
        if game!='ra2' or movies or os.environ.get('MISSION')!='sov01t.map' or os.environ.get('OFFLINE_TEST_DIR'):
            raise ValueError('use a disposable RA2 SOV01T profile')
        shutil.copyfile(os.environ['ARMY_SAVE'],stage/'army.bin')
        shutil.copyfile('tests/army-browser.mjs',stage/'army-browser.mjs')
        (stage/'conscript-move.mjs').write_text(Path('tests/conscript-move.mjs').read_text().replace('../web/','./'))
        queue=stage/'mission-queue.mjs'
        queue.unlink()
        shutil.copyfile('web/mission-queue.mjs',queue)
        runtime=stage/'runtime.mjs'
        text=runtime.read_text()
        army={key:os.environ.get('ARMY_'+key.upper())=='1' for key in ('burst','stream','adjacent','census','formation','placed','ground','near','roster')}
        if 'ARMY_WINDOW' in os.environ:
            army['windowSteps']=int(os.environ['ARMY_WINDOW'])
            if not army['burst'] or army['windowSteps']<110:
                raise ValueError('ARMY_WINDOW requires ARMY_BURST and at least 110 steps')
        if os.environ.get('ARMY_FIXED_CLOCK')=='1':
            # Match tests/startup.mjs. Use the same guest clock for both
            # processes but independent dispatch counts. Leave wall time alone.
            army['fixedClock']=True
            for marker, extra in (
                ('  async function processGuest({meta,image,code}) {', '    let dispatchIndex=0'),
                ('      if (stats) stats.wasmMs+=performance.now()-begin',
                 '      if(dispatchIndex++%32===0 || pc===0x20504)session.advanceClock()'),
            ):
                if text.count(marker)!=1:
                    raise ValueError('unrecognized guest dispatch')
                text=text.replace(marker,marker+'\n'+extra)
        if os.environ.get('ARMY_SEARCH_TIME')=='1':
            shutil.copyfile('tests/search-time.mjs',stage/'search-time.mjs')
            text="import {searchTimer} from './search-time.mjs'\n"+text
            for marker, extra in (
                ('    const env={invoke_viij:', '    const search=meta.launcher?null:(session.search=searchTimer())\n    const env={searchEvent:search?.event,invoke_viij:'),
                ('      const pc=x.run(session.now())', '      search?.begin(host.pool.current,begin)\n      const pc=x.run(session.now())'),
                ('      if (stats) stats.wasmMs+=performance.now()-begin',
                 '      if (stats) {const end=performance.now(); search.end(end,pc,host,x); stats.wasmMs+=end-begin}'),
            ):
                if text.count(marker)!=1:
                    raise ValueError('unknown search timing boundary')
                text=text.replace(marker,extra)
            if os.environ.get('ARMY_ISOLATED')=='1':
                text="if(!globalThis.crossOriginIsolated)throw Error('Timing isolation unavailable')\n"+text
            if os.environ.get('ARMY_OUTSIDE')=='1':
                text=text.replace("import {searchTimer}", "import {searchTimer,outsideProfile}")
                text=text.replace("session.search=searchTimer()", "session.search=searchTimer(undefined,outsideProfile())")
        if os.environ.get('ARMY_STEPS'):
            army['sampleSteps']=[int(step) for step in os.environ['ARMY_STEPS'].split(',')]
        if (army['stream'] or army['adjacent']) and not army['burst']:
            raise ValueError('ARMY_STREAM and ARMY_ADJACENT require ARMY_BURST=1')
        # Profile only the disposable browser fixture. The import interval
        # includes asynchronous waits and any drawing done by the import.
        for marker,replacement in [
            ('  if(config.omega){', "  campaign=await (await import('./army-browser.mjs')).restoreArmy(files,session,"+json.dumps(army)+")\n  if(config.omega){"),
            ('      if(pc===0x20504 && stats)', """      if(!meta.launcher && !session.campaignPoll){
        session.armyCost.start=performance.now()
        session.measureArmy(host,x,pc,host.get(address))
        session.armyCost.probeMs+=performance.now()-session.armyCost.start
      }
      if(pc===0x20504 && stats)"""),
            ('      } else await host.invoke(name)', """      } else if(stats){
        const importStart=performance.now()
        await host.invoke(name)
        session.armyCost.importMs+=performance.now()-importStart
      } else await host.invoke(name)"""),
            ('        wake(true)', """        const wakeStart=performance.now()
        wake(true)"""),
            ('        wake=null\n        await yieldTask()',
             """        wake=null
        await yieldTask()
        if(stats)session.armyCost.wakeMs+=performance.now()-wakeStart""")
        ]:
            if text.count(marker)!=1:
                raise ValueError('unrecognized runtime marker: '+marker)
            text=text.replace(marker,replacement)
        runtime.write_text(text)
    if os.environ.get('REDRAW')=='1':
        flag = int(os.environ.get('DIRTY','0'))
        if flag not in (0,1,2):
            raise ValueError('invalid redraw request')
        config['drawProbe'] = dict(dirty=flag, sample=os.environ.get('BLOCKS')=='1', audit=os.environ.get('AUDIT')=='1')
        path.write_text(json.dumps(config))
        for item in ('tools/draw-state.mjs','tools/observe.mjs','tools/sim-rng.mjs'):
            dest = stage/Path(item).name
            dest.unlink(missing_ok=True)
            shutil.copyfile(item,dest)
    handler = runpy.run_path('tools/serve-stage.py')['Handler']
    if os.environ.get('ARMY_SEARCH_TIME')=='1' and os.environ.get('ARMY_ISOLATED')=='1':
        # Use a higher precision clock only on this disposable loopback site.
        class Isolated(handler):
            def end_headers(self):
                self.send_header('Cross-Origin-Opener-Policy','same-origin')
                self.send_header('Cross-Origin-Embedder-Policy','require-corp')
                super().end_headers()
        handler=Isolated
    with ThreadingHTTPServer(('127.0.0.1',0),handler) as server:
        server.root = stage.resolve()
        thread = Thread(target=server.serve_forever,daemon=True)
        thread.start()
        try:
            env = dict(os.environ, LANGUAGE='en', SPEED='4', SAMPLE_MS=os.environ.get('SAMPLE_MS','12000'),
                       MISSION=os.environ.get('MISSION','all07smd.map' if game=='yuri' else 'sov05u.map'))
            with open(os.devnull,'w') as quiet, redirect_stdout(quiet):
                port = str(server.server_port)
                args = (['tests/briefing-browser.mjs',size,port] if movies else
                        ['tests/browser-aot.mjs',game,port,size])
                subprocess.run(['node',*args],env=env,check=True)
        finally:
            server.shutdown()
            thread.join()
