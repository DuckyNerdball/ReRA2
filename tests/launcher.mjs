import assert from 'node:assert/strict'
import {mkdtemp,rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {localStore} from '../tools/local-store.mjs'
import {rangeIndex} from '../tools/range-index.mjs'
import {preferences} from '../web/files.mjs'
import {Installations,runtimeOptions,validate,defaults,launch} from '../web/launcher.mjs'

const tmp = await mkdtemp(join(tmpdir(),'launcher-'))
try {
  const store = await localStore(tmp)
  await preferences(store,{...defaults,music:0,resolution:'1920x1080'})
  const saved = await preferences(await localStore(tmp))
  assert.equal(saved.music,0)
  const {settings,warning} = runtimeOptions(saved,{supported:['800x600'],roomSpeed:0})
  assert.ok(warning)
  assert.equal(settings.speed,0)
  assert.equal(settings.resolution,'800x600')
  assert.deepEqual(saved,await preferences(store))
  assert.throws(()=>validate({keys:{...defaults.keys,stop:'G'}}))

  const fixture = ['common.mix','yuri.mix','mo.mix'].map(name=>[name,new Blob([name])])
  const {mounts} = await rangeIndex(fixture)
  const index = {ra2:{required:mounts.slice(0,1)},yuri:{required:mounts.slice(0,2)},
    'mental-omega':{required:mounts.map((m,i)=>({...m,base:i<2}))}}
  const dir = entries=>entries.map(([name,file])=>({kind:'file',name:name.toUpperCase(),getFile:async()=>file}))
  for (const split of [true,false]) {
    const local = new Installations(index)
    await local.select('mental-omega',dir(split?fixture.slice(2):fixture))
    if (split) assert.deepEqual(local.missing('mental-omega'),['common.mix','yuri.mix'])
    const signal = new AbortController().signal
    if (!split) assert.equal((await local.mount('mental-omega',signal)).length,3)
    await local.select('yuri',dir(fixture.slice(0,2)))
    for (const [id,{required}] of Object.entries(index)) {
      assert.deepEqual(local.missing(id),[])
      assert.deepEqual((await local.mount(id,signal)).map(([name])=>name),required.map(f=>f.path))
    }
    await local.select('ra2',dir([['common.mix',new Blob(['wrong'])]]))
    await assert.rejects(local.mount('ra2',signal),/版本不匹配/)
    assert.equal((await local.mount('yuri',signal)).length,2)
    await local.select('ra2',[{kind:'file',name:'common.mix',getFile:async()=>{throw Error()}}])
    await assert.rejects(local.mount('ra2',signal),/重新选择/)
  }
  const controller = new AbortController()
  const oldFetch = globalThis.fetch
  try {
    globalThis.fetch = async ()=>{controller.abort();return Response.json({profile:'ra2'})}
    await assert.rejects(launch({id:'ra2',index,store,signal:controller.signal,
      run:()=>assert.fail('stale session')}),{name:'AbortError'})
  } finally { globalThis.fetch = oldFetch }
  console.log('D1 directory and preferences OK')
} finally { await rm(tmp,{recursive:true,force:true}) }

const {campaignModule}=await import('../web/launcher.mjs')
const config={profile:'ra2',wasm:'base',campaignModules:{'sov01t.map':'army','all01t.map':'intro'}}
const load={kind:'load',game:'ra2',save:'sov01t.sav'}
const library=(mission,mode='campaign')=>({async read(name){
  assert.equal(name,load.save)
  return {meta:{mode,mission}}
}})
assert.equal(await campaignModule(config,load,library('sov01t.map')),'base')
config.resumeMissions=['sov01t.map']
assert.equal(await campaignModule(config,load,library('sov01t.map')),'army')
assert.equal(await campaignModule(config,load,library('sov01t.map','skirmish')),'base')
assert.equal(await campaignModule(config,load,library('all01t.map')),'base')
assert.equal(await campaignModule(config,{...load,game:'yuri'},library('sov01t.map')),'base')
assert.equal(await campaignModule(config,{game:'ra2',kind:'new',mission:'all01t.map'}),'intro')
await assert.rejects(campaignModule(config,load,{read(){throw Error('bad save')}}),/bad save/)
