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

// Wrap a full outgoing ring repeatedly while the guest copies one event
// at a time. Check all IDs, including the still-live head of each refill.
{
  const q=0xa32338,mem=new Uint8Array(q+16000),v=new DataView(mem.buffer)
  const get=p=>v.getUint32(p,true),put=(p,n)=>v.setUint32(p,n,true)
  const queue=missionQueue('ra2',{get,put,mem},0)
  const orders=Array.from({length:10000},(_,i)=>({op:'move',unit:i+1,target:123004}))
  queue.apply(7,orders.splice(0,128))
  assert.throws(()=>queue.refill(7,orders.slice(0,1)))
  for(let id=1;id<=10000;id++){
    const head=get(q+4),p=q+12+111*head
    if(get(q)===1 && orders.length){
      assert.throws(()=>queue.refill(8,orders.slice(0,1)))
      if(orders.length>=128)assert.throws(()=>queue.refill(7,orders.slice(0,128)))
      queue.refill(7,orders.splice(0,127))
    }
    assert.equal(get(p+7),id)
    assert.equal(get(p+3),7)
    put(q+4,(head+1)%128)
    put(q,get(q)-1)
  }
  assert.equal(get(q),0)
  assert.equal(get(q+8),get(q+4))
}
console.log('Mission rings: typed orders, ownership, slot wrap, validation and padding, 10,000-event refill OK')
