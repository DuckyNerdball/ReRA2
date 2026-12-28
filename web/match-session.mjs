import {createSession,decode} from './protocol.mjs'

// One lockstep session per participant. The lobby cannot deliver simulation input.
export function matchSession(room,config,{send,apply,onStart,onError,onLoad}) {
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
  let nextInput=agreed.first,started=false,stopped=false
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
    // Several frames may already be complete when the final peer resumes.
    while(!stopped && connected.size===remotes.length){
      const batch=session.batch()
      if(!batch)break
      apply(broadcast(batch))
    }
  }
  // Guests can report only their own value. The host distributes snapshots.
  // Progress never advances the simulation. Only a complete input batch can.
  const progress=names.map(()=>0)
  let lastProgress
  function distribute() {
    const bytes=session.send('loading',{values:host?progress:[progress[seat]]})
    for(const i of remotes) {
      // Coalesce updates while a peer's reliable channel drains.
      const q=outbox.get(i)
      if(lastProgress && q.at(-1)===lastProgress)q[q.length-1]=bytes
      else queue(i,bytes)
    }
    lastProgress=bytes
  }
  function update(i,percent) {
    if(percent<=progress[i])return
    progress[i]=percent
    onLoad?.(i,percent)
    // Guests send only partial progress. The host marks them ready when
    // their actual first input arrives on the authenticated seat's link.
    if(host || (i===seat && percent<100))distribute()
  }
  function report(percent) {
    if(!onLoad||stopped||session.phase!=='playing'||session.frame!==agreed.first)return
    update(seat,Math.min(percent,99))
  }
  function begin(){
    broadcast(session.send('room',agreed))
    session.receive(session.send('ready',agreed),0)
    if(!remotes.length)launch()
  }
  function launch(){
    broadcast(session.send('start',agreed))
    onStart()
  }
  function receive(bytes,from) {
    if(stopped)return
    try {
      if(!outbox.has(from))throw Error('wrong sender')
      const {type,body}=decode(bytes)
      const result=session.receive(bytes,from)
      if(type==='loading') {
        if(host)update(from,Math.min(result[0],99))
        else result.forEach((value,i)=>{if(i!==seat)update(i,value)})
      }
      if(type==='room')queue(0,session.send('ready',agreed))
      if(type==='ready') {
        ready.add(from)
        if(ready.size===remotes.length)launch()
      }
      if(type==='start')onStart()
      if(type==='input'){
        if(onLoad && body.frame===agreed.first && session.frame===agreed.first)update(from,100)
        advance()
      }
      if(type==='batch'&&result)apply(result)
      if(type==='leave')fail(Error('player left'))
    } catch(e) {fail(e)}
  }
  function state(next,i) {
    if(stopped||next==='signaling-lost'&&i===undefined)return
    try {
      if(!remotes.length&&next==='open'&&!started) {
        started=true
        return begin()
      }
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
        begin()
      }
    } catch(e){fail(e)}
  }
  function submit(frame,commands) {
    if(stopped||session.phase!=='playing'||frame!==nextInput||
       frame>session.frame+agreed.delay||connected.size!==remotes.length)return false
    try {
      if(onLoad && frame===agreed.first)update(seat,100)
      const bytes=session.send('input',{frame,seq:frame-agreed.first,commands})
      nextInput++
      if(host) {
        session.receive(bytes,0)
        advance()
      } else queue(0,bytes)
      return true
    } catch(e) {fail(e);return false}
  }
  return {state,receive,report,submit,close,get frame(){return session.frame},get phase(){return session.phase}}
}
