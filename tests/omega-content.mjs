// Local read-only integration check. No game programs are executed.
import assert from 'node:assert/strict'
import {openAsBlob} from 'node:fs'
import {readFile,readdir} from 'node:fs/promises'
import {join} from 'node:path'
import {homedir} from 'node:os'
import {omegaContent} from '../web/omega-content.mjs'

const [base=join(homedir(),'Downloads/MentalOmega330Mod'),patch=join(homedir(),'Downloads/MentalOmega336Patch'),
  fixture='build/drag-yuri']=process.argv.slice(2).filter(v=>v!=='--all-maps')
function directory(root){
  return {kind:'directory',async *values(){
    for(const item of await readdir(root,{withFileTypes:true})){
      const path=join(root,item.name)
      if(item.isDirectory())yield {...directory(path),name:item.name}
      if(item.isFile())yield {kind:'file',name:item.name,getFile:()=>openAsBlob(path)}
    }
  }}
}
const assets=await openAsBlob(join(fixture,'assets.bin'))
const {entries}=JSON.parse(await readFile(join(fixture,'mount.json')))
const yuri=['language.mix','langmd.mix','ra2.mix','ra2md.mix','multimd.mix'].map(name=>{
  const [[start,end]]=entries[name]
  return [name,assets.slice(start,end)]
})
const input={base:directory(base),patch:directory(patch),yuri}
const controller=new AbortController()
const content=await omegaContent({...input,signal:controller.signal})
const {missions,modes,maps,prepare}=content
assert.equal(missions.length,97)
assert.equal(maps.length,766)
assert.equal(modes.length,25)
const db=new Map([['yuri/slot.sav',new Blob(['yuri'])],['mo/spawn.ini',new Blob(['stale'])]])
const store={keys:()=>[...db.keys()],put:(k,v)=>db.set(k,v),get:k=>db.get(k)}
for(const m of missions){
  const {files,campaign,scenario}=await prepare({kind:'new',mission:m.id,difficulty:2},store)
  assert.equal(scenario,m.id.toLowerCase()+'.map')
  assert.equal(campaign.mission,scenario)
  assert.equal(campaign.side,m.side)
  assert.equal(campaign.game,'mental-omega')
  const battle=await files.base.get('battlemd.ini').text()
  assert.ok(battle.includes('Scenario='+scenario.toUpperCase()))
  assert.ok(!files.base.has('spawnmap.ini'))
  const spawn=await files.open('spawn.ini')
  assert.match(new TextDecoder().decode(await spawn.read(4096)),/DifficultyModeHuman=2\r\nDifficultyModeComputer=0\r\nGameSpeed=2/)
}
const {files}=await prepare({kind:'new',mission:'AREDDAWN'},store)
assert.equal(files.base.get('expandmo97.mix').size,301654753)
assert.equal(files.base.get('expandmo95.mix').size,326735460)
assert.equal(files.base.get('ra2md.mix'),yuri[3][1])
assert.ok(!files.base.has('multimd.mix') && ![...files.base.keys()].some(k=>/\.(dll|exe)$/.test(k)))
assert.deepEqual(await files.find('*.sav'),[])
await files.commitSave('slot.sav',new TextEncoder().encode('mo'))
assert.equal(await db.get('mo/slot.sav').text(),'mo')
assert.equal(await db.get('yuri/slot.sav').text(),'yuri')
await assert.rejects(files.open('spawn.ini','w'),/read only/)
await assert.rejects(prepare({kind:'new',mission:'all01umd.map'},store),/Unknown/)
const map=maps.findIndex(m=>m.path.endsWith('/actionreaction.map'))
assert.ok(map>=0)
const choice={kind:'skirmish',map,mode:'Standard'}
const battle=await prepare(choice,store)
assert.equal(battle.scenario,'mapsmo/standard/actionreaction.map')
const data=await battle.files.base.get('spawnmap.ini').text()
assert.match(data,/\[IsoMapPack5\]/i)
assert.match(data,/TeamRetaliate=no/i)
const settings=await battle.files.base.get('spawn.ini').text()
assert.match(settings,/NavalCombat=Yes/)
assert.match(settings,/Credits=10000/)
assert.match(settings,/AIPlayers=1/)
await assert.rejects(prepare({...choice,mode:'No Rush'},store),/Multiplayer/)
await assert.rejects(prepare({...choice,mode:'Fortress'},store),/Unsupported/)
await assert.rejects(prepare({...choice,players:[{country:0,color:4},{country:1,color:4,ai:1}]},store),/Duplicate/)
let prepared=0
for(const mode of modes){
  const map=maps.findIndex(m=>m.modes.includes(mode))
  const request={kind:'skirmish',map,mode}
  if(mode==='No Rush'||mode.startsWith('Co-Op ')||mode.startsWith('Challenge ')){
    await assert.rejects(prepare(request,store),/Multiplayer|Scripted/)
    continue
  }
  if(mode==='Tournament 2v2')request.players=Array.from({length:4},(_,i)=>({country:i,color:i,ai:1}))
  const result=await prepare(request,store)
  assert.ok(result.files.base.get('spawnmap.ini').size)
  prepared++
}
assert.equal(prepared,18)
if(process.argv.includes('--all-maps')){
  let built=0
  for(const [map,row] of maps.entries()){
    const mode=row.modes[0]
    if(mode.startsWith('Co-Op ')||mode.startsWith('Challenge '))continue
    const result=await prepare({kind:'skirmish',map,mode},store)
    assert.ok(result.files.base.get('spawnmap.ini').size,row.path)
    built++
  }
  assert.equal(built,708)
  console.log(built,'single-player maps merged')
}
await assert.rejects(omegaContent({...input,yuri:yuri.slice(1)}),/language.mix/)
controller.abort()
await assert.rejects(prepare(choice,store),{name:'AbortError'})
console.log(missions.length,'mission configs,',maps.length,'map paths,',prepared,'single-player modes and save isolation OK')
