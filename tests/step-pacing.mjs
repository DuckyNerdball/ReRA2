import assert from 'node:assert/strict'
import {stepPacer} from '../web/lockstep.mjs'

// Start at the 32-tick ceiling. Each input reaches the room host,
// which sends the complete batch back along the same ordered link.
function simulate(nativeMs,rtt,enabled=true){
  const capacity=32,span=capacity+1
  const peers=nativeMs.map(ms=>({ms,pace:stepPacer(capacity),rows:[],batches:[]}))
  const half=f=>rtt(f)/2
  function delivery(f){
    const sent=peers.map(p=>f<span?0:p.rows[f-span].time+p.ms)
    const host=Math.max(sent[0],sent[1]+half(f),peers[0].batches.at(-1)??0)
    return [host,Math.max(host+half(f),peers[1].batches.at(-1)??0)]
  }
  for(let f=0;f<1300;f++){
    // Previously released ticks determine all submissions through f+capacity.
    while(peers[0].batches.length<=f+capacity){
      const times=delivery(peers[0].batches.length)
      peers.forEach((p,i)=>p.batches.push(times[i]))
    }
    for(const {ms,pace,rows,batches} of peers){
      const previous=rows.at(-1)?.time??0
      const start=previous+ms
      const due=start+(enabled?pace.remaining(start):0)
      const time=Math.max(due,batches[f])
      let depth=0
      while(depth<capacity&&batches[f+depth+1]<=time)depth++
      if(enabled)pace.release(time,time-due,depth)
      rows.push({time,gap:time-previous,period:pace.interval})
    }
  }
  return peers.map(p=>p.rows)
}
const peak=rows=>Math.max(...rows.map(r=>r.gap))
for(const native of [[4,4],[16,16],[4,16],[12,5]]){
  const delay=f=>f<750?600:0
  const before=simulate(native,delay,false)
  const after=simulate(native,delay)
  for(const [i,rows] of after.entries()){
    const stable=rows.slice(300,730)
    assert(peak(stable)<40)
    assert(peak(stable)<peak(before[i].slice(300,730)))
    assert(stable.some(r=>r.period>0))
    assert(rows.every(r=>r.gap>=native[i]-1e-6&&r.period<=50))
    assert.equal(rows.at(-1).period,0)
    assert(peak(rows.slice(-100))<25)
  }
}
// No artificial delay when the engine is already slower than the link.
for(const ms of [32,48,64,80,96]){
  for(const rows of simulate([ms,ms],()=>600))
    assert(rows.slice(1).every(row=>row.period===0&&row.gap===ms))
}
for(const rows of simulate([4,4],()=>0))
  assert(rows.every(row=>row.period===0&&row.gap===4))
console.log('Step pacing, native limits, asymmetric peers and link recovery OK')
