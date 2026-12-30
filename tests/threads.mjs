import assert from 'node:assert/strict'
import {scheduler,launcherWait,ra2FrameWait} from '../web/threads.mjs'

let selections=0, reads=0, clock=0, args=[], selected=0, heap=1024
const mem=new Uint8Array(65536)
const view=new DataView(mem.buffer)
const get=p=>view.getUint32(p,true)
const put=(p,v)=>view.setUint32(p,v,true)
const returns=[]
const x={
  spawnThread(slot,id,pc,param,low,top) {
    assert.deepEqual([slot,id,pc,param],[1,2,42,23])
    assert(top>low && low>=0x3100000)
  },
  selectThread(slot) { selections++;selected=slot },
  reply(v,n) { returns[selected]=[v,n] }
}
const pool=scheduler(x,{arg:i=>args[i],mem:new Uint8Array(64<<20),get,put,
  alloc:n=>(heap+=n),mutexes:new Map(),str:()=>'',session:{named:new Map(),
  now:()=>{reads++;return clock},delay:async ms=>{clock+=ms}}})
function call(name,...values) {
  args=values
  pool.dispatch(name)
  return returns[selected]?.[0]
}
await pool.hold(8)
assert.equal(clock,8)
assert.equal(returns.length,0)
const start=clock
const tls=call('TlsAlloc')
call('TlsSetValue',tls,88)
const event=call('CreateEventA',0,0,0,0)
const h=call('CreateThread',0,4096,42,23,0,100)
assert.equal(get(100),2)
await pool.schedule()
assert.equal(call('GetCurrentThreadId'),2)
assert.equal(call('TlsGetValue',tls),0)
call('TlsSetValue',tls,77)
const before=reads
call('WaitForSingleObject',event,0xffffffff)
await pool.schedule()
await pool.schedule(true)
assert.equal(reads,before)
// A sleeping worker cannot consume the main thread's quantum. When
// signaled, write the pending wait result on the worker's stack only.
const count=selections
const prior=returns[0]
pool.current.ticks=31
assert.equal(pool.slice(),undefined)
assert.equal(pool.current.ticks,0)
assert.equal(selections,count)
assert.equal(returns[0],prior)
const blocked=pool.threads.filter(t=>t.poll)
assert.equal(launcherWait(blocked,100),null)
assert.equal(launcherWait(pool.threads,Infinity),null)
const waiting=launcherWait(blocked,Infinity)
assert(waiting.has(pool.lookup(event)))
assert(!waiting.has(pool.lookup(h)))
assert(!waiting.has({...pool.lookup(event)}))
assert.equal(call('GetCurrentThreadId'),1)
assert.equal(call('TlsGetValue',tls),88)
call('SetEvent',event)
const signalReply=returns[0]
await pool.slice()
assert.equal(selected,1)
assert.deepEqual(returns[1],[0,2])
assert.equal(returns[0],signalReply)
assert.equal(pool.lookup(event).signaled,false)
call('Sleep',2)
const sleepReply=returns[1]
assert.deepEqual(sleepReply,[0,1])
await pool.schedule()
assert.equal(selected,0)
assert.equal(pool.slice(),undefined)
clock+=2
await pool.slice()
assert.equal(selected,1)
await pool.slice()
assert.equal(selected,0)
call('WaitForSingleObject',h,50)
await pool.schedule()
assert.equal(selected,1)
assert.equal(returns[1],sleepReply)
assert.equal(call('TlsGetValue',tls),77)
call('WaitForSingleObject',event,4)
await pool.schedule()
assert.equal(clock-start,6)
assert.deepEqual(returns[1],[258,2])
call('ExitThread',39)
await pool.schedule()
assert.equal(selected,0)
assert.deepEqual(returns[0],[0,2])
call('GetExitCodeThread',h,100)
assert.equal(get(100),39)
assert(pool.close(h))
const second=call('CreateEventA',0,0,1,0)
put(104,event)
put(108,second)
async function waitMany(count,all,expected){
  call('WaitForMultipleObjects',count,104,all,0)
  await pool.schedule()
  assert.deepEqual(returns[0],[expected,4])
}
await waitMany(2,1,258)
await waitMany(2,0,1)
call('SetEvent',event)
await waitMany(1,1,0)
await waitMany(1,0,258)
call('SetEvent',second)
call('SetEvent',event)
await waitMany(2,1,0)
await waitMany(2,0,258)
assert(pool.close(second))
assert(pool.close(event))
console.log('Thread scheduling, TLS, event reset, timeout, join OK')

