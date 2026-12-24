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
