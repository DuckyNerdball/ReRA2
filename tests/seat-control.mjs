import assert from 'node:assert/strict'
import {seatControl} from '../web/seat-control.mjs'
import {lockstep} from '../web/lockstep.mjs'
import {missionQueue} from '../web/mission-queue.mjs'

for(const game of ['ra2','yuri'])for(const count of [2,3,8]) {
  const yr=game==='yuri',mem=new Uint8Array(0xb00000),view=new DataView(mem.buffer)
  const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true)
  const h=yr?0xa80228:0xa32298,v=yr?0x8b4108:0x866198,player=yr?0xa83d4c:0xa35db4
  const human=yr?0x1ec:0x134,owner=yr?0x21c:0x1b4
  const q=yr?0xa802c8:0xa32338
  const tick=yr?0xa8ed84:0xa40d2c
  put(h+4,256);put(h+16,count+2);put(v+4,512);put(v+16,count)
  put(player,4096)
  for(let i=0;i<count;i++){
    const a=4096+i*4096,p=a+65536
    put(256+4*i,a);put(a,yr?0x7ea8a0:0x7a2de0);put(a+48,i)
    put(a+human,i?0:257)
    put(512+4*i,p);put(p,yr?0x7f5c70:0x7addf8);put(p+owner,a)
    put(p+108,100);put(p+16,40+i)
  }
  const host={get,put,mem}
  // Refuse to enter gameplay if the first complete batch never arrives.
  const sync=lockstep({game,count,seat:count-1,seeds:[1,2],loadTimeout:5,
    submit:()=>true,validTarget:()=>true,signal:new AbortController().signal})
  put(64,yr?0x52fdf4:0x5158e4)
  const cpu={stack:()=>64,reply(){}}
  for(let i=0;i<2;i++)sync.poll(host,cpu,'kernel32.dll!GetTickCount')
  sync.poll(host,cpu)
  put(tick,1)
  await assert.rejects(sync.poll(host,cpu),/loading timed out/)
  assert(sync.loading)
  assert.throws(()=>sync.apply({frame:1,inputs:[]}),/Unexpected/)
  put(player,4096)
  for(let i=0;i<count;i++)put(4096+i*4096+human,i?0:257)
  const control=seatControl(game,host,count-1,false,count)
  assert.equal(get(player),count*4096)
  assert.equal(mem[4096+human+1],0)
  assert.equal(mem[count*4096+human+1],1)
  const queue=missionQueue(game,host,count-1)
  const inputs=Array.from({length:count},(_,seat)=>({seat,commands:[{op:'deploy',unit:40+seat,target:0}]}))
  const apply=()=>queue.applyBatch(1,inputs,control,()=>true)
  const clean=mem.slice(q,q+12+111*count)
  for(const id of [40,0,9999]){
    inputs[1].commands[0].unit=id
    assert.throws(apply,/ownership/)
  }
  inputs[1].commands[0].unit=41
  const secondUnit=get(512+4)
  const mine=get(512+4*(count-1)),sender=count-1
  const own=inputs[sender].commands[0]
  const pending=[own,{op:'build',building:0}]
  assert.deepEqual(control.currentOrders(pending),pending)
  put(mine+108,0)
  assert.deepEqual(control.currentOrders(pending),pending.slice(1))
  put(mine+108,100)
  put(mine+owner,4096)
  assert.deepEqual(control.currentOrders(pending),pending.slice(1))
  put(mine+owner,count*4096)
  put(secondUnit+108,0)
  assert.throws(apply,/ownership mismatch at frame 1: seat 1, deploy 41, no live unit/)
  assert.equal(control.orders(inputs,()=>true,4,true).length,count-1)
  put(secondUnit+108,100)
  put(secondUnit+owner,4096)
  assert.throws(apply,/ownership/)
  assert.equal(control.orders(inputs,()=>true,4,true).length,count-1)
  put(secondUnit+owner,8192)
  assert.throws(()=>queue.applyBatch(1,inputs,control,actor=>!actor.seat),/ownership/)
  assert.deepEqual(mem.slice(q,q+12+111*count),clean)
  const production=inputs.map(({seat})=>({seat,commands:[{op:'build',building:0,house:0}]}))
  assert.deepEqual(control.orders(production,()=>false).map(o=>o.house),inputs.map(i=>i.seat))
  const technos=yr?0xa8ec78:0xa40c20
  const tables=yr?[0x7f5c70,0x7eb058,0x7e22a4,0x7e3ebc]:[0x7addf8,0x7a3540,0x79b12c,0x79cbbc]
  put(technos+4,512)
  put(technos+16,count+3)
  for(let k=1;k<=3;k++){
    const p=0x30000+k*4096
    put(512+4*(count+k-1),p)
    put(p,tables[k]);put(p+owner,4096);put(p+16,100+k);put(p+108,100)
  }
  const issue=(seat,commands)=>control.orders(inputs.map(o=>o.seat===seat?{seat,commands}:o),()=>true)
  // Replay mixed-selection event bytes through capture, ownership and apply.
  const mixed=missionQueue(game,host,0)
  for(const [i,id] of [40,101,102].entries()){
    const p=q+12+111*i
    mem[p]=4
    put(p+3,8)
    put(p+7,id)
    mem[p+11]=52
    mem[p+12]=i===2?1:2
    if(i===2){
      put(p+14,41)
      mem[p+18]=52
    }else{
      put(p+19,71123)
      mem[p+23]=11
    }
  }
  put(q,3)
  put(q+8,3)
  const captured=mixed.take(8)
  assert.deepEqual(captured,[
    {op:'move',unit:40,target:71123},{op:'move',unit:101,target:71123},
    {op:'mission',unit:102,mission:1,target:{id:41},destination:null,follow:null,planned:false}
  ])
  assert.deepEqual(issue(0,captured).slice(0,3),captured.map(o=>({...o,house:0})))
  assert.throws(()=>issue(1,captured),/ownership/)
  const actions=[{op:'scatter',unit:101},{op:'mission',unit:102,mission:1,target:{id:41},
    destination:null,follow:null,planned:false},{op:'repair',unit:103}]
  assert.deepEqual(issue(0,actions).slice(0,3),actions.map(o=>({...o,house:0})))
  for(const action of actions)assert.throws(()=>issue(1,[action]),/ownership/)
  for(const player of [0,count])assert.throws(()=>issue(0,[{op:'ally',player}]),/ownership/)
  const bomb=0x38000
  put(secondUnit+0x38,bomb)
  put(bomb,yr?0x7e3d10:0x79ca08)
  put(bomb+0x2c,secondUnit)
  put(bomb+0x28,4096)
  const detonate=[{op:'detonate',unit:41}]
  assert.equal(issue(0,detonate)[0].house,0)
  assert.throws(()=>issue(1,detonate),/ownership/)
  apply()
  assert.equal(get(q),count)
  for(let i=0;i<count;i++)assert.equal(mem[q+14+111*i],i)

  // Saturate the native ring from every seat simultaneously for several ticks.
  put(q,0);put(q+4,get(q+8));put(tick,0);put(player,4096)
  for(let i=0;i<count;i++)put(4096+i*4096+human,i?0:257)
  const seen=[]
  let resume
  const bulk=lockstep({game,count,seat:0,seeds:[1,2],validTarget:()=>true,
    signal:new AbortController().signal,
    inspect({frame,pending}){
      if(frame===1)for(let j=0;j<89;j++)pending.push({op:'move',unit:40,target:100000+j})
    },
    submit(frame,commands){
      seen.push(...commands.map(c=>c.target))
      const batch={frame,inputs:inputs.map(({seat})=>({seat,
        commands:commands.map(c=>({...c,unit:40+seat}))}))}
      if(frame===2)resume=()=>bulk.apply(batch)
      else bulk.apply(batch)
      return true
    }})
  for(let i=0;i<2;i++)bulk.poll(host,cpu,'kernel32.dll!GetTickCount')
  bulk.poll(host,cpu)
  for(let frame=1;frame<=6;frame++){
    put(tick,frame)
    const step=bulk.poll(host,cpu)
    if(frame===2){
      await new Promise(resolve=>setTimeout(resolve,20))
      assert.equal(get(q),0)
      resume()
    }
    await step
    assert(get(q)<=128)
    bulk.poll(host,cpu)
    put(q,0);put(q+4,get(q+8))
    bulk.poll(host,cpu)
  }
  assert.deepEqual(seen,Array.from({length:89},(_,j)=>100000+j))

  for(const delay of [2,4]){
    put(tick,0);put(player,4096)
    for(let i=0;i<count;i++)put(4096+i*4096+human,i?0:257)
    const sent=[]
    const buffered=lockstep({game,count,delay,seat:0,seeds:[1,2],validTarget:()=>true,
      signal:new AbortController().signal,
      inspect({frame,pending}){
        if(frame===2)pending.push({op:'move',unit:40,target:1234})
      },
      submit(frame,commands){
        sent.push(frame)
        const batch={frame,inputs:inputs.map(({seat})=>({seat,commands:seat?[]:commands}))}
        if(frame===1)queueMicrotask(()=>buffered.apply(batch))
        else buffered.apply(batch)
        return true
      }})
    for(let i=0;i<2;i++)buffered.poll(host,cpu,'kernel32.dll!GetTickCount')
    buffered.poll(host,cpu)
    for(let f=1;f<=delay+3;f++){
      put(tick,f)
      await buffered.poll(host,cpu)
      assert.equal(sent.at(-1),f===1?1:f+delay)
      assert.equal(get(q),Number(f===2+delay))
      if(get(q)){
        assert.equal(get(q+12+111*get(q+4)+3),f)
        put(q,0);put(q+4,get(q+8))
      }
    }
    assert.deepEqual(sent,Array.from({length:delay*2+3},(_,i)=>i+1))
    assert.throws(()=>buffered.apply({frame:sent.at(-1)+1,inputs:[]}),/Unexpected/)
    buffered.stop()
  }
  if(count===2){
    // Force late batches with a fake clock, then deliver the whole buffer.
    // Inject an order exactly when shrinking would skip an input slot.
    put(tick,0);put(player,4096)
    for(let i=0;i<count;i++)put(4096+i*4096+human,i?0:257)
    const clock=globalThis.performance,queue=[],orders=[]
    let now=0,last=0
    globalThis.performance={now:()=>now}
    try{
      const sync=lockstep({game,count,delay:2,maxDelay:5,seat:0,seeds:[1,2],validTarget:()=>true,
        signal:new AbortController().signal,
        inspect({frame,pending}){if(frame===145)pending.push({op:'move',unit:40,target:1234})},
        submit(frame,commands){
          assert.equal(frame,++last)
          if(commands.length)orders.push(frame)
          queue.push({frame,inputs:inputs.map(({seat})=>({seat,commands:seat?[]:commands}))})
          return true
        }})
      for(let i=0;i<2;i++)sync.poll(host,cpu,'kernel32.dll!GetTickCount')
      sync.poll(host,cpu)
      for(let f=1;f<=510;f++){
        put(tick,f)
        const next=sync.poll(host,cpu)
        if(f<=24){now+=10;sync.apply(queue.shift())}
        else while(queue.length)sync.apply(queue.shift())
        await next
        if(f===24||f===145)assert.equal(sync.ahead,5)
        if(f===144)assert.equal(sync.ahead,4)
        if(get(q)){assert.equal(f,150);put(q,0);put(q+4,get(q+8))}
      }
      assert.equal(sync.ahead,2)
      assert.deepEqual(orders,[150])
      sync.stop()

      // One long stall per 12 ticks used to evade the two-stall threshold.
      // Keep the first spike cheap, then grow while preserving every input.
      put(tick,0);put(player,4096)
      for(let i=0;i<count;i++)put(4096+i*4096+human,i?0:257)
      let sent=0
      const burst=lockstep({game,count,delay:4,maxDelay:32,seat:0,seeds:[1,2],validTarget:()=>true,
        signal:new AbortController().signal,submit(n){assert.equal(n,++sent);return true}})
      for(let i=0;i<2;i++)burst.poll(host,cpu,'kernel32.dll!GetTickCount')
      burst.poll(host,cpu)
      let paced=0
      const sleep=async ms=>{now+=ms;paced+=ms}
      for(let f=1;f<=96;f++){
        put(tick,f)
        const next=burst.poll(host,cpu,undefined,sleep)
        if(f%12===0)now+=480
        burst.apply({frame:f,inputs:[]})
        await next
        if(f===12)assert.equal(burst.ahead,4)
        if(f===36)assert(burst.ahead>12)
      }
      assert.equal(burst.ahead,32)
      assert.equal(burst.takePeakWait(),480)
      assert.equal(burst.takePeakWait(),0)
      assert(paced>0&&burst.interval>0)
      const wait=burst.waitMs
      put(tick,97)
      const step=burst.poll(host,cpu,undefined,sleep)
      burst.apply({frame:97,inputs:[]})
      await step
      assert.equal(burst.waitMs,wait)
      assert.equal(burst.takePeakWait(),0)
      // A batch may arrive during a scheduled delay. Ending the match must
      // still prevent that batch from reaching the engine.
      put(tick,98)
      let resume
      const stoppedStep=burst.poll(host,cpu,undefined,()=>new Promise(r=>{resume=r}))
      burst.apply({frame:98,inputs:[]})
      burst.stop()
      resume()
      await assert.rejects(stoppedStep,/Match ended/)
    }finally{globalThis.performance=clock}
  }
}
console.log('2, 3 and 8 seats, mixed forces, stale units, target rejection, atomic writes and bulk orders OK')
