import assert from 'node:assert/strict'
import {missionQueue} from '../web/mission-queue.mjs'

for (const game of ['ra2','yuri']) {
  const q=game==='ra2'?0xa32338:0xa802c8
  const mem=new Uint8Array(q+16000),view=new DataView(mem.buffer)
  const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true)
  const orders=[{op:'move',unit:1,target:81020},{op:'deploy',unit:2,target:0}]
  put(q+4,127)
  put(q+8,127)
  const producer=missionQueue(game,{get,put,mem},2)
  const consumer=missionQueue(game,{get,put,mem},2)
  for(const bad of [{op:'stop'},{unit:0},{target:51999},{target:999000}])
    assert.throws(()=>producer.apply(1,[orders[0],{...orders[0],...bad}]))
  assert.equal(get(q),0)
  producer.apply(7,orders)
  assert.equal(get(q+8),1)
  assert.equal(producer.take(7),undefined)
  assert.throws(()=>consumer.take(8))
  const event=q+12
  for(const offset of [2,11,18,23,28,29]){
    mem[event+offset]^=1
    assert.throws(()=>consumer.take(7))
    mem[event+offset]^=1
  }
  assert.equal(get(q),2)
  mem[event+13]=255
  mem[event+1]=135
  mem.fill(233,event+30,event+111)
  assert.deepEqual(consumer.take(7),orders)
  assert.equal(get(q),0)
  assert.equal(get(q+8),127)
  consumer.apply(8,orders)
  assert.equal(get(event+3),8)
  assert(mem.slice(event+30,event+111).every(b=>!b))
}
console.log('Mission rings: typed orders, ownership, slot wrap, validation and padding OK')
