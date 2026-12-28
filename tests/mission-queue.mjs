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
    mem[event+offset]^=offset===29?2:1
    assert.throws(()=>consumer.take(7))
    mem[event+offset]^=offset===29?2:1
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

for(const game of ['ra2','yuri']){
  const yr=game==='yuri',q=yr?0xa802c8:0xa32338,types=yr?0xa83c68:0xa35cd8
  const mem=new Uint8Array(0xb00000),v=new DataView(mem.buffer)
  const get=p=>v.getUint32(p,true),put=(p,n)=>v.setUint32(p,n,true)
  put(types+4,1024)
  put(types+16,4)
  put(1024,2048)
  put(1036,3072)
  for(const p of [2048,3072])put(p,yr?0x7e4570:0x79d1f8)
  const queue=missionQueue(game,{get,put,mem},1)
  const orders=[{op:'build',building:0},{op:'hold',building:0},{op:'cancel',building:0},
    {op:'build',building:3},{op:'place',building:3,x:131,y:77}]
  for(const invalid of [{building:4},{building:1},{x:512},{y:-1}]){
    assert.throws(()=>queue.apply(5,[orders[0],{...orders.at(-1),...invalid}]))
    assert.equal(get(q),0)
    assert.equal(get(q+12),0)
  }
  const producer=missionQueue(game,{get,put,mem},1)
  producer.apply(5,orders)
  for(const [i,type] of [14,15,16,14,11].entries()){
    const p=q+12+111*i
    assert.equal(mem[p],type)
    assert.equal(get(p+7),type===11?6:7)
    assert.equal(get(p+11),orders[i].building)
    if(type===11)assert.equal(get(p+19),77*65536+131)
    mem.fill(255,p+23,p+111)
  }
  for(const offset of [2,7,15]){
    mem[q+12+offset]^=1
    assert.throws(()=>queue.take(5))
    assert.equal(get(q),orders.length)
    mem[q+12+offset]^=1
  }
  assert.deepEqual(queue.take(5),orders)
  assert.equal(get(q),0)
}

// A group hotkey pushes one record per selected unit. The engine copies
// each record before calling timeGetTime and only commits it after returning.
// Simulate the intervening poll, including the jump from slot 127 to slot 0.
for(const game of ['ra2','yuri']){
  const q=game==='ra2'?0xa32338:0xa802c8
  const mem=new Uint8Array(q+16000),view=new DataView(mem.buffer)
  const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true)
  put(q+4,127)
  put(q+8,127)
  const ring=missionQueue(game,{get,put,mem},1)
  const expected=[],captured=[]
  for(const op of ['deployUnit','move','stop']){
    for(let unit=1;unit<=5;unit++){
      const p=q+12+111*get(q+8)
      mem.fill(0,p,p+111)
      mem[p]=op==='deployUnit'?9:op==='move'?4:6
      mem[p+2]=1
      put(p+3,11)
      put(p+7,unit)
      mem[p+11]=52
      if(op==='move'){
        mem[p+12]=2
        put(p+19,81020+unit)
        mem[p+23]=11
      }
      expected.push(op==='deployUnit'?{op,unit}:{op,unit,target:op==='stop'?0:81020+unit})
      captured.push(...ring.take(11)??[])
      const tail=get(q+8)
      put(q+12+128*111+4*tail,123)
      put(q+8,(tail+1)%128)
      put(q,get(q)+1)
    }
  }
  captured.push(...ring.take(11))
  assert.deepEqual(captured,expected)
  assert.equal(get(q),0)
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
