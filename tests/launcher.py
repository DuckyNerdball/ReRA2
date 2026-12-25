"""Run the launcher with synthetic profiles, an empty Wasm module and OPFS."""
from pathlib import Path
import http.server
import subprocess
import tempfile

web = Path(__file__).resolve().parents[1] / 'web'
script = b"""
const check = ok=>{if(!ok)throw Error('failed '+new Error().stack)}
const sessions=[], requests=[]
window.reRA2={
  index:Object.fromEntries(['ra2','yuri','mental-omega'].map(id=>[id,{config:id,release:1}])),
  store:await browserStore(),
  run(session) {
    sessions.push(session)
    session.container.addEventListener('settings',e=>session.current=e.detail)
  }
}
window.reRA2.index.ra2.campaign=['all02s.map','sov02smd.map']
window.fetch=async url=>{
  requests.push(url)
  if(url.endsWith('.wasm'))return new Response(Uint8Array.of(0,97,115,109,1,0,0,0))
  return Response.json({profile:url,release:1,wasm:url+'.wasm',supported:['800x600'],
    menu:{objects:{},mounts:[],blockSize:1024}})
}
"""
test = b"""
const one=s=>document.querySelector(s)
const buttons=document.querySelectorAll('nav section > button:first-of-type')
const form=one('form')
async function until(f){
  for(let i=0;i<100;i++){
    if(f())return
    await new Promise(resolve=>setTimeout(resolve,10))
  }
  throw Error('timeout '+one('output').textContent+one('[role=status]').textContent)
}
check(requests.length===0 && buttons.length===3 && !one('input[type=file]'))
const campaign=one('nav select')
check(campaign.options.length===2 && document.querySelectorAll('nav select').length===1)
campaign.value='all02s.map'
one('nav label + button').click()
await until(()=>sessions.at(-1)?.current)
check(sessions.at(-1).campaign.mission==='all02s.map')
one('#maps').click()
const maps=one('dialog[open]')
const picker=maps.querySelector('input')
await until(()=>!picker.disabled)
const transfer=new DataTransfer()
transfer.items.add(new File([`[Basic]
MultiplayerOnly=yes
[Map]
Size=0,0,64,64
Theater=SNOW
[Waypoints]
0=65020
1=20065
[IsoMapPack5]
1=DwALABwBAQEBAQEBAQEBAREAAA==
[Preview]
Size=0,0,2,1
[PreviewPack]
1=CgAGABcBAQEBAQERAAA=
`],'Test.MPR'))
maps.dispatchEvent(new DragEvent('drop',{dataTransfer:transfer}))
await until(()=>!picker.disabled && maps.querySelector('div button'))
maps.querySelector('div button').click()
await until(()=>maps.querySelector('canvas'))
const opfs=await browserStore()
check((await opfs.get('ra2/test.mpr')).size>0)
window.confirm=()=>true
maps.querySelector('div button:last-child').click()
await until(()=>!picker.disabled && !maps.querySelector('div button'))
check(!(await opfs.get('ra2/test.mpr')))
maps.close()
one('#options').click()
form.music.value=0
form.resolution.value='1920x1080'
form.requestSubmit()
await until(()=>!one('dialog').open)
for(const i of [0,1,2,0]){
  const old=sessions.at(-1)
  const n=requests.length
  buttons[i].click()
  await until(()=>sessions.at(-1)?.current && sessions.at(-1)!==old)
  const session=sessions.at(-1)
  check(!old || (old.signal.aborted && !old.container.isConnected))
  check(requests.slice(n).join()===[session.id,session.id+'.wasm'].join())
  check(session.current.music===0 && session.current.resolution==='800x600')
  session.options()
  check(form.music.value==='0' && form.resolution.value==='1920x1080')
  one('#defaults').click()
  one('#cancel').click()
}
sessions.at(-1).options()
check(form.music.value==='0')
one('#defaults').click()
form.requestSubmit()
await until(()=>sessions.at(-1).current.music===70)
const saved=JSON.parse(await (await (await browserStore()).get('settings.json')).text())
check(saved.music===70)
await report("OK")
"""
page = (web/'index.html').read_bytes().split(b'try {')[0] + b"""
const post = fetch.bind(window)
const report = body=>post('/result',{method:'POST',body})
try {
""" + script + b"await home(window.reRA2)\n" + test + b"""
} catch(e) { await report(e.stack) }
</script></html>
"""
files = {'/':page, **{'/'+f:(web/f).read_bytes() for f in
                      ['home.mjs','campaign-ui.mjs','campaign.mjs','map-dialog.mjs','maps.mjs','launcher.mjs','files.mjs','ranges.mjs']}}

class Handler(http.server.BaseHTTPRequestHandler):
    def do_POST(self):
        self.server.result=self.rfile.read(int(self.headers['Content-Length']))
        self.send_response(204)
        self.end_headers()

    def do_GET(self):
        if self.path not in files:
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type','text/html' if self.path=='/' else 'text/javascript')
        self.end_headers()
        self.wfile.write(files[self.path])

with tempfile.TemporaryDirectory() as tmp,http.server.HTTPServer(('127.0.0.1',0),Handler) as server:
    import time
    server.timeout=1
    server.result=None
    proc=subprocess.Popen(['/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
        '--headless=new','--no-first-run','--user-data-dir='+tmp,
        f'http://127.0.0.1:{server.server_port}'],stderr=subprocess.DEVNULL)
    try:
        end=time.monotonic()+25
        while server.result is None and time.monotonic()<end and proc.poll() is None:
            server.handle_request()
        print(server.result)
        if server.result!=b'OK':
            raise SystemExit(1)
    finally:
        proc.terminate()
        proc.wait()
