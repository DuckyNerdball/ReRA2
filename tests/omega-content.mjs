// Local read-only integration check. No game programs are executed.
import assert from 'node:assert/strict'
import {openAsBlob} from 'node:fs'
import {readFile} from 'node:fs/promises'
import {join} from 'node:path'
import {homedir} from 'node:os'
import {importMaps,listMaps} from '../web/maps.mjs'
import {generate} from '../web/random-map.mjs'
import {omegaContent,archiveReader} from '../web/omega-content.mjs'
import {omegaWorkingSet} from '../web/omega-runtime.mjs'

// Hints must fit the reader's upper bound and never cross block layouts.
{
  const block=262144
  assert.deepEqual(omegaWorkingSet(65536).ranges,[])
  let total=0
  const ends=new Map()
  for(const [digest,offset,size] of omegaWorkingSet(block).ranges){
    assert.match(digest,/^[a-f0-9]{64}$/)
    assert.ok(offset>=(ends.get(digest)??0))
    assert.ok(offset%block===0 && size>0 && size%block===0)
    total+=size
    ends.set(digest,offset+size)
  }
  assert.ok(total>0 && total<=64*1024*1024)
}

// A repeated range, including reads spanning two pages, must stay immutable.
{
  const abort=new AbortController(), pageSize=128*1024
  const data=Uint8Array.from({length:pageSize*3+53},(_,i)=>i%251)
  let reads=0
  class Archive extends Blob {
    slice(...args){ reads++; return super.slice(...args) }
  }
  const file=archiveReader(abort.signal)('a.mix',new Archive([data]))
  const start=pageSize-1,stop=pageSize+32
  const read=async(a,b)=>new Uint8Array(await file.slice(a,b).arrayBuffer())
  const [left,right]=await Promise.all([read(start,stop),read(start,stop)])
  left.fill(0)
  assert.deepEqual(right,data.slice(start,stop))
  assert.deepEqual(await read(start,stop),right)
  assert.equal(reads,2)
  assert.deepEqual(await read(data.length-1,data.length+100),data.slice(-1))
  assert.deepEqual(await read(data.length+100,data.length+110),new Uint8Array())
  assert.deepEqual(await read(0,data.length),data)
  abort.abort()
  await assert.rejects(read(start,stop),{name:'AbortError'})
}

const [base=join(homedir(),'Downloads/MentalOmega330Mod'),patch=join(homedir(),'Downloads/MentalOmega336Patch'),
  fixture='build/drag-yuri']=process.argv.slice(2).filter(v=>v!=='--all-maps')
import {directory} from './omega-directory.mjs'
const assets=await openAsBlob(join(fixture,'assets.bin'))
const {entries}=JSON.parse(await readFile(join(fixture,'mount.json')))
const yuri=['ra2.tlb','blowfish.tlb','language.mix','langmd.mix','ra2.mix','ra2md.mix','multimd.mix'].map(name=>{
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
assert.equal(files.base.get('ra2md.mix'),new Map(yuri).get('ra2md.mix'))
assert.ok(files.base.get('multimd.mix')===files.base.get('multimo.mix') && ![...files.base.keys()].some(k=>/\.(dll|exe)$/.test(k)))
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
const terrain=generate({size:68,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:3,seed:314})
await importMaps(store,'mo',[new File([terrain.text],'local.map')])
const [custom]=await listMaps(store,'mo')
const local={kind:'skirmish',custom}
const match=await prepare(local,store)
assert.equal(match.scenario,'local.map')
assert.match(await match.files.base.get('spawnmap.ini').text(),/Name=Frontier 314/)
await assert.rejects(prepare({...local,online:true},store),/verified Standard/)
await assert.rejects(prepare({...local,mode:'Fortress'},store),/verified Standard/)
await assert.rejects(prepare({...local,players:Array(4).fill({})},store),/player count/)
db.set('mo/local.map',new Blob([terrain.text+';replacement']))
await assert.rejects(prepare(local,store),/更改/)
db.delete('mo/local.map')
await assert.rejects(prepare(local,store),/更改/)
await assert.rejects(prepare({...choice,mode:'No Rush'},store),/Multiplayer/)
await assert.rejects(prepare({...choice,mode:'Fortress'},store),/Unsupported/)
await assert.rejects(prepare({...choice,players:[{country:0,color:4},{country:1,color:4,ai:1}]},store),/Duplicate/)
let prepared=0
for(const mode of modes){
  const map=maps.findIndex(m=>m.modes.includes(mode))
  const request={kind:'skirmish',map,mode}
  if(mode==='No Rush'||mode.startsWith('Co-Op ')){
    await assert.rejects(prepare(request,store),/Multiplayer/)
    request.online=true
  }
  if(mode.startsWith('Challenge '))request.players=[{country:0,color:6}]
  if(mode==='Tournament 2v2')request.players=Array.from({length:4},(_,i)=>({country:i,color:i,ai:1}))
  const result=await prepare(request,store)
  assert.ok(result.files.base.get('spawnmap.ini').size)
  if(mode.startsWith('Challenge ') || mode.startsWith('Co-Op ')){
    const {players}=result.campaign
    assert.ok(players.length>=3 && players.at(-1).team===1 && players[0].team===0)
  }
  prepared++
}
assert.equal(prepared,25)
if(process.argv.includes('--all-maps')){
  let built=0
  for(const [map,row] of maps.entries()){
    const mode=row.modes[0]
    const result=await prepare({kind:'skirmish',map,mode,online:mode.startsWith('Co-Op ')},store)
    assert.ok(result.files.base.get('spawnmap.ini').size,row.path)
    built++
  }
  assert.equal(built,766)
  console.log(built,'maps merged')
}
await assert.rejects(omegaContent({...input,yuri:yuri.filter(([name])=>name!=='language.mix')}),/language.mix/)
controller.abort()
await assert.rejects(prepare(choice,store),{name:'AbortError'})
console.log(missions.length,'mission configs,',maps.length,'map paths,',prepared,'mode configurations and save isolation OK')
