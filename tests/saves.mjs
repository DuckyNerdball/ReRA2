import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {mkdtemp,rm,readFile} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {Files} from '../web/files.mjs'
import {storage} from '../web/storage.mjs'
import {compound,parseCompound} from '../web/compound.mjs'
import {Saves,preview,migrateSaves} from '../web/saves.mjs'
import {campaignRequest,installCampaign} from '../web/campaign.mjs'
import {localStore} from '../tools/local-store.mjs'

function sample(type,description,engine=1) {
  const streams=new Map()
  function set(name,data) { streams.set(name,{data,size:data.length}) }
  set('GameType',Uint8Array.of(type,0,0,0))
  set('Scenario Number',Uint8Array.of(1,0,0,0))
  const version=new Uint8Array(4)
  new DataView(version.buffer).setUint32(0,engine,true)
  set('Internal Version',version)
  set('CONTENTS',new Uint8Array(8192).fill(type+1))
  if (description) set('Scenario Description',Buffer.from(description,'utf16le'))
  return compound({streams})
}

async function migration(store,game) {
  const engine=game==='ra2'?166092:178328
  function manifest(release,program='b'.repeat(64),content='c'.repeat(64)) {
    const build=createHash('sha256').update([game,release,program,content].join('/')).digest('hex')
    return {release,config:'./profiles/'+game+'/'+program+'/config.json',saves:{engine,content,build}}
  }
  const before=manifest('base'),after=manifest('release-2')
  const prior=new Saves(store,game,before),next=new Saves(store,game,after)
  const slot='all02s.sav',campaign=sample(0,'Campaign',engine),skirmish=sample(3,'LAN',engine)
  const map={path:game==='ra2'?'custom.mpr':'custom.yrm',
    sha256:createHash('sha256').update('custom').digest('hex')}
  const asset=game+'/'+map.path
  await store.put(asset,new Blob(['custom']))
  await prior.commit(slot,campaign)
  await prior.commit('custom.sav',skirmish,map)
  await prior.commit('existing.sav',campaign)
  await next.commit('existing.sav',skirmish,map)
  const original=await prior.read(slot)
  const existing=await next.read('existing.sav')
  // An incompatible manifest must not touch storage. Normal import stays strict.
  await assert.rejects(next.import(original.file),/版本/)
  const invalid=[
    before,undefined,{...after,release:'unbound'},
    {...after,config:after.config.replace('/'+game+'/',game==='ra2'?'/yuri/':'/ra2/')},
    {...after,config:'../'+after.config},manifest('../unsafe'),
    manifest('release-2','d'.repeat(64)),manifest('release-2',undefined,'d'.repeat(64)),
    ...[{engine:engine+1},{engine:undefined},{build:'a'.repeat(64)},{mod:'other'}].map(
      fields=>({...after,saves:{...after.saves,...fields}}))
  ]
  for (const bad of invalid) {
    assert.equal((await migrateSaves({},game,before,bad)).compatible,false)
    assert.equal((await migrateSaves({},game,bad,before)).compatible,false)
  }
  const migrate=(storage=store)=>migrateSaves(storage,game,before,after)
  const broken=async key=>{
    await store.put(key,new Blob())
    throw Error('quota')
  }
  await assert.rejects(migrate({...store,put:broken}),/quota/)
  await assert.rejects(migrate({...store,put:key=>store.put(key,new Blob())}),/无效/)
  assert.equal((await next.list()).length,1)
  await store.put(prior.prefix+'broken.sav',original.file.slice(0,-1))
  await store.remove(asset)
  const partial=await migrate()
  assert.equal(partial.compatible,true)
  assert.equal(partial.migrated,1)
  assert.equal(partial.skipped,1)
  assert.deepEqual(partial.errors.map(e=>e.name).sort(),['broken.sav','custom.sav'])
  assert.equal(await store.get(next.prefix+'custom.sav'),undefined)
  await store.put(asset,new Blob(['custom']))
  await store.remove(prior.prefix+'broken.sav')
  const concurrent=await Promise.all([migrate(),migrate()])
  assert.deepEqual(concurrent.map(r=>r.migrated).sort(),[0,1])
  assert.deepEqual(await migrate(),{compatible:true,migrated:0,skipped:3,errors:[]})
  const migrated=await next.read(slot)
  assert.deepEqual(migrated.meta,{...original.meta,...next.info})
  assert.deepEqual(await migrated.raw.arrayBuffer(),await original.raw.arrayBuffer())
  assert.deepEqual((await next.read('custom.sav')).meta.map,map)
  assert.deepEqual(await (await next.read('existing.sav')).file.arrayBuffer(),await existing.file.arrayBuffer())
  assert.deepEqual(await (await prior.read(slot)).file.arrayBuffer(),await original.file.arrayBuffer())
  await next.commit('new.sav',campaign)
  assert.deepEqual(await migrateSaves(store,game,after,before),{compatible:true,migrated:1,skipped:3,errors:[]})
  assert.deepEqual(await (await prior.read('new.sav')).raw.arrayBuffer(),await migrated.raw.arrayBuffer())
  console.log(game,'release-only migration, rejection, interrupted writes, retry and rollback OK')
}

