import assert from 'node:assert/strict'
import {mouseState,mouseMessage} from '../web/input.mjs'

const keys=new Set([17,65])
assert.equal(mouseState(keys,{buttons:1,ctrlKey:true}),9)
assert.deepEqual(keys,new Set([17,65,1]))
assert.equal(mouseState(keys,{buttons:6,shiftKey:true}),22)
assert.deepEqual(keys,new Set([17,65,2,4]))
assert.equal(mouseState(keys,{buttons:0}),0)
assert.deepEqual(keys,new Set([17,65]))
for (const [button,code] of [[0,0x201],[1,0x207],[2,0x204]]) {
  assert.equal(mouseMessage({button,type:'pointerdown'}),code)
  assert.equal(mouseMessage({button,type:'pointerup'}),code+1)
}
assert.equal(mouseMessage({button:3,type:'pointerdown'}),undefined)
assert.equal(mouseMessage({button:-1,type:'pointermove'}),0x200)
