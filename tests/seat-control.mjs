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
  put(secondUnit+108,0)
  assert.throws(apply,/ownership/)
  put(secondUnit+108,100)
  put(secondUnit+owner,4096)
  assert.throws(apply,/ownership/)
  put(secondUnit+owner,8192)
  assert.throws(()=>queue.applyBatch(1,inputs,control,actor=>!actor.seat),/ownership/)
  assert.deepEqual(mem.slice(q,q+12+111*count),clean)
  apply()
  assert.equal(get(q),count)
  for(let i=0;i<count;i++)assert.equal(mem[q+14+111*i],i)
}
console.log('2, 3 and 8 seat ownership, stale units, target rejection and atomic writes OK')
