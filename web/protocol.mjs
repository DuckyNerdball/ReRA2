// ReRA2 match v1. One UTF-8 JSON value per reliable channel message.
// The engine adapter supports a subset of protocol commands.
export const protocolVersion=1
const limit=32768
const encoder=new TextEncoder(),decoder=new TextDecoder('utf-8',{fatal:true})
function check(ok,reason='invalid match message') {
  if (!ok) throw Error(reason)
}
const integer=max=>n=>{check(Number.isInteger(n) && n>=0 && n<=max);return n}
const uint=integer(0xffffffff),seat=integer(7)
const choice=(...allowed)=>v=>{check(allowed.includes(v));return v}
const token=s=>{check(typeof s==='string' && /^[A-Za-z0-9_-]{1,64}$/.test(s));return s}
const hash=s=>{check(typeof s==='string' && /^[a-f0-9]{64}$/.test(s));return s}
const array=(item,max,min=0)=>a=>{
  check(Array.isArray(a) && a.length>=min && a.length<=max)
  return Array.from(a,item)
}
const record=fields=>value=>{
  check(value && typeof value==='object' && !Array.isArray(value) &&
        Object.keys(value).length===Object.keys(fields).length)
  const result={}
  for (const [k,read] of Object.entries(fields)) {
    check(Object.hasOwn(value,k))
    result[k]=read(value[k])
  }
  return result
}
const scope=record({mode:choice('lan','online'),session:token,revision:uint})
const config=record({
  game:choice('ra2','yuri','mental-omega'),build:hash,rules:hash,map:hash,
  mods:array(record({id:token,digest:hash}),32),
  players:array(token,8,1),seed:uint,first:uint,delay:integer(60)
})
const command=record({op:choice('move','stop','deploy'),unit:uint,target:uint})
const commands=array(command,32)
const types={
  room:config,ready:config,start:config,
  loading:record({values:array(integer(100),8,1)}),
  input:record({frame:uint,seq:uint,commands}),
  batch:record({frame:uint,inputs:array(record({seat,seq:uint,commands}),8,1)}),
  digest:record({frame:uint,hash}),
  leave:record({})
}
function validate(message) {
  check(message?.v===protocolVersion,'unsupported protocol')
  check(typeof message.type==='string' && Object.hasOwn(types,message.type))
  return record({v:choice(protocolVersion),scope,seat,type:choice(message.type),body:types[message.type]})(message)
}
const json=JSON.stringify
export function encode(message) {
  const bytes=encoder.encode(json(validate(message)))
  check(bytes.length<=limit,'oversize')
  return bytes
}
export function decode(bytes) {
  check((bytes instanceof Uint8Array || bytes instanceof ArrayBuffer) && bytes.byteLength<=limit)
  const text=decoder.decode(bytes)
  const message=validate(JSON.parse(text))
  check(json(message)===text,'noncanonical encoding')
  return message
}

// Seat zero coordinates. Deliver each broadcast locally too. The receiving
// transport supplies the bound sender seat independently of the message.
export function createSession(room,settings,localSeat) {
  const identity=scope(room),params=config(settings),count=params.players.length
  check(localSeat===seat(localSeat) && localSeat<count)
  check(new Set(params.players).size===count)
  check(new Set(params.mods.map(m=>m.id)).size===params.mods.length)
  const ready=new Set(),pending=new Map(),digests=new Map()
  let phase='waiting',frame=params.first
  function close() {
    phase='closed'
    ready.clear()
    pending.clear()
    digests.clear()
  }
  function send(type,body={}) {
    check(phase!=='closed','closed')
    if (type==='start') check(localSeat===0 && phase==='joining' && ready.size===count,'not ready')
    if (type==='ready') {
      check(phase==='joining' && json(config(body))===json(params),'incompatible settings')
      ready.add(localSeat)
    }
    return encode({v:protocolVersion,scope:identity,seat:localSeat,type,body})
  }
  function batch() {
    check(localSeat===0 && phase==='playing','not coordinator')
    const inputs=pending.get(frame)
    if (inputs?.size!==count) return null
    return send('batch',{frame,inputs:params.players.map((_,i)=>inputs.get(i))})
  }
  function receive(bytes,from) {
    check(phase!=='closed','closed')
    const {scope:incoming,seat:sender,type,body}=decode(bytes)
    check(json(incoming)===json(identity),'wrong session or revision')
    check(from===sender && sender<count,'wrong seat')
    if (type==='leave') return close()
    if (type==='room' || type==='ready' || type==='start') {
      check(json(body)===json(params),'incompatible settings')
      if (type==='room') {
        check(sender===0 && phase==='waiting')
        phase='joining'
      } else if (type==='ready') {
        check(localSeat===0 && phase==='joining')
        ready.add(sender)
      } else {
        check(sender===0 && phase==='joining' && ready.has(localSeat) && (localSeat!==0 || ready.size===count),'not ready')
        phase='playing'
      }
      return
    }
    check(phase==='playing','not playing')
    if (type==='loading') {
      check(frame===params.first && (localSeat===0
        ? sender!==0 && body.values.length===1
        : sender===0 && body.values.length===count),'unexpected loading progress')
      return body.values
    }
    if (type==='digest') {
      check(body.frame>=params.first && body.frame<frame && frame-body.frame<=64)
      if (!digests.has(body.frame)) digests.set(body.frame,body.hash)
      if (digests.get(body.frame)!==body.hash) {
        close()
        throw Error('desync at frame '+body.frame)
      }
      return
    }
    if (type==='input') {
      check(localSeat===0 && body.frame>=params.first && body.frame-frame<64 &&
            body.seq===body.frame-params.first)
      if (body.frame<frame) return
      if (!pending.has(body.frame)) pending.set(body.frame,new Map())
      const inputs=pending.get(body.frame)
      const entry={seat:sender,seq:body.seq,commands:body.commands}
      check(!inputs.has(sender) || json(inputs.get(sender))===json(entry),'conflicting input')
      inputs.set(sender,entry)
      return
    }
    check(type==='batch' && sender===0 && body.frame>=params.first)
    if (body.frame<frame) return
    check(body.frame===frame && body.inputs.length===count &&
          body.inputs.every((v,i)=>v.seat===i && v.seq===frame-params.first),'invalid batch')
    if (localSeat===0) {
      const expected=batch()
      check(expected && json(decode(expected).body)===json(body),'incomplete batch')
    }
    pending.delete(frame)
    digests.delete(frame-64)
    frame++
    return body
  }
  return {send,receive,batch,close,get phase(){return phase},get frame(){return frame}}
}