const dir=await mkdtemp(join(tmpdir(),'rera2-saves-'))
const profile={release:'test',saves:{build:'a'.repeat(64),content:'b'.repeat(64)}}
const other={release:'test2',saves:{...profile.saves,build:'c'.repeat(64)}}
const store=await localStore(join(dir,'user'))
try {
  for (const game of ['ra2','yuri']) {
    await migration(await localStore(join(dir,'migration')),game)
    const lib=new Saves(store,game,profile)
    assert.deepEqual(await lib.list(),[])
    const files=new Files(game,[['legacy.sav',new Blob()]],store)
    files.saves=lib
    const slot='save001.sav'
    const campaign=sample(0,'测试任务'),skirmish=sample(3)
    assert.equal(preview(skirmish).title,'未知')
    assert.throws(()=>preview(campaign.slice(0,100)))
    await files.commitSave('C:\\Game\\SAVE001.SAV',campaign)
    await assert.rejects(files.open(slot,'w'))
    assert.deepEqual(await files.find('*.SAV'),[slot])
    assert.equal((await lib.list())[0].title,'测试任务')
    const {file}=await lib.read(slot)
    const empty=await localStore(join(dir,game))
    const target=new Saves(empty,game,profile)
    await assert.rejects(new Saves(empty,game==='ra2'?'yuri':'ra2',profile).import(file),/入口/)
    await assert.rejects(new Saves(empty,game,other).import(file),/版本/)
    for (const [fields,error] of [[{engine:2},/引擎/],[{mod:'test'},/Mod/],[{content:'f'.repeat(64)},/资源/]]) {
      const wrong=new Saves(empty,game,{...profile,saves:{...profile.saves,...fields}})
      await assert.rejects(wrong.import(file),error)
    }
    assert.deepEqual(await new Saves(store,game,other).list(),[])
    assert.equal(await target.import(file),slot)
    await files.commitSave(slot,skirmish)
    await store.put('blocks/fixture',new Blob(['resource']))
    for (const k of await store.keys()) if (k.startsWith('blocks/')) await store.remove(k)
    const reopened=new Saves(await localStore(join(dir,'user')),game,profile)
    assert.equal((await reopened.read(slot)).meta.mode,'skirmish')
    const broken=new Saves({...store,put:async()=>{throw Error('quota')}},game,profile)
    await assert.rejects(broken.commit(slot,campaign),/quota/)
    const obj={...parseCompound(campaign),kind:'IStorage',path:slot,refs:1}
    const state={objects:new Map([[1,obj]])}
    const guest={state,files:{saves:broken,commitSave:async()=>{
      throw new DOMException('quota','QuotaExceededError')
    }},x:{reply:hr=>hr},arg:()=>1}
    assert.equal(await storage('IStorage!9',guest),0x80030070)
    assert.equal(await storage('IStorage!2',guest),0)
    await assert.rejects(reopened.commit(slot,skirmish.slice(0,400)))
    for (const bad of [file.slice(0,-1),new Blob([file.slice(0,123),'X',file.slice(124)])])
      await assert.rejects(lib.import(bad),/校验/)
    await assert.rejects(lib.commit('../file.sav',campaign))
    assert.deepEqual(await (await files.open(slot)).read(65536),skirmish)
    assert.deepEqual((await Promise.all([lib.import(file),lib.import(file)])).sort(),['save001_2.sav','save001_3.sav'])
    const map={path:game==='ra2'?'probe.mpr':'probe.yrm',
      sha256:'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855'}
    await store.put(game+'/'+map.path,new Blob())
    await lib.commit('custom.sav',skirmish,map)
    await assert.rejects(target.import((await lib.read('custom.sav')).file),/地图/)
    const chosen='save001_2.sav'
    const events=[]
    let now=0
    const session={now:()=>now,event:n=>events.push(n)}
    await installCampaign(files,session,campaignRequest(game,{save:chosen}))
    assert.deepEqual(await files.find('*.sav'),[chosen])
    assert.deepEqual(await (await files.open(chosen)).read(65536),campaign)
    for (const [resourceId,id] of [[226,1667],[256,1673],[183,1039]]) {
      session.onDialog({resourceId,items:[{id,visible:true,x:1,y:1,w:2,h:2}]},()=>{})
      now+=2000
      session.campaignPoll()
    }
    assert.deepEqual(events,['press:1667','press:1673','press:1039'])
    assert.equal((await files.find('*.sav')).length,4)
    await target.commit(slot,skirmish)
    await lib.import((await target.read(slot)).file)
    assert.deepEqual(new Uint8Array(await (await lib.read('save001_4.sav')).raw.arrayBuffer()),skirmish)
    console.log(game,'synthetic save, overwrite, restart, import, isolation and load routing OK')
  }
  for (const path of process.argv.slice(2)) {
    const bytes=new Uint8Array(await readFile(path))
    const game={166092:'ra2',178328:'yuri'}[preview(bytes).engine]
    assert(game,'unrecognized engine version')
    const lib=new Saves(store,game,profile)
    await lib.commit('engine.sav',bytes)
    const target=new Saves(await localStore(join(dir,game)),game,profile)
    const name=await target.import((await lib.read('engine.sav')).file)
    assert.deepEqual(new Uint8Array(await (await target.read(name)).raw.arrayBuffer()),bytes)
    console.log(game,bytes.length,preview(bytes),'round trip OK')
  }
} finally { await rm(dir,{recursive:true,force:true}) }