// Handle numbers are local. A private child event may have exactly the
// same handle as the launcher's named event.
const shared={named:new Map(),now:()=>0}
function processPool(){
  let handle=1024,values,result
  const vm={selectThread(){},reply(v){result=v}}
  const cpu=scheduler(vm,{session:shared,mem,get,put,mutexes:new Map(),str:()=>'ready',
    alloc:()=>handle++,arg:i=>values[i]})
  return {cpu,call(name,...args){values=args;cpu.dispatch(name);return result}}
}
const launcher=processPool(),game=processPool()
const ready=launcher.call('CreateEventA',0,0,0,1)
const local=game.call('CreateEventA',0,0,0,0)
const other=game.call('OpenEventA',0,0,1)
assert.equal(ready,local)
assert.notEqual(ready,other)
launcher.call('WaitForSingleObject',ready,0xffffffff)
let wakes=0
shared.idle=async (threads,deadline)=>{
  assert.equal(++wakes,1)
  const set=launcherWait(threads,deadline)
  game.call('SetEvent',local)
  assert(!set.has(game.cpu.lookup(local)))
  assert(set.has(game.cpu.lookup(other)))
  game.call('SetEvent',other)
  return true
}
await launcher.cpu.schedule()
assert.equal(wakes,1)
assert.equal(game.cpu.lookup(other).signaled,false)
console.log('Shared launcher event and private handle collision OK')

// The RA2 main thread should yield at most once in the measured frame.
// Do not count offscreen work or a worker's blit.
{
  const values=new Map([[0,0x69a436],[4,0x53fff3],[0x839990,10],[0x839998,2],[0xa40b18,2],[0xa3d298,0]])
  const session={now:()=>170,inBattle:()=>true}
  const current={slot:0}
  let surface=1
  const host={get:p=>values.get(p),arg:()=>surface,pool:{current},dd:{isPrimary:id=>id===1}}
  const pace=ra2FrameWait(host,{stack:()=>0},session)
  globalThis.document={hidden:false}
  const arm=()=>pace('winmm.dll!timeGetTime')
  const draw=()=>pace('DDS!32')
  assert.equal(draw(),undefined)
  arm()
  current.slot=1
  assert.equal(draw(),undefined)
  current.slot=0
  surface=2
  assert.equal(draw(),undefined)
  surface=1
  assert.equal(pace('DDS!7'),undefined)
  assert.equal(draw(),188)
  assert.equal(draw(),undefined)
  arm()
  draw()
  values.set(0,0x540616)
  arm()
  assert.equal(draw(),undefined)
  values.set(0,0x69a436)
  for (const [key,value] of [[4,0],[0x839990,8],[0x839990,12],[0x839998,1],[0xa40b18,3],[0xa3d298,1]]) {
    const saved=values.get(key)
    values.set(key,value)
    arm()
    draw()
    assert.equal(draw(),undefined)
    values.set(key,saved)
  }
  for (const [object,key,value] of [[session,'inBattle',()=>false],[session,'dialogOpen',true],[document,'hidden',true]]) {
    const saved=object[key]
    object[key]=value
    arm()
    draw()
    assert.equal(draw(),undefined)
    object[key]=saved
  }
  delete globalThis.document
}
