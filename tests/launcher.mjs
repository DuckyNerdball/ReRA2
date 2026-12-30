import assert from 'node:assert/strict'
import {mkdtemp,rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {localStore} from '../tools/local-store.mjs'
import {rangeIndex} from '../tools/range-index.mjs'
import {Files,preferences} from '../web/files.mjs'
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
  // Optional opening archive, independent of the required game files.
  const {mounts:optional}=await rangeIndex([['movies01.mix',new Blob(['clip'])]])
  const folders=new Installations({ra2:{...index.ra2,optional}})
  await folders.select('ra2',dir([...fixture,['other?.txt',null]]))
  assert.deepEqual(folders.missing('ra2'),[])
  assert.equal(folders.handle('ra2',optional[0]),undefined)
  const signal=new AbortController().signal
  for (const data of ['clip','changed']) {
    await folders.select('ra2',dir([...fixture,['movies01.mix',new Blob([data])]]))
    const mounted=folders.mount('ra2',signal,optional)
    if (data==='clip') assert.equal(await (await mounted)[0][1].text(),'clip')
    else await assert.rejects(mounted,/版本不匹配/)
  }
  // Use the already verified local snapshot at runtime, including large
  // speech reads and the last partial block. An override is a distinct file.
  for(const [id,path] of [['ra2','language.mix'],['yuri','langmd.mix'],['mental-omega','langmd.mix']]){
    const speech=[[path,new Blob([new Uint8Array(9000).fill(73)])]]
    const archive=new Installations({[id]:{required:(await rangeIndex(speech)).mounts}})
    await archive.select(id,dir(speech))
    const fs=new Files(id==='mental-omega'?'mo':id,await archive.mount(id,signal),store)
    const reader=await fs.open(path), out=new Uint8Array(8192)
    assert.equal(reader.readCached(out,0,8192).length,8192)
    assert(out.every(v=>v===73))
    out.fill(0)
    reader.seek(8000)
    assert.equal(reader.readCached(out,0,8192).length,1000)
    assert.equal(out[0],73)
    assert.equal(reader.tell(),9000)
    fs.base.set(path,new Blob(['changed']))
    assert.equal((await fs.open(path)).readCached(out,0,3),undefined)
  }
  const controller = new AbortController()
  const oldFetch = globalThis.fetch
  try {
    for(const id of ['ra2','yuri']){
      const config={profile:id,wasm:id+'.wasm',menu:{blockSize:1,objects:{},mounts:[]},
        campaignModules:{'all01t.map':'obsolete.wasm'}}
      for(const campaign of [undefined,{kind:'new',game:id,mission:'all01t.map'},{kind:'load',game:id}]){
        const seen=[]
        globalThis.fetch=async path=>{
          if(path==='config')return Response.json(config)
          seen.push(path)
          throw Error('stop at Wasm request')
        }
        await assert.rejects(launch({id,index:{[id]:{config:'config'}},store,campaign,
          signal:controller.signal,run:()=>assert.fail('unexpected launch')}),/stop at Wasm request/)
        assert.deepEqual(seen,[config.wasm])
      }
    }
    globalThis.fetch = async ()=>{controller.abort();return Response.json({profile:'ra2'})}
    await assert.rejects(launch({id:'ra2',index,store,signal:controller.signal,
      run:()=>assert.fail('stale session')}),{name:'AbortError'})
  } finally { globalThis.fetch = oldFetch }
  console.log('D1 directory and preferences OK')
} finally { await rm(tmp,{recursive:true,force:true}) }
