import assert from 'node:assert/strict'
import {searchTimer} from './search-time.mjs'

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
