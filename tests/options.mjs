import {bindMedia} from '../web/media.mjs'
import assert from 'node:assert/strict'
import {engineIni,prepareEngine,themeRead,keyMap} from '../web/options.mjs'
import {defaults} from '../web/launcher.mjs'
import {Files} from '../web/files.mjs'

const bytes=Buffer.from('[Options]\r\nGameSpeed=3\r\nName=\x81\x89\r\n[LAN]\r\nGameSpeed=0\r\n','latin1')
assert.equal(defaults.speed,4)
assert.match(Buffer.from(engineIni(bytes,defaults)).toString('latin1'),/GameSpeed=2\r\n/)
const settings={...defaults,speed:5,scroll:0,resolution:'1280x720'}
const modified=engineIni(bytes,settings)
const text=Buffer.from(modified).toString('latin1')
assert.match(text,/GameSpeed=1\r\nName=\x81\x89\r\nScrollRate=6/)
assert.match(text,/\[LAN\]\r\nGameSpeed=0/)
assert.match(text,/\[skirmish\]\r\nGameSpeed=1/)
assert.match(text,/ScreenWidth=1280\r\nScreenHeight=720/)
assert.deepEqual(engineIni(modified,settings),modified)
const store=new Map()
store.put=store.set
for(const id of ['ra2','yuri','mo']) {
  const ini=id==='ra2'?'ra2.ini':'ra2md.ini'
  const files=new Files(id,[[ini,new Blob([bytes])]],store)
  await prepareEngine(files,settings,new AbortController().signal)
  assert.deepEqual(await (await files.open(ini)).read(4096),modified)
  assert.deepEqual(Buffer.from(await files.base.get(ini).arrayBuffer()),bytes)
}
const map=keyMap({...defaults.keys,stop:'X',guard:'S'})
assert.equal([88,83,71].map(k=>String.fromCharCode(map.get(k))).join(''),'SGX')
const file={},thread={}
themeRead(file,Buffer.from('RIFF....WAVE'),thread)
themeRead(file,new Uint8Array(88200),thread)
assert.equal(thread.themePending,true)
thread.themePending=false
themeRead(file,new Uint8Array(352800),thread)
assert.equal(thread.themePending,false)
console.log('D1 INI, key assignments and theme stream OK')

const page=new EventTarget(),gains=[]
page.document=Object.assign(new EventTarget(),{hasFocus:()=>true})
const session={}
const node=()=>({connect:n=>n,gain:{},pan:{},playbackRate:{},start(){},stop(){}})
const close=bindMedia(session,{
  createBuffer:()=>({getChannelData:()=>new Float32Array(1),sampleRate:22050}),
  createBufferSource:node,createStereoPanner:node,
  createGain(){const n=node();gains.push(n.gain);return n},
  resume(){},close(){}
},page)
session.setVolumes({music:0,effects:50})
for(const music of [true,false]) {
  session.audio(Number(music),'play',{music,rate:22050,originalRate:22050,channels:1,
    bits:16,stride:2,pos:0,volume:-2000,pan:0},new Uint8Array(2))
}
assert.deepEqual(gains.map(g=>g.value),[0,.05])
session.setVolumes({music:100,effects:0})
assert.deepEqual(gains.map(g=>g.value),[.1,0])
await close()
console.log('D1 live gain and independent mute OK')

for(const [id,archive,csf] of [['ra2','language.mix','ra2.csf'],['yuri','langmd.mix','ra2md.csf']]) {
  const entries=[[archive,new Blob(['mix'])],[csf,new Blob(['loose'])]]
  for (const language of ['en','zh-CN','en']) {
    const files=new Files(id,entries,store)
    await prepareEngine(files,{...settings,language},new AbortController().signal)
    assert.equal(files.base.has(csf),language==='en')
    assert(files.base.has(archive))
  }
}

const {validate}=await import('../web/launcher.mjs')
const {translate}=await import('../web/hotkeys.mjs')
const legacy={stop:'X',guard:'G',deploy:'D',selectType:'T',home:'H'}
const migrated=validate({keys:legacy}).keys
assert.equal(migrated.scatter,'S')
assert.equal(migrated.stop,'X')
assert.throws(()=>validate({keys:{...legacy,stop:'G'}}))
const teamMap=keyMap({...migrated,teamCreate0:'Ctrl+2',teamCreate1:'Ctrl+1'})
assert.equal(translate(teamMap,{keyCode:50,ctrlKey:true}),49)
assert.equal(translate(teamMap,{keyCode:50}),undefined)
assert.equal(translate(teamMap,{keyCode:88}),83)
assert.equal(translate(teamMap,{keyCode:88,altKey:true}),undefined)
