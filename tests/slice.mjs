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
let clock=0
const session={named:new Map(),desktops:new Map(),now:()=>clock}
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

// Frequent synchronous imports still honor suspension and the 32-call quantum.
const address=0x4000
host.put(x.stack()+4,address)
await assert.rejects(host.invoke('DDS!24'),/invalid IDirectDrawSurface/)
host.dd.surfaces.set(address,{})
session.foreground=new Promise(resolve=>{resume=resolve})
const query=host.invoke('DDS!24')
await Promise.resolve()
assert.equal(replies.length,1)
session.foreground=null
resume()
await query
assert.deepEqual(replies.at(-1),[0,1])
host.put(address,0xffffffff)
await host.invoke('kernel32.dll!InterlockedIncrement')
assert.equal(host.get(address),0)
assert.deepEqual(replies.at(-1),[0,1])
await host.invoke('kernel32.dll!InterlockedDecrement')
assert.equal(host.get(address),0xffffffff)
assert.deepEqual(replies.at(-1),[0xffffffff,1])
for (let i=3;i<31;i++) await host.invoke('DDS!24')
assert.deepEqual(selected,[0,1,0,1])
await host.invoke('DDS!24')
assert.deepEqual(selected,[0,1,0,1,0])
assert.equal(replies.length,33)

// MO immediate calls complete synchronously until the scheduler rotates.
host.put(x.stack()+4,address)
host.put(address+8,0)
assert.equal(host.invokeFast('kernel32.dll!EnterCriticalSection'),undefined)
assert.equal(host.get(address+8),1)
assert.equal(host.invokeFast('kernel32.dll!LeaveCriticalSection'),undefined)
assert.equal(host.get(address+8),0)
for(let i=2;i<31;i++)assert.equal(host.invokeFast('DDS!24'),undefined)
const turn=host.invokeFast('DDS!24')
assert.ok(turn instanceof Promise)
await turn
assert.equal(selected.at(-1),1)
host.put(address+8,1)
host.put(address+12,1)
const blocked=host.invokeFast('kernel32.dll!EnterCriticalSection')
assert.ok(blocked instanceof Promise)
await blocked
assert.equal(selected.at(-1),0)
assert.equal(host.get(address+8),1)
await host.invokeFast('kernel32.dll!LeaveCriticalSection')
await host.invokeFast(slice)
assert.equal(selected.at(-1),1)
await host.invokeFast('kernel32.dll!EnterCriticalSection')
assert.equal(host.get(address+12),2)
await host.invokeFast('kernel32.dll!LeaveCriticalSection')
await host.invokeFast(slice)

// The Wasm batch must leave slot 32 for JS. Suspending or reaching
// the end of a quantum also prevents consuming even one extra import.
const startThread=host.pool.current
const beforeBatch=selected.length
let limit
x.runBatch=(time,n)=>{limit=n;return 0x21160}
x.batchCount=()=>limit
x.run=()=>0x20504
assert.equal(startThread.ticks,0)
session.foreground=Promise.resolve()
assert.equal(host.runBatch(7),0x20504)
assert.equal(limit,undefined)
session.foreground=null
assert.equal(host.runBatch(8),0x21160)
assert.equal(limit,31)
assert.equal(startThread.ticks,31)
assert.equal(host.runBatch(8),0x20504)
assert.equal(startThread.ticks,31)
assert.equal(selected.length,beforeBatch)
await host.invokeFast('DDS!24')
assert.ok(selected.length>beforeBatch)
assert.notEqual(host.pool.current,startThread)

// Optional import-only measurement. Exclude thread setup and array growth.
if (process.env.MEASURE_SURFACE) {
  const {selectThread,reply}=x
  let calls=0,rotations=0
  x.selectThread=()=>{rotations++}
  x.reply=()=>{calls++}
  const start=performance.now()
  for (let i=0;i<50000;i++) {
    for (let j=0;j<7;j++) await host.invoke('DDS!24')
    await host.invoke('kernel32.dll!InterlockedIncrement')
    await host.invoke('kernel32.dll!InterlockedDecrement')
  }
  const ms=performance.now()-start
  assert.equal(calls,450000)
  assert.equal(rotations,14062)
  assert.equal(host.get(address),0xffffffff)
  console.log({calls,rotations,ms})
  x.selectThread=selectThread
  x.reply=reply
}

// The fast imports have the same stack cleanup, timestamps and errors.
clock=4567890.125
host.put(x.stack()+4,address)
assert.equal(host.invokeFast('kernel32.dll!QueryPerformanceCounter'),undefined)
assert.deepEqual(replies.at(-1),[1,1])
assert.equal(new DataView(x.memory.buffer).getBigUint64(address,true),4567890125n)
let hr=0
x.ddInvoke=(slot,p,n)=>{
  assert.equal(p,x.stack()+4)
  assert.equal(n,slot===25?5:2)
  return hr
}
assert.equal(host.invokeFast('DDS!25'),undefined)
assert.deepEqual(replies.at(-1),[0,5])
assert.equal(host.dd.surfaces.get(address).locked,true)
hr=0x80070057
assert.equal(host.invokeFast('DDS!32'),undefined)
assert.deepEqual(replies.at(-1),[hr,2])
assert.equal(host.dd.surfaces.get(address).locked,true)
hr=0
assert.equal(host.invokeFast('DDS!32'),undefined)
assert.equal(host.dd.surfaces.get(address).locked,false)
console.log('Slice scheduling, batch limits, performance counter and surface locks OK')

// Polling uses the live clock, key state and audio cursor. A wait must
// still switch to the other thread and resume with the original reply.
function args(...values){
  values.forEach((n,i)=>host.put(x.stack()+4+4*i,n))
}
await host.invokeFast(slice)
for(const api of ['winmm.dll!timeGetTime','kernel32.dll!GetTickCount']){
  clock+=3
  assert.equal(host.invokeFast(api),undefined)
  assert.deepEqual(replies.at(-1),[Math.floor(clock),0])
}
session.keys=new Set([65])
args(65)
assert.equal(host.invokeFast('user32.dll!GetAsyncKeyState'),undefined)
assert.deepEqual(replies.at(-1),[0x8000,1])
session.keys.clear()
assert.equal(host.invokeFast('user32.dll!GetAsyncKeyState'),undefined)
assert.deepEqual(replies.at(-1),[0,1])

args(0,address,0)
await host.invoke('dsound.dll!#1')
const device=host.get(address)
host.put(address+8,16384)
host.put(address+16,0)
args(device,address,address+32,0)
await host.invoke('DS!3')
const buffer=host.get(address+32)
args(buffer,0,0,1)
await host.invoke('DSB!12')
clock+=10
args(buffer,address+40,address+44)
assert.equal(host.invokeFast('DSB!4'),undefined)
assert.equal(host.get(address+40),880)
assert.equal(host.get(address+44),1760)
assert.equal(host.invokeFast('DSB!9'),undefined)
assert.equal(host.get(address+40),5)

args(0,0,0)
await host.invoke('kernel32.dll!CreateMutexA')
const mutex=replies.at(-1)[0],caller=host.pool.current
args(mutex,0)
const waiting=host.invokeFast('kernel32.dll!WaitForSingleObject')
assert.ok(waiting instanceof Promise)
await waiting
assert.notEqual(host.pool.current,caller)
await host.invokeFast(slice)
assert.equal(host.pool.current,caller)
assert.deepEqual(replies.at(-1),[0,2])
assert.equal(host.invokeFast('kernel32.dll!ReleaseMutex'),undefined)
assert.deepEqual(replies.at(-1),[1,1])
console.log('Clock, key, sound polling and mutex scheduling OK')
