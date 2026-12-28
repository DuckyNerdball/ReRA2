import assert from 'node:assert/strict'
import {missionQueue} from '../web/mission-queue.mjs'
import {command,decode,encode} from '../web/protocol.mjs'

const unit=42,point={x:131,y:77},target={id:45},destination={cell:77131}
const mission={op:'mission',unit,mission:1,target,destination,follow:null,planned:false}
for(const bad of [
  {...mission,mission:32},{...mission,unit:0},{...mission,planned:1},
  {...mission,follow:{cell:999}},{...mission,target:{id:1,cell:2}},
  {...mission,house:1},{op:'speed',speed:7},{op:'raw',bytes:[]},
  {op:'produce',kind:'infantry',index:0,naval:true},
  {op:'release',kind:'vehicle',index:-2,naval:false,...point},
  {op:'superweapon',weapon:0,x:512,y:0}
])assert.throws(()=>command(bad))

for(const game of ['ra2','yuri']){
  const yr=game==='yuri',q=yr?0xa802c8:0xa32338
  const mem=new Uint8Array(0xb00000),v=new DataView(mem.buffer)
  const get=p=>v.getUint32(p,true),put=(p,n)=>v.setUint32(p,n,true)
  const host={get,put,mem}
  let next=4096
  function vector(address,table){
    const entry=next+64
    put(address+4,next)
    put(address+16,1)
    put(next,entry)
    put(entry,table)
    next+=1024
    return entry
  }
  vector(...(yr?[0xa83c68,0x7e4570]:[0xa35cd8,0x79d1f8]))
  vector(...(yr?[0xa8e348,0x7eb610]:[0xa40350,0x7a3a78]))
  vector(...(yr?[0xa83ce0,0x7f6218]:[0xa35d48,0x7ae328]))
  vector(...(yr?[0xa8b218,0x7e2868]:[0xa3d278,0x79b678]))
  vector(yr?0x8b4150:0x8661e0,1)
  const house=vector(yr?0xa80228:0xa32298,1)
  vector(house+(yr?0x254:0x19c),1)
  const orders=[
    ...['powerOn','powerOff','scatter','deployUnit','detonate','primary','repair','sell'].map(op=>({op,unit})),
    ...['resign','planCommit','cheer'].map(op=>({op})),
    {op:'ally',player:1},{op:'stop',unit,target:0},{op:'speed',speed:4},
    {op:'deploy',unit,target:0},{op:'move',unit,target:77131},
    {op:'rally',unit,target:destination},{op:'planConnect',unit,target},
    {op:'planDelete',target:destination},{op:'sellCell',...point},
    {op:'superweapon',weapon:0,...point},
    ...[0,1].map(effect=>({op:'animation',effect,x:33536,y:19840,owned:!!effect})),
    ...['build','hold','cancel',...(yr?['cancelAll']:[])].map(op=>({op,building:0})),
    {op:'place',building:0,...point}
  ]
  for(const kind of ['infantry','vehicle','aircraft'])for(const naval of kind==='vehicle'?[true,false]:[false]){
    for(const op of ['produce','suspend','abandon',...(yr?['abandonAll']:[])])
      orders.push({op,kind,index:0,naval})
    orders.push({op:'release',kind,index:-1,naval,x:0,y:0})
  }
  for(const op of ['mission','formation'])for(let m=0;m<(yr?32:30);m++)
    orders.push({...mission,op,mission:m,planned:!!(m%2),follow:m%3?{id:9}:null})
  // Native infantry exit (tag 11) has a signed factory sentinel. Exercise
  // capture independently of the writer, with UI-only events across wrap.
  put(q+4,126);put(q+8,126)
  const ui=missionQueue(game,host,0)
  for(const [i,tag] of [11,12,7,19,29].entries()){
    const slot=(126+i)%128,p=q+12+slot*111
    mem[p]=tag
    put(p+3,42)
    put(q+12+128*111+4*slot,10+i)
    if(tag===11)mem.set([15,0,0,0,255,255,255,255,0,0,0,0,0,0,0,0],p+7)
    if(tag===7)mem.set([42,0,0,0,52],p+7)
  }
  put(q,5);put(q+8,3)
  assert.deepEqual(ui.take(42),[
    {op:'release',kind:'infantry',index:-1,naval:false,x:0,y:0},
    {op:'scatter',unit:42}
  ])
  assert.equal(ui.take(42),undefined)
  assert.equal(get(q),3)
  assert.deepEqual([126,127,0].map(i=>mem[q+12+i*111]),[12,19,29])
  assert.deepEqual([126,127,0].map(i=>get(q+12+128*111+i*4)),[11,13,14])
  put(q,0);put(q+4,0);put(q+8,0)
  const producer=missionQueue(game,host,0),consumer=missionQueue(game,host,0)
  for(const bad of [{op:'produce',kind:'vehicle',index:1,naval:false},
    {op:'superweapon',weapon:1,...point},{op:'animation',effect:2,x:1,y:1,owned:false},
    ...(yr?[]:[{op:'cancelAll',building:0},{...mission,mission:30}])]){
    assert.throws(()=>producer.apply(1,[mission,bad]))
    assert.equal(get(q),0)
  }
  for(const mode of ['lan','online']){
    const scope={mode,session:'orders',revision:1}
    for(let i=0;i<orders.length;i+=32){
      const commands=orders.slice(i,i+32)
      const body={frame:1,seq:0,commands}
      const wire=encode({v:1,scope,seat:0,type:'input',body})
      const writer=missionQueue(game,host,0)
      writer.apply(1,decode(wire).body.commands)
      assert.deepEqual(consumer.take(1),commands)
    }
  }
  // Full rings wrap to their starting index. Only the reader captures them.
  const bulk=Array.from({length:128},(_,i)=>({...mission,unit:i+1}))
  producer.apply(2,bulk)
  assert.equal(producer.take(2),undefined)
  assert.deepEqual(consumer.take(2),bulk)
  consumer.apply(3,[mission])
  mem.copyWithin(q+12+111,q+12,q+12+111)
  put(q,2)
  put(q+8,2)
  assert.deepEqual(consumer.take(3),[mission])
  assert.equal(get(q),1)
  assert.equal(get(q+8),1)
  console.log(game,orders.length,'LAN and Internet order round trips, catalog limits and ring boundaries OK')
}
