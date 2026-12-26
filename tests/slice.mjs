// Synthetic guest. A slice only rotates runnable threads, with no x86 reply.
import assert from 'node:assert/strict'
import {startup} from '../web/startup.mjs'

const selected=[],replies=[]
const x={
  memory:{buffer:new ArrayBuffer(64<<20)},
  initGuest:()=>0, guestCapacity:()=>64<<20, stack:()=>0x1000,
  selectThread:slot=>selected.push(slot),
  reply:(v,n)=>replies.push([v,n]),
  spawnThread:slot=>assert.equal(slot,1)
}
const session={named:new Map(),desktops:new Map(),now:()=>0}
const imports={}
const host=startup(x,{base:0,entry:0,imports,launcher:true,executable:'test.exe'},
  new Uint8Array(),{},session)
const slice=imports[0x20504]
assert.equal(slice,'host!slice')
await host.invoke(slice)
assert.deepEqual(selected,[0])
await host.invoke('kernel32.dll!CreateThread')
assert.equal(replies.length,1)
let resume
session.foreground=new Promise(resolve=>{resume=resolve})
const pending=host.invoke(slice)
await Promise.resolve()
assert.deepEqual(selected,[0,1])
session.foreground=null
resume()
await pending
await host.invoke(slice)
assert.deepEqual(selected,[0,1,0,1])
assert.equal(replies.length,1)
