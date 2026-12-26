import assert from 'node:assert/strict'
import {seatControl} from '../web/seat-control.mjs'
import {missionQueue} from '../web/mission-queue.mjs'

for(const game of ['ra2','yuri']) {
  const yr=game==='yuri',mem=new Uint8Array(0xb00000),view=new DataView(mem.buffer)
  const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true)
  const h=yr?0xa80228:0xa32298,v=yr?0x8b4108:0x866198,player=yr?0xa83d4c:0xa35db4
  const human=yr?0x1ec:0x134,owner=yr?0x21c:0x1b4
  const q=yr?0xa802c8:0xa32338
  put(yr?0xa8ed84:0xa40d2c,1)
  put(h+4,256);put(h+16,4);put(v+4,512);put(v+16,2)
  put(player,4096)
  for(let i=0;i<2;i++){
    const a=4096+i*4096,p=a+16384
    put(256+4*i,a);put(a,yr?0x7ea8a0:0x7a2de0);put(a+48,i)
    put(a+human,i?0:257)
    put(512+4*i,p);put(p,yr?0x7f5c70:0x7addf8);put(p+owner,a)
    put(p+108,100);put(p+16,40+i)
  }
  const host={get,put,mem}
  const control=seatControl(game,host,1)
  assert.equal(get(player),8192)
  assert.equal(mem[4096+human+1],0)
  assert.equal(mem[8192+human+1],1)
  const queue=missionQueue(game,host,1)
  const inputs=[0,1].map(seat=>({seat,commands:[{op:'deploy',unit:40+seat,target:0}]}))
  const apply=()=>queue.applyBatch(1,inputs,control,()=>true)
  const clean=mem.slice(q,q+250)
  for(const id of [40,0,9999]){
    inputs[1].commands[0].unit=id
    assert.throws(apply,/ownership/)
  }
  inputs[1].commands[0].unit=41
  put(24576+108,0)
  assert.throws(apply,/ownership/)
  put(24576+108,100)
  put(24576+owner,4096)
  assert.throws(apply,/ownership/)
  put(24576+owner,8192)
  assert.throws(()=>queue.applyBatch(1,inputs,control,actor=>!actor.seat),/ownership/)
  assert.deepEqual(mem.slice(q,q+250),clean)
  apply()
  assert.equal(get(q),2)
  assert.equal(mem[q+14],0)
  assert.equal(mem[q+14+111],1)
}
console.log('Two-house ownership, stale units, target rejection and atomic writes OK')
