import {createSession,decode} from './protocol.mjs'

// One lockstep session per participant. The lobby cannot deliver simulation input.
export function matchSession(room,config,{send,apply,onStart,onError}) {
  const {scope,seat,players}=room
  const names=players.map(p=>p.name)
  if(room.op!=='start'||config.game!==room.game||config.build!==room.build||
     config.map!==room.map||JSON.stringify(config.players)!==JSON.stringify(names))
    throw Error('room configuration changed')
  const agreed=structuredClone(config)
  const session=createSession(scope,agreed,seat)
  const host=seat===0
  const remotes=host?names.slice(1).map((_,i)=>i+1):[0]
  const connected=new Set(),ready=new Set()
  const outbox=new Map(remotes.map(i=>[i,[]]))
  let submitted,started=false,stopped=false
  function close() {
    stopped=true
    session.close()
    outbox.clear()
  }
  function fail(error) {
    if(stopped)return
    close()
    onError(error)
  }
  function flush(i) {
    const q=outbox.get(i)
    while(q.length && connected.has(i) && send(i,q[0]))q.shift()
  }
  function queue(i,bytes) {
    const q=outbox.get(i)
    if(q.length>=128)throw Error('unresponsive player')
    q.push(bytes)
    flush(i)
  }
  function broadcast(bytes) {
    const result=session.receive(bytes,0)
    for(const i of remotes)queue(i,bytes)
    return result
  }
  function advance() {
    if(connected.size!==remotes.length)return
    const batch=session.batch()
    if(batch)apply(broadcast(batch))
  }
  function receive(bytes,from) {
    if(stopped)return
    try {
      if(!outbox.has(from))throw Error('wrong sender')
      const {type}=decode(bytes)
      const result=session.receive(bytes,from)
      if(type==='room')queue(0,session.send('ready',agreed))
      if(type==='ready') {
        ready.add(from)
        if(ready.size===remotes.length) {
          broadcast(session.send('start',agreed))
          onStart()
        }
      }
      if(type==='start')onStart()
      if(type==='input')advance()
      if(type==='batch'&&result)apply(result)
      if(type==='leave')fail(Error('player left'))
    } catch(e) {fail(e)}
  }
  function state(next,i) {
    if(stopped||next==='signaling-lost'&&i===undefined)return
    try {
      if(!outbox.has(i))throw Error('unknown link')
      if(next!=='open') {
        connected.delete(i)
        if(!['waiting','paused','connecting','checkpoint'].includes(next))throw Error(next)
        return
      }
      connected.add(i)
      flush(i)
      if(host&&session.phase==='playing')advance()
      if(host&&!started&&connected.size===remotes.length) {
        started=true
        broadcast(session.send('room',agreed))
        session.receive(session.send('ready',agreed),0)
      }
    } catch(e){fail(e)}
  }
  function submit(frame,commands) {
    if(stopped||session.phase!=='playing'||frame!==session.frame||
       submitted===frame||connected.size!==remotes.length)return false
    try {
      const bytes=session.send('input',{frame,seq:frame-agreed.first,commands})
      submitted=frame
      if(host) {
        session.receive(bytes,0)
        advance()
      } else queue(0,bytes)
      return true
    } catch(e) {fail(e);return false}
  }
  return {state,receive,submit,close,get frame(){return session.frame},get phase(){return session.phase}}
}
