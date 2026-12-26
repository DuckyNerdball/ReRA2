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

// A sampled passability check crosses slices. Exclude the audio thread
// and all wall time between slices. Count empty timer pairs separately.
const query=searchTimer(()=>clock)
clock=301
query.begin(main,300)
query.event(0,900,1,2,3,4)
clock=302
query.event(3,808)
clock=303
query.event(4,808)
clock=304
query.event(3,808)
query.end(306)
query.begin(audio,310)
query.end(330)
query.begin(main,350)
clock=355
query.event(5,808)
clock=356
query.event(1,900,1,100,0,512)
query.end(357)
assert.deepEqual(query.finish(0).success,{
  ms:11,calls:1,expanded:1,duplicates:0,sameUnit:0,limit:0,
  checks:512,realMs:7,realCount:1,emptyMs:1,emptyCount:1
})

// Individual search components must not leak into other buckets or frames.
query.begin(main,400)
clock=401
query.event(0,900,1,2,3,4)
for(const tag of [1,2]){
  clock++
  query.event(3,808,tag)
  clock+=tag
  query.event(5,808)
}
query.event(6,900,202,101)
query.event(1,900,1,100,0,256)
query.end(410)
assert.deepEqual(query.finish(1).components,{
  cost:{realCount:1,realMs:1,checks:202},
  insert:{realCount:1,realMs:2,checks:101}
})
assert.equal(query.finish(2).components,undefined)

// Verify the per-frame sample counts against the deterministic sequence,
// including the pre-drain checks. No partial log is a completed replay.
if(process.argv[2]){
  const {readFileSync}=await import('node:fs')
  const lines=readFileSync(process.argv[2],'utf8').split('\n').filter(s=>s.startsWith('SEARCH '))
  assert.equal(lines.length,110)
  const seeds=[1,1,1]
  let total=0
  for(const [frame,line] of lines.entries()){
    const row=JSON.parse(line.slice(7))
    assert.equal(row.frame,frame)
    const sum=key=>(row.success[key]??0)+(row.failure[key]??0)
    const pools=[null,row.components?.cost,row.components?.insert]
    for(const [index,pool] of pools.entries()){
      const read=key=>index===0?sum(key):pool?.[key]??0
      const checks=read('checks')
      let real=0,empty=0,seed=seeds[index]
      for(let i=0;i<checks;i++){
        seed=(Math.imul(seed,1664525)+1013904223)>>>0
        if((seed>>>24)===1)real++
        if((seed>>>24)===0)empty++
      }
      seeds[index]=seed
      assert.equal(read('realCount'),real,'samples at '+frame+' component '+index)
      assert.equal(read('emptyCount'),empty,'controls at '+frame+' component '+index)
      total+=checks
    }
  }
  assert(total>0)
  console.log(total,'checks verified across',lines.length,'frames')
}

// A retry within a tick and another eight ticks later. An altered argument
// must form a new group even when the unit and both coordinates match.
{
  let time=0
  const t=searchTimer(()=>time)
  t.begin(1,0)
  function run(expanded,arg=2,retry=0){
    t.event(0,100,1,12,13,200)
    t.event(7,100,0x123,arg,4,retry)
    time+=3
    t.event(1,100,expanded,1)
  }
  run(5)
  run(6,2,1)
  const a=t.finish(0).origins['123']
  assert.deepEqual(a.same,{calls:1,ms:3,expanded:6,success:1,changed:1,retry:1})
  for(let i=1;i<8;i++)t.finish(i)
  run(6)
  run(6,5)
  const b=t.finish(8).origins['123']
  assert.equal(b.eight.calls,1)
  assert.equal(b.eight.changed,0)
  assert.equal(b.other.calls,1)
  assert.throws(()=>t.event(7,100,5,2,3,4),/unmatched search origin/)
}

// Match the outer request on the same thread and translated stack frame.
{
  const t=searchTimer(()=>0)
  t.begin({},0)
  function request(caller,flag,first){
    t.event(8,0x2050+100,caller,1,first,0)
    t.event(0,100,1,12,13,200)
    t.event(7,100,0x4bb3e6,2,4,0)
    t.event(9,100,0x4c3526,caller,flag,4)
    t.event(1,100,6,1)
  }
  request(0x71e32a,0,-1)
  request(0x71ecdb,2,3)
  const r=t.finish(0).origins
  assert.equal(r['71e32a'].other.hasPath,0)
  const second=r['71ecdb'].same
  assert.equal(second.hasPath,1)
  assert.equal(second.newState,1)
  assert.equal(second.newCaller,1)
  t.begin({},0)
  t.event(0,100,1,12,13,200)
  t.event(7,100,0x4bb3e6,2,4,0)
  assert.throws(()=>t.event(9,100,0x4c3526,0x71ecdb,2,4),/unmatched movement/)
}
