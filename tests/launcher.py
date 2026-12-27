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
  index:{ra2:{config:'ra2',release:1},yuri:{config:'yuri',release:1},
    'mental-omega':{inspection:{version:'3.3.6',verified:1445,sizeOnly:4}}},
  store:await browserStore(),
  run(session) {
    sessions.push(session)
    session.container.addEventListener('settings',e=>session.current=e.detail)
  }
}
const saves={build:'a'.repeat(64),content:'b'.repeat(64)}
window.reRA2.index.ra2.saves=saves
window.reRA2.index.ra2.campaign=['all02s.map','sov02smd.map']
const lists=[]
window.fetch=async (url,options)=>{
  if(url instanceof URL && url.pathname.startsWith('/online/')){
    return new Promise(resolve=>lists.push({url,signal:options.signal,resolve}))
  }
  if(url.endsWith('/lan/v1'))return Response.json({rooms:[]})
  requests.push(url)
  if(url.endsWith('.wasm'))return new Response(Uint8Array.of(0,97,115,109,1,0,0,0))
  return Response.json({profile:url,release:1,saves,wasm:url+'.wasm',supported:['800x600'],
    menu:{objects:{},mounts:[],blockSize:1024}})
}
"""
test = """
const one=s=>document.querySelector(s)
check(document.documentElement.lang==='en')
check(document.querySelectorAll('nav > button.poster').length===3 && !one('nav section:not([hidden])'))
one('nav > button[data-game=mental-omega]').click()
const mo=one('section:not([hidden])')
check(mo.textContent.includes('3.3.6') && mo.textContent.includes('Ares'))
mo.querySelector('.multiplayer').click()
check(one('.lobby[open] [data-network=internet]').disabled)
one('.lobby[open]').close()
await until(()=>!one('.lobby'))
check(mo.querySelector('.campaign').disabled && mo.querySelector('.skirmish').disabled && !mo.querySelector('.play'))
one('#back').click()
one('nav > button[data-game=yuri]').click()
one('section:not([hidden]) .skirmish').click()
const match=one('dialog.match')
const field=name=>match.querySelector('[aria-label="'+name+'"]')
const choose=(input,value)=>{input.value=value;input.dispatchEvent(new Event('change'))}
check(field('Game type').options.length===8)
match.querySelector('.customize').click()
choose(field('Game type'),9)
check(field('Battle map').options.length===26)
check(!field('Allies') && !field('Enemies'))
match.querySelector('.back').click()
choose(field('AI 2'),1)
choose(field('Team 1'),0)
choose(field('Team 2'),0)
choose(field('Team 3'),1)
check(field('Team 1').value===field('Team 2').value && field('Team 3').value!==field('Team 1').value)
choose(field('Start 1'),1)
choose(field('Start 2'),1)
check(field('Start 1').value==='-1')
match.querySelector('.customize').click()
match.querySelector('.random-map').click()
const editor=one('dialog.generator')
choose(editor.querySelector('[aria-label=Players]'),8)
editor.querySelector('.start-battle').click()
check(field('Game type').value==='1' && match.querySelector('canvas'))
check(field('Team 1').value==='0' && field('Team 2').value==='0' && field('Team 3').value==='1')
for(let i=3;i<=6;i++)choose(field('AI '+i),1)
check(match.querySelectorAll('.roster .player:not(.columns):not([hidden])').length===8)
check(match.querySelectorAll('.roster .player:not(.columns):not(.empty)').length===7)
check(match.scrollWidth<=match.clientWidth+1)
match.close()
one('#back').click()
one('nav > button[data-game=ra2]').click()
check(one('section:not([hidden]) .campaign').textContent==='Campaign')
check(one('section:not([hidden]) .skirmish').textContent==='Skirmish')
const multi=one('section:not([hidden]) .multiplayer')
check(multi.textContent==='Multiplayer' && !one('section:not([hidden]) .lan,section:not([hidden]) .online'))
multi.click()
const network=()=>one('.lobby [aria-selected=true]').dataset.network
await until(()=>one('.lobby .light.ok'))
check(network()==='lan' && !lists.length)
one('.lobby [data-network=lan]').dispatchEvent(new KeyboardEvent('keydown',{key:'ArrowRight',bubbles:true}))
await until(()=>lists.length===1)
check(network()==='internet' && lists[0].url.origin===location.origin)
one('.lobby [data-network=lan]').click()
check(lists[0].signal.aborted)
lists[0].resolve(new Response(null,{status:503}))
await until(()=>one('.lobby .light.ok'))
check(network()==='lan' && !one('.lobby .create'))
one('.lobby [data-network=internet]').click()
await until(()=>lists.length===2)
lists[1].resolve(new Response(null,{status:503}))
await until(()=>one('.lobby .light.error'))
check(one('.lobby .create').disabled)
one('.lobby').close()
await until(()=>!one('.lobby'))
multi.click()
await until(()=>lists.length===3)
check(network()==='internet')
one('.lobby [data-network=lan]').click()
await until(()=>one('.lobby .light.ok'))
check(lists[2].signal.aborted)
one('.lobby').close()
one('#back').click()
check(!one('nav section:not([hidden])'))
one('#options').click()
check(one('#speedValue').textContent==='4')
one('form').speed.value=5
one('form').speed.dispatchEvent(new Event('input'))
check(one('#speedValue').textContent==='5')
one('#defaults').click()
one('[data-lang=zh-CN]').click()
one('form').requestSubmit()
await until(()=>!one('dialog').open)
check(one('section[data-game=mental-omega]').textContent.includes('此版本未包含 Ares 扩展'))
one('nav > button[data-game=ra2]').click()
one('section:not([hidden]) .campaign').click()
const {launchOriginal}=await import('./home.mjs')
const form=one('form')
async function until(f){
  for(let i=0;i<100;i++){
    if(f())return
    await new Promise(resolve=>setTimeout(resolve,10))
  }
  throw Error('timeout '+one('output').textContent+one('[role=status]').textContent)
}
check(requests.join()==='yuri' && !one('nav .play, nav .offline') && !one('input[type=file]'))
const campaign=one('nav select')
check(campaign.options.length===1 && one('nav [name=difficulty]').value==='1')
campaign.value='all02s.map'
one('nav [name=difficulty]').value='2'
const savedButton=()=>[...one('nav').querySelectorAll('button')].find(b=>b.textContent==='存档管理')
await savedButton().onclick()
const empty=one('.save-console[open]')
check(empty.querySelector('.save-list').textContent.includes('暂无存档'))
check(empty.querySelector('button').disabled)
empty.close()
const tempLibrary=new Saves(window.reRA2.store,'ra2',window.reRA2.index.ra2)
const broken=tempLibrary.prefix+'broken.sav'
await window.reRA2.store.put(broken,new Blob(['invalid']))
await savedButton().onclick()
const bad=one('.save-console[open]')
check(bad.querySelector('button').disabled && bad.querySelector('.save-detail').textContent.length>0)
bad.close()
await window.reRA2.store.remove(broken)
one('nav .launch').click()
await until(()=>sessions.at(-1)?.current)
check(sessions.at(-1).campaign.difficulty===2)
check(sessions.at(-1).campaign.mission==='all02s.map')
const streams=new Map()
for (const name of ['CONTENTS','GameType','Scenario Number','Internal Version'])
  streams.set(name,{data:new Uint8Array(4),size:4})
