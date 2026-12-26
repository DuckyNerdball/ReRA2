import assert from 'node:assert/strict'
import {matchSession} from '../web/match-session.mjs'
const hash='1'.repeat(64),players=['blue','red']
const config={game:'ra2',build:hash,map:hash,rules:hash,players,mods:[],seed:3,first:1,delay:2}
const room={op:'start',scope:{mode:'online',session:'test',revision:1},
  game:'ra2',build:hash,map:hash,players:players.map(name=>({name}))}
for(const mismatch of [true,false]){
  const messages=[],errors=[],batches=[]
  let writable=true
  const sessions=players.map((_,seat)=>matchSession({...room,seat},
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
