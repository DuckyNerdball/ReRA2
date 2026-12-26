"""Check private staged assets with the current display code in a fresh local browser."""
import argparse
from contextlib import redirect_stdout
import http.server
import io
import json
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
from time import monotonic

ROOT = Path(__file__).resolve().parents[1]
Stage = runpy.run_path(str(ROOT/'tools/serve-stage.py'))['Handler']
PAGE = b'''<!doctype html><meta charset="utf-8">
<main><div data-loading="loading"></div></main><script type=module>
import {run} from './runtime.mjs'
import {launch} from './launcher.mjs'
import {browserStore} from './files.mjs'
import {campaignRequest} from './campaign.mjs'
const report=data=>fetch('/result',{method:'POST',body:JSON.stringify(data)})
const container=document.querySelector('main div')
const controller=new AbortController()
const [id,mode]=location.hash.slice(1).split('-')
let revealed=false
const samples=new Set()
let last
function observe() {
  const canvas=container.querySelector('canvas')
  if (!canvas || container.dataset.loading) return
  const pixels=canvas.getContext('2d').getImageData(100,100,380,300).data
  let sum=0
  for (let i=0;i<pixels.length;i+=104) sum=(sum*31+pixels[i])>>>0
  if (!sum) return
  if (mode==='menu' && container.dataset.event==='dialog:226') {
    samples.add(sum)
    if (samples.size>=7) done()
  } else if (mode==='campaign' && !revealed) {
    revealed=true
    last=sum
  }
}
function done(error) {
  if (controller.signal.aborted) return
  clearInterval(timer)
  controller.abort()
  report({id,mode,revealed,first:last,frames:samples.size,error})
}
const timer=setInterval(()=>{
  const error=container.querySelector('p')?.textContent
  if(error) done(error)
  else observe()
},125)
container.addEventListener('primary-update',e=>{
  if (mode==='campaign' && e.detail.tick>0 && e.detail.tick<100000) done(revealed?undefined:'loading concealed')
})
try {
  const index=await (await fetch('versions.json')).json()
  const campaign=mode==='campaign'?campaignRequest(id,{mission:id==='ra2'?'all01t.map':'all01umd.map'}):undefined
  await launch({id,index,store:await browserStore(),run,container,signal:controller.signal,campaign})
} catch(e) {done(e.stack)}
</script>'''


class Handler(Stage):
    def do_POST(self):
        if self.path!='/result' or self.headers.get('Sec-Fetch-Site')!='same-origin':
            return self.send_error(403)
        self.server.result=json.loads(self.rfile.read(min(int(self.headers['Content-Length']),4096)))
        self.send_response(204)
        self.end_headers()

    def do_GET(self):
        if self.headers.get('Host')!=f'127.0.0.1:{self.server.server_port}' or self.headers.get('Sec-Fetch-Site','none') not in ('none','same-origin'):
            return self.send_error(403)
        path=self.path[1:]
        if path=='test.html':
            data=PAGE
            if self.server.launcher:
                data=(ROOT/'web/index.html').read_bytes().replace(b'</html>',b"""
<script type=module>
const wait=()=>new Promise(r=>setTimeout(r,100))
async function check() {
  for(let i=0;i<80 && !document.querySelector('button.poster');i++) await wait()
  document.querySelector('button.poster[data-game=yuri]').click()
  for(let i=0;i<80;i++) {
    const film=document.querySelector('.radar video')
    if(film && film.currentTime>0.2 && film.getBoundingClientRect().width>100 &&
       getComputedStyle(film.previousElementSibling).display==='none') {
      document.querySelector('#back').click()
      if(film.isConnected || !film.paused) throw Error('menu still playing')
      return {revealed:true}
    }
    await wait()
  }
  throw Error('missing launcher animation')
}
fetch('/result',{method:'POST',body:JSON.stringify(await check().catch(e=>({error:e.message})))})
</script></html>""")
            mime='text/html'
        elif path in self.server.modules:
            data=self.server.modules[path].read_bytes()
            mime='text/javascript'
        elif path=='menu-yuri.bin':
            self.server.clips+=1
            data=self.server.clip.read_bytes()
            mime='application/octet-stream'
        elif path==self.server.config:
            config=json.loads((self.server.root/path).read_bytes())
            data=json.dumps(dict(config,menuClip='./menu-yuri.bin')).encode()
            mime='application/json'
        else:
            return super().do_GET()
        self.send_response(200)
        self.send_header('Content-Type',mime)
        self.send_header('Content-Length',str(len(data)))
        self.end_headers()
        self.wfile.write(data)


def test(args, target):
    chrome=os.getenv('CHROME','/Applications/Google Chrome.app/Contents/MacOS/Google Chrome')
    with tempfile.TemporaryDirectory() as tmp,http.server.ThreadingHTTPServer(('127.0.0.1',0),Handler) as server:
        server.launcher=target=='yuri-launcher'
        server.root=args.tree.resolve()
        server.modules={p.name:p for p in (ROOT/'web').glob('*.mjs')}
        server.config=json.loads((server.root/'versions.json').read_bytes())['yuri']['config'].removeprefix('./')
        server.clip=args.clip
        server.clips=0
        server.result=None
        server.timeout=.5
        url=f'http://127.0.0.1:{server.server_port}/test.html#{target}'
        proc=subprocess.Popen([chrome,'--headless=new','--disable-background-networking','--no-first-run',
            '--autoplay-policy=no-user-gesture-required','--user-data-dir='+tmp,url],stderr=subprocess.DEVNULL)
        try:
            end=monotonic()+160
            with redirect_stdout(io.StringIO()):
                while not server.result and monotonic()<end and proc.poll() is None:
                    server.handle_request()
            print(server.result,'clip requests',server.clips,flush=True)
            assert server.result and not server.result.get('error')
            assert server.clips==int(target in ('yuri-menu','yuri-launcher'))
            assert server.result['revealed'] or server.result['frames']>=7
        finally:
            proc.terminate()
            proc.wait()


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('tree',type=Path)
    p.add_argument('clip',type=Path)
    args=p.parse_args()
    # The runtime's measurement hook is enabled with the exact #measure fragment.
    PAGE=PAGE.replace(b"let revealed=false",b"if(mode==='campaign') location.hash='measure'; let revealed=false")
    for name in ('yuri-launcher','yuri-menu','ra2-campaign','yuri-campaign'):
        test(args,name)
