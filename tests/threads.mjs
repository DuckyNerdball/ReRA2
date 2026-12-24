import assert from 'node:assert/strict'
import {scheduler} from '../web/threads.mjs'

let clock=0, args=[], selected=0, heap=1024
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
  selectThread(slot) { selected=slot },
  reply(v,n) { returns[selected]=[v,n] }
}
const pool=scheduler(x,{arg:i=>args[i],mem:new Uint8Array(64<<20),get,put,
  alloc:n=>(heap+=n),mutexes:new Map(),str:()=>'',session:{named:new Map(),
  now:()=>clock,delay:async ms=>{clock+=ms}}})
function call(name,...values) {
  args=values
  pool.dispatch(name)
  return returns[selected]?.[0]
}
const tls=call('TlsAlloc')
call('TlsSetValue',tls,88)
const event=call('CreateEventA',0,0,0,0)
const h=call('CreateThread',0,4096,42,23,0,100)
assert.equal(get(100),2)
await pool.schedule()
assert.equal(call('GetCurrentThreadId'),2)
assert.equal(call('TlsGetValue',tls),0)
call('TlsSetValue',tls,77)
call('WaitForSingleObject',event,100)
await pool.schedule()
assert.equal(call('GetCurrentThreadId'),1)
assert.equal(call('TlsGetValue',tls),88)
call('SetEvent',event)
call('WaitForSingleObject',h,50)
await pool.schedule()
assert.equal(selected,1)
assert.deepEqual(returns[1],[0,2])
assert.equal(call('TlsGetValue',tls),77)
call('WaitForSingleObject',event,4)
await pool.schedule()
assert.equal(clock,4)
assert.deepEqual(returns[1],[258,2])
call('ExitThread',39)
await pool.schedule()
assert.equal(selected,0)
assert.deepEqual(returns[0],[0,2])
call('GetExitCodeThread',h,100)
assert.equal(get(100),39)
assert(pool.close(h))
assert(pool.close(event))
console.log('Thread scheduling, TLS, event reset, timeout, join OK')
