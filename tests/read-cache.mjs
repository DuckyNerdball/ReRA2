import assert from 'node:assert/strict'
import {Files} from '../web/files.mjs'
let gets=0
const data=Uint8Array.from({length:80000},(_,i)=>i%251)
const store={async get(){ gets++ }}
const fs=new Files('ra2',[['map.mix',new Blob([data])],['ra2.ini',new Blob([data])]],store)
const file=await fs.open('map.mix')
const dst=new Uint8Array(80000)
assert.equal(file.readCached(dst,0,16),undefined)
assert.equal(file.tell(),0)
await file.read(16)
for (let n=0;n<50;n++) assert.equal(await file.size(),80000)
assert.equal(gets,1)
assert.deepEqual(file.readCached(dst,23,12000),data.slice(16,12016))
dst.fill(0)
file.seek(16)
assert.deepEqual(await file.read(100),data.slice(16,116))
file.seek(65534)
assert.equal(file.readCached(dst,0,4),undefined)
assert.equal(file.tell(),65534)
await file.read(4)
file.seek(79999)
assert.deepEqual(file.readCached(dst,0,5),data.slice(-1))
assert.equal(file.readCached(dst,0,5).length,0)
const ini=await fs.open('ra2.ini')
await ini.read(4)
assert.equal(ini.readCached(dst,0,1),undefined)
assert.equal(await ini.size(),80000)
assert(gets>=4)

import {sessionFiles} from '../web/files.mjs'
const overlay=new Map([['ra2/old.mpr',new Blob(['custom'])],['yuri/old.mpr',new Blob(['other'])]])
let scans=0,probes=0
const backend={
  keys(){scans++;return [...overlay.keys()]},
  get(k){probes++;return overlay.get(k)},
  put(k,f){overlay.set(k,f)},
  remove(k){overlay.delete(k)}
}
const mounted=await sessionFiles(backend,'ra2')
const instance=new Files('ra2',[['map.mix',new Blob(['archive'])]],mounted)
for(let i=0;i<20;i++) {
  assert.deepEqual(await instance.find('*.mix'),['map.mix'])
  assert.equal(await (await instance.open('map.mix')).size(),7)
}
assert.equal(scans,1)
assert.equal(probes,0)
assert.equal(await (await instance.open('old.mpr')).size(),6)
overlay.set('ra2/new.mpr',new Blob(['added']))
assert.deepEqual(await instance.find('*.mpr'),['old.mpr'])
assert.deepEqual((await sessionFiles(backend,'ra2')).keys(),['ra2/old.mpr','ra2/new.mpr'])
await instance.open('state.ini','w')
assert.deepEqual(await instance.find('*.ini'),['state.ini'])
await mounted.remove('ra2/state.ini')
assert.deepEqual(await instance.find('*.ini'),[])
