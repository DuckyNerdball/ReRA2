import assert from 'node:assert/strict'
import {searchTimer,outsideProfile} from './search-time.mjs'

let clock=3
const probe=searchTimer(()=>clock)
const start=(owner=11)=>probe.event(0,200,owner,123,456,30)
probe.begin(1,0)
start()
probe.end(5)
probe.begin(2,12)
probe.end(20)
probe.begin(1,101)
clock=105
probe.event(1,200,2,100,0,0)
start()
clock=106
probe.event(2,200,30,0,0,0)
start(12)
clock=110
probe.event(1,200,4,500,0,0)
probe.end(112)
assert.deepEqual(probe.finish(8),{
  frame:8,wasmMs:24,
  success:{ms:10,calls:2,expanded:6,duplicates:1,sameUnit:0,limit:0},
  failure:{ms:1,calls:1,expanded:30,duplicates:1,sameUnit:1,limit:1}
})
probe.begin(1,200)
clock=201
start()
assert.throws(()=>probe.finish(9),/crossing/)
assert.throws(()=>probe.event(1,201,0,0),/unmatched/)
assert.throws(()=>start(),/nested/)
clock=205
probe.event(1,200,0,1)
probe.end(206)
assert.deepEqual(probe.finish(9).success,{ms:4,calls:1,expanded:0,duplicates:0,sameUnit:0,limit:0})

// Mixed slices charge only the prefix and suffix outside the call.
// Duplicate words in a stack are counted at most once per sample.
const profile=outsideProfile()
const timer=searchTimer(()=>clock,profile)
const main={id:1}, audio={id:3}
timer.begin(main,100)
clock=101
timer.event(0,200,11,123,456,30)
timer.end(103)
timer.begin(audio,110)
timer.end(114)
timer.begin(main,120)
clock=124
timer.event(1,200,4,500)
timer.end(126)
const host={mem:new Uint8Array(32),get:p=>p<16?0x427837:0}
const x={stack:()=>0,last:()=>0x427831}
for(let i=0;i<1024;i++)profile.sample(main,host,x)
const timed=timer.finish(2)
assert.deepEqual(timed.outside.threads,{1:3,3:4})
assert.equal(timed.success.ms,6)
assert.equal(timed.wasmMs,13)
const final=timer.finish(109).outside
assert.deepEqual(final.threads,{})
const b=final.profiles[1][1]
assert(b.samples>0)
assert.deepEqual(b.exits,[['427831',b.samples]])
assert.deepEqual(b.callers,[['427837',b.samples]])

for(const exit of [0x548070,0x548084,0x54808b,0x5480a5]){
  const probe=outsideProfile()
  const guest={stack:()=>exit===0x5480a5?16:8,last:()=>exit}
  const memory={mem:host.mem,get:p=>p===8?0x476b12:0x427837}
  for(let i=0;i<1024;i++)probe.sample(main,memory,guest)
  const stats=probe.finish(109).profiles[0][1]
  assert(stats.samples>0)
  assert.deepEqual(stats.cellReturns,[['476b12',stats.samples]])
}
