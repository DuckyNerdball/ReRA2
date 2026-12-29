// ReRA2 match v1. One UTF-8 JSON value per reliable channel message.
// Both transports share this schema. Engine-specific limits are checked at the queue.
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
const fields={
  game:choice('ra2','yuri','mental-omega'),build:hash,rules:hash,map:hash,
  mods:array(record({id:token,digest:hash}),32),
  players:array(token,8,1),seed:uint,first:uint,delay:integer(60)
}
const baseConfig=record(fields)
const flag=choice(true,false)
const withOptions=record({...fields,options:record({
  speed:integer(6),credits:integer(50000),units:integer(50),
  shortGame:flag,redeploy:flag,crates:flag,superWeapons:flag
})})
const config=value=>value&&Object.hasOwn(value,'options')?withOptions(value):baseConfig(value)
// Never transmit native records or allow commands to choose a house.
// Object IDs and map cells are distinct even when their numbers coincide.
const id=n=>{check(uint(n)>0);return n}
const coordinate=integer(511),index=integer(65535)
const cell=n=>{check(uint(n)<512000 && n%1000<512);return n}
const objectRef=record({id}),cellRef=record({cell})
const ref=r=>r===null?null:r?.id!==undefined?objectRef(r):cellRef(r)
const actions=new Map()
function define(names,fields){
  for(const op of names)actions.set(op,record({op:choice(op),...fields}))
}
define(['move'],{unit:id,target:cell})
define(['deploy','stop'],{unit:id,target:choice(0)})
define(['powerOn','powerOff','scatter','deployUnit','detonate','primary','repair','sell'],{unit:id})
define(['mission','formation'],{unit:id,mission:integer(31),target:ref,destination:ref,follow:ref,planned:flag})
define(['rally','planConnect'],{unit:id,target:ref})
define(['planDelete'],{target:ref})
define(['resign','planCommit','cheer'],{})
define(['ally'],{player:seat})
define(['speed'],{speed:integer(6)})
define(['sellCell'],{x:coordinate,y:coordinate})
define(['superweapon'],{weapon:index,x:coordinate,y:coordinate})
define(['animation'],{effect:integer(65536),x:integer(131071),y:integer(131071),owned:flag})
define(['build','hold','cancel','cancelAll'],{building:index})
define(['place'],{building:index,x:coordinate,y:coordinate})
const product={kind:choice('infantry','vehicle','aircraft'),naval:flag}
define(['produce','suspend','abandon','abandonAll'],{...product,index})
define(['release'],{...product,index:n=>n===-1?-1:index(n),x:integer(65535),y:integer(65535)})
export function command(value){
  const read=actions.get(value?.op)
  check(read,'unknown player order')
  const order=read(value)
  if(order.naval)check(order.kind==='vehicle')
  if(order.op==='release')check(order.x===65535&&order.y===65535 || order.x<512&&order.y<512)
  return order
}
// One batch must fit the native 128-slot queue, even with eight senders.
export const orderLimit=count=>Math.min(32,Math.floor(128/count))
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
      check(body.commands.length<=orderLimit(count),'too many orders')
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
          body.inputs.every((v,i)=>v.seat===i && v.seq===frame-params.first && v.commands.length<=orderLimit(count)),'invalid batch')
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
