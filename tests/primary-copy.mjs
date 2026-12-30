// Compare every primary update with a full RGB565 decode, including overlap.
import assert from 'node:assert/strict'
import {directDraw} from '../web/ddraw.mjs'
import {expand565,surfaceUpdates} from '../web/rgb565.mjs'
const mem=new Uint8Array(65536)
const view=new DataView(mem.buffer)
const get=p=>view.getUint32(p,true),put=(p,n)=>view.setUint32(p,n,true)
let args=[],slot=0,top=2048
const ptr=id=>id*8192
const x={reply:v=>v,stack:()=>0,ddInvoke:()=>0,ddPixels:ptr,ddCreate:()=>++slot,
  ddCopy:()=>{throw Error('unexpected fallback')}}
const w=64,h=24,pitch=w*2,actual=new Uint32Array(w*h)
const update=surfaceUpdates(w,h,actual)
let area,called=0
const session={present(bytes,s,damage) {
  area=damage
  called++
  update(bytes,s.pitch,damage)
  const expected=new Uint32Array(w*h)
  expand565(bytes,w,h,s.pitch,expected)
  assert.deepEqual(actual,expected)
}}
const dd=directDraw({x,mem,get,put,arg:i=>args[i],alloc:n=>(top+=n)-n,session,imports:{}})
args=[0,128,0]
dd.create()
const device=get(128)
for (const caps of [512,0]) {
  const p=256
  args=[device,p,140,0]
  put(p,108);put(p+4,6);put(p+8,h);put(p+12,w);put(p+104,caps)
  dd.device(6)
  for(let i=0;i<pitch*h;i++) mem[ptr(slot)+i]=(slot*47+i*17+(i>>5))%251
}
async function blit(src,l,t,r,b,x0,y0) {
  const expected=mem.slice(ptr(1),ptr(1)+pitch*h)
  for(let y=0;y<b-t;y++) {
    const p=ptr(src)+(y+t)*pitch+2*l
    expected.set(mem.slice(p,p+2*(r-l)),(y+y0)*pitch+2*x0)
  }
  args=[1,x0,y0,src,512,0]
  ;[l,t,r,b].forEach((v,i)=>put(512+4*i,v))
  assert.equal(await dd.surface(7),0)
  assert.deepEqual(mem.slice(ptr(1),ptr(1)+pitch*h),expected)
}
await blit(2,0,0,64,24,0,0)
assert.equal(area,undefined)
await blit(1,2,1,53,15,3,3)
assert.deepEqual(area,[3,3,54,17])
await blit(1,1,3,56,19,0,2)
await blit(1,0,0,64,21,0,3)
args=[2]
assert.equal(dd.offscreenLock(25),true)
assert.equal(dd.surfaces.get(2).locked,true)
assert.equal(dd.surfaces.get(2).exposed,true)
assert.equal(dd.offscreenLock(32),true)
assert.equal(dd.surfaces.get(2).locked,false)
assert.equal(called,4)
args=[1]
assert.equal(dd.offscreenLock(25),false)
assert.equal(dd.offscreenLock(32),false)
await dd.surface(25)
mem[ptr(1)]^=255
await dd.surface(32)
assert.equal(area,undefined)
mem[ptr(1)]^=255
await blit(2,0,0,35,3,21,11)
assert.equal(area,undefined)
assert.equal(called,6)
