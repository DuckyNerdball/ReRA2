import assert from 'node:assert/strict'
import {mouseState,mouseMessage,mousePoint} from '../web/input.mjs'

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

const rect={left:80,top:30,width:625,height:469}
const point=(change={},battlefield=true)=>mousePoint({
  type:'pointermove',pointerType:'mouse',clientX:392.5,clientY:493,buttons:0,...change
},rect,1024,768,battlefield)
assert.deepEqual(point(),[512,767])
assert.deepEqual(point({clientX:710,clientY:33}),[1023,0])
assert.deepEqual(point({clientX:81,clientY:515}),[0,767])
const exact=[512,758]
assert.deepEqual(point({},false),exact)
assert.deepEqual(point({type:'pointerdown'}),exact)
assert.deepEqual(point({type:'pointerup'}),exact)
assert.deepEqual(point({buttons:1}),exact)
assert.deepEqual(point({pointerType:'touch'}),exact)
