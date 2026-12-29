import assert from 'node:assert/strict'
import {compound,parseCompound} from '../web/compound.mjs'

const streams=new Map()
for(const size of [0,1,64,65,498,598,4001,4096,4097,760586]){
  const data=Uint8Array.from({length:size},(_,i)=>i%251)
  streams.set('name'+size,{data,size})
}
const properties=new Map([[2,{type:31,data:'Sample 存档'}],[13,{type:64,data:new Uint8Array(8)}]])
const bytes=compound({streams,properties:{fmt:new Uint8Array(16),properties}})
const root=parseCompound(bytes)
assert.deepEqual(root.streams,streams)
for(const [id,value] of properties)assert.deepEqual(root.properties.properties.get(id),value)
const bad=bytes.slice(),view=new DataView(bad.buffer)
const firstFat=view.getUint32(76,true)
view.setUint32(512*(firstFat+1),0,true)
assert.throws(()=>parseCompound(bad),/bad chain/)
assert.throws(()=>parseCompound(bytes.subarray(0,1000)))

// One directory sector in addition to CONTENTS. At 236*127 sectors,
// allocating the first DIFAT sector itself forces a second one.
for(const [sectors,count,extra] of [[109*127-1,109,0],[109*127,110,1],[236*127-1,237,2]]){
  const data=new Uint8Array(sectors*512)
  for(let i=0;i<data.length;i++)data[i]=i%251
  const streams=new Map([['CONTENTS',{data,size:data.length}]])
  const file=compound({streams}),d=new DataView(file.buffer)
  const u=p=>d.getUint32(p,true)
  assert.equal(u(44),count)
  assert.equal(u(72),extra)
  assert.deepEqual(parseCompound(file).streams,streams)
  if(!extra)continue
  const first=512*(u(68)+1)
  assert.equal(u(first),u(76)+109)
  const last=extra===1?first:512*(u(first+508)+1)
  assert.equal(u(last),u(76)+count-1)
  assert.equal(u(last+4),0xffffffff)
  assert.equal(u(last+508),0xfffffffe)
  function corrupt(p,value,error){
    const old=u(p)
    d.setUint32(p,value,true)
    assert.throws(()=>parseCompound(file),error)
    d.setUint32(p,old,true)
  }
  corrupt(72,extra-1,/bad DIFAT size/)
  corrupt(first+508,u(68),/bad DIFAT chain/)
  corrupt(first,u(76),/duplicate FAT sector/)
  corrupt(first,0xfffffffe,/bad sector/)
  corrupt(512*(u(76)+1)+4*u(68),0xffffffff,/bad FAT marker/)
}
