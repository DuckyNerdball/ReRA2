import assert from 'node:assert/strict'
import {matchSession} from '../web/match-session.mjs'
const hash='1'.repeat(64),players=['blue','red']
const config={game:'ra2',build:hash,map:hash,rules:hash,players,mods:[],seed:3,first:1,delay:2}
const room={op:'start',scope:{mode:'online',session:'test',revision:1},
  game:'ra2',build:hash,map:hash,players:players.map(name=>({name}))}
for(const mismatch of ['rules','options',false]){
  const messages=[],errors=[],batches=[]
  let writable=true
  const sessions=players.map((_,seat)=>matchSession({...room,seat},
    mismatch==='options'?{...config,options:{speed:4,credits:7500,units:0,shortGame:true,redeploy:true,crates:!!seat,superWeapons:false}}:
      seat&&mismatch?{...config,rules:'2'.repeat(64)}:config,{
      send:(to,bytes)=>{
        if(!writable)return false
        messages.push({to,bytes,seat})
        return true
      },onStart(){},onError:e=>errors.push(e.message),apply:b=>batches.push(b)
    }))
  function drain(){
    while(messages.length){
      const {to,bytes,seat}=messages.shift()
      sessions[to].receive(bytes,seat)
    }
  }
  const [a,b]=sessions
  b.state('open',0)
  a.state('open',1)
  drain()
  if(mismatch){
    assert.deepEqual(errors,['incompatible settings'])
    assert.equal(b.phase,'closed')
    assert.equal(a.phase,'joining')
  } else {
    assert.equal(a.phase,'playing')
    writable=false
    assert(b.submit(1,[]))
    assert(a.submit(1,[]))
    b.state('waiting',0)
    assert.equal(messages.length,0)
    writable=true
    b.state('open',0)
    a.state('paused',1)
    drain()
    assert.equal(a.frame,1)
    a.state('open',1)
    drain()
    assert.equal(batches.length,2)
    assert.deepEqual(batches[0],batches[1])
    assert.equal(b.frame,2)
    assert.deepEqual(errors,[])
    a.state('closed',1)
    assert(!a.submit(2,[]))
    assert.equal(a.phase,'closed')
  }
  a.close()
  b.close()
}
console.log('agreement, mismatch, backpressure, pause, close OK')

// The last seat holds the rest at the first tick. Progress, including a
// complete-looking display, must never substitute for an actual input batch.
for(const mode of ['lan','online'])for(let count=1;count<=8;count++){
  const names=Array.from({length:count},(_,i)=>'seat'+i)
  const start={...room,scope:{...room.scope,mode},players:names.map(name=>({name}))}
  const messages=[],batches=[],values=names.map(()=>names.map(()=>0))
  const peers=names.map((_,seat)=>matchSession({...start,seat},{...config,players:names},{
    send(to,bytes){messages.push({seat,to,bytes});return true},
    onLoad(i,value){values[seat][i]=value},
    onStart(){},onError(e){throw e},apply:b=>batches.push(b)
  }))
  function deliver(){
    while(messages.length){
      const {seat,to,bytes}=messages.shift()
      peers[to].receive(bytes,seat)
    }
  }
  if(count===1)peers[0].state('open',0)
  for(let i=1;i<count;i++){
    peers[i].state('open',0)
    peers[0].state('open',i)
  }
  deliver()
  for(const [i,peer] of peers.entries()){
    peer.report(21+i)
    peer.report(5)
  }
  deliver()
  for(const row of values)assert.deepEqual(row,names.map((_,i)=>21+i))
  for(const peer of peers.slice(0,-1))assert(peer.submit(1,[]))
  deliver()
  assert.equal(batches.length,0)
  for(const row of values)assert.deepEqual(row,names.map((_,i)=>i===count-1?21+i:100))
  peers.at(-1).report(100)
  deliver()
  assert.equal(batches.length,0)
  for(const row of values)assert.equal(row.at(-1),99)
  assert(peers.at(-1).submit(1,[]))
  deliver()
  assert.equal(batches.length,count)
  for(const row of values)assert(row.every(n=>n===100))
  for(const peer of peers){assert.equal(peer.frame,2);peer.close()}
}
console.log('LAN / Internet, 1–8 seats, progress relay and first tick barrier OK')

// Hold the downstream path while all seats submit the full lookahead window.
// On resume the host must drain every complete batch in order, exactly once.
for(const [mode,delay] of [['lan',2],['online',4]]) {
  const messages=[],history=[[],[]]
  const peers=players.map((_,seat)=>matchSession({...room,seat,scope:{...room.scope,mode}},{...config,delay},{
    send(to,bytes){messages.push({to,bytes,seat});return true},
    apply:b=>history[seat].push(b),onStart(){},onError:e=>{throw e}
  }))
  function drain(){
    while(messages.length){
      const {to,bytes,seat}=messages.shift()
      peers[to].receive(bytes,seat)
    }
  }
  const [a,b]=peers
  b.state('open',0)
  a.state('open',1)
  drain()
  assert(b.submit(1,[])&&a.submit(1,[]))
  drain()
  for(let f=2;f<=2+delay;f++){
    for(const peer of peers){
      assert(!peer.submit(f+1,[]))
      assert(peer.submit(f,[{op:'move',unit:1,target:f}]))
      assert(!peer.submit(f,[]))
    }
  }
  for(const peer of peers)assert(!peer.submit(3+delay,[]))
  a.state('waiting',1)
  drain()
  assert.equal(history[0].length,1)
  a.state('open',1)
  drain()
  assert.deepEqual(history[0],history[1])
  assert.equal(history[1].length,2+delay)
  for(const b of history[1].slice(1))for(const i of b.inputs)assert.equal(i.commands[0].target,b.frame)
  peers.forEach(peer=>peer.close())
}
console.log('Bounded, ordered LAN / Internet input windows and resume OK')