const bytes=compound({streams})
await sessions.at(-1).files.commitSave('slot.sav',bytes)
const library=new Saves(await browserStore(),'ra2',window.reRA2.index.ra2)
const exported=(await library.read('slot.sav')).file
const transferSave=new DataTransfer()
transferSave.items.add(new File([exported],'slot.r2save'))
const button=(parent,name)=>[...parent.querySelectorAll('button')].find(b=>b.textContent===name)
button(one('nav'),'存档管理').click()
const manager=one('dialog[open]')
await until(()=>!button(manager,'读取')?.disabled && manager.querySelector('[aria-selected=true]'))
const file=manager.querySelector('input')
file.files=transferSave.files
file.dispatchEvent(new Event('change'))
await until(()=>!file.disabled && manager.querySelectorAll('section').length===2)
check((await library.read('slot_2.sav')).raw.size===bytes.length)
check(manager.querySelector('[aria-selected=true]').title.includes('slot_2.sav'))
const selected=()=>manager.querySelector('[aria-selected=true]')
selected().dispatchEvent(new KeyboardEvent('keydown',{key:'Home'}))
check(selected()===manager.querySelector('section'))
selected().dispatchEvent(new KeyboardEvent('keydown',{key:'ArrowDown'}))
check(selected()===manager.querySelectorAll('section')[1])
selected().dispatchEvent(new KeyboardEvent('keydown',{key:'Enter'}))
await until(()=>sessions.at(-1)?.campaign?.save?.endsWith('.sav'))
check(!button(one('nav'),'继续游戏'))
await savedButton().onclick()
button(one('.save-console[open]'),'读取').click()
await until(()=>sessions.length===3)
check(sessions.at(-1).campaign.save.endsWith('.sav'))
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
await until(()=>!picker.disabled && maps.querySelector('.map-files button'))
maps.querySelector('.map-files button').click()
await until(()=>maps.querySelector('canvas'))
const opfs=await browserStore()
check((await opfs.get('ra2/test.mpr')).size>0)
window.confirm=()=>true
button(maps,'删除').click()
await until(()=>!picker.disabled && !maps.querySelector('.map-files button'))
check(!(await opfs.get('ra2/test.mpr')))
maps.close()
one('#options').click()
form.music.value=0
form.resolution.value='1920x1080'
form.requestSubmit()
await until(()=>!one('dialog').open)
for(const i of [0,1,0]){
  const old=sessions.at(-1)
  const n=requests.length
  launchOriginal(['ra2','yuri'][i])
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
check(saved.music===70 && saved.language==='en')
const english=one('[data-lang=en]'),chinese=one('[data-lang=zh-CN]')
one('#options').click()
form.scroll.value='2'
english.click()
check(english.getAttribute('aria-pressed')==='true' && one('form h2').textContent==='Options')
check(form.scroll.value==='2' && one('#cancel').textContent==='Cancel')
one('#cancel').click()
one('#options').click()
check(english.getAttribute('aria-pressed')==='true' && one('#cancel').textContent==='Cancel')
one('nav select').value='all02s.map'
english.click()
form.requestSubmit()
await until(()=>document.documentElement.lang==='en' && !one('dialog').open)
check(one('#options').textContent==='Options' && one('nav select').value==='all02s.map')
check(button(one('nav'),'Saved games') && button(one('nav'),'Start mission') && button(one('nav'),'Custom maps'))
check(JSON.parse(await (await (await browserStore()).get('settings.json')).text()).language==='en')
one('#options').click()
chinese.click()
form.requestSubmit()
await until(()=>document.documentElement.lang==='zh-CN' && !one('dialog').open)
check(!button(one('nav'),'原版菜单') && button(one('nav'),'自制地图'))
one('nav .mods').click()
const modDialog=one('dialog.resource-mods')
for(const name of ['First','Second']) {
  const data=new DataTransfer()
  data.items.add(new File([JSON.stringify({name,version:'1',game:'ra2'})],'mod.json'))
  data.items.add(new File([name],'RULES.INI'))
  const input=modDialog.querySelector('input[type=file]')
  input.files=data.files
  await input.onchange()
}
check(modDialog.querySelector('.warning').textContent.includes('rules.ini'))
modDialog.querySelector('button[title="上移"]:enabled').click()
modDialog.querySelector('.apply').click()
await until(()=>!modDialog.open)
check(one('nav .mods').textContent.endsWith('2'))
launchOriginal('ra2')
await until(()=>sessions.at(-1)?.files?.modPaths?.has('rules.ini'))
check(await sessions.at(-1).files.base.get('rules.ini').text()==='First')
check(sessions.at(-1).files.saves.info.mod==='Second 1 + First 1')
await report("OK")
""".encode()
page = (web/'index.html').read_bytes().split(b'try {')[0] + b"""
import {compound} from './compound.mjs'
import {Saves} from './saves.mjs'
const post = fetch.bind(window)
const report = body=>post('/result',{method:'POST',body})
try {
""" + script + b"await home(window.reRA2)\n" + test + b"""
} catch(e) { await report(e.stack) }
</script></html>
"""
files = {'/':page, **{'/'+p.name:p.read_bytes() for p in web.glob('*.mjs')}}

files.update({'/'+p.name:p.read_bytes() for p in web.glob('*.png')})

class Handler(http.server.BaseHTTPRequestHandler):
    def do_POST(self):
        self.server.result=self.rfile.read(int(self.headers['Content-Length']))
        self.send_response(204)
        self.end_headers()

    def do_GET(self):
        if self.path not in files:
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type','text/html' if self.path=='/' else 'image/png' if self.path.endswith('.png') else 'text/javascript')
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
