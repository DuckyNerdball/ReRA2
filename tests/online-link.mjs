import assert from 'node:assert/strict'
import {setTimeout as wait} from 'node:timers/promises'
import {onlineLink} from '../web/online-link.mjs'
import {duel,duelPreset} from '../web/online-duel.mjs'
import {encode} from '../web/protocol.mjs'

const scope={mode:'online',session:'test',revision:1}
const checkpoint=()=>({frame:77,hash:'a'.repeat(64)})
const iceServers=[{urls:['turn:turn.cloudflare.com:3478?transport=udp'],username:'test',credential:'example'}]
const relay={op:'relay',session:scope.session,revision:1,seat:1,generation:1,ttl:3600,iceServers}
class Peer extends EventTarget {
  constructor(config) { super();this.config=config;this.iceGatheringState='complete' }
  setConfiguration(config){this.config=config}
  async createOffer(opts){assert(opts.iceRestart);return {type:'offer',sdp:'test'}}
  async setRemoteDescription(sdp){this.remoteDescription=sdp}
  createDataChannel() {
    this.channel={readyState:'connecting',bufferedAmount:0,close(){},send:bytes=>{this.last=bytes}}
    return this.channel
  }
  async setLocalDescription(){this.localDescription={type:'offer',sdp:'test'}}
  close(){this.closed=true}
  change(state) {
    this.connectionState=state
    this.dispatchEvent(new Event('connectionstatechange'))
  }
  open(){this.channel.readyState='open';this.change('connected')}
  fail(){this.iceConnectionState='failed';this.oniceconnectionstatechange()}
  digest(frame=77){
    const bytes=encode({v:1,scope,type:'digest',seat:1,body:{...checkpoint(),frame}})
    this.channel.onmessage({data:bytes.buffer})
  }
}
async function host(options={}) {
  const peers=[],messages=[]
  const link=onlineLink({scope,local:0,seat:1,checkpoint,eligible:()=>true,
    openPeer:config=>{const p=new Peer(config);peers.push(p);return p},
    signal:m=>messages.push(m),receive:()=>assert.fail(),...options})
  await wait(0)
  return {peers,messages,link}
}
assert.throws(()=>onlineLink({scope:{...scope,mode:'lan'},local:0,seat:1}))
const other=await host({seat:2})
other.peers[0].open()
for(const mismatch of [false,true]) {
  const {peers,messages,link}=await host()
  const [first]=peers
  assert.deepEqual(first.config.iceServers,[{urls:'stun:stun.cloudflare.com:3478'}])
  first.open()
  first.change('disconnected')
  assert.equal(link.state,'paused')
  first.change('connected')
  assert.equal(link.state,'open')
  assert.equal(messages.length,1)
  first.fail()
  assert.equal(messages[1].reason,'failed')
  assert.equal(link.send(Uint8Array.of(1)),false)
  for(const patch of [{revision:2},{seat:2},{generation:0},{session:'other'}])
    assert.equal(await link.handle({...relay,...patch}),false)
  assert.equal(await link.handle(relay),true)
  assert.equal(first.closed,true)
  const second=peers[1]
  assert.deepEqual(second.config,{iceServers,iceTransportPolicy:'relay'})
  second.open()
  assert.equal(link.state,'checkpoint')
  assert.equal(link.send(Uint8Array.of(1)),false)
  second.digest(mismatch?76:77)
  if(mismatch)assert.equal(link.state,'checkpoint-mismatch')
  else {
    assert(link.send(Uint8Array.of(1)))
    second.fail()
    assert.equal(link.state,'relay-failed')
  }
  assert.equal(messages.filter(m=>m.op==='relay').length,1)
  assert(other.link.send(Uint8Array.of(1)))
  link.close()
}
other.link.close()
{
  const {link,peers,messages}=await host({pairing:{signHost:async(_,sdp)=>sdp}})
  assert.deepEqual(peers[0].config.iceServers,[])
  peers[0].fail()
  await wait(0)
  assert.equal(messages.at(-1).op,'offer')
  assert.equal(messages.at(-1).generation,1)
  assert(peers[1].config.iceServers[0].urls.startsWith('stun:'))
  peers[1].fail()
  assert.equal(messages.at(-1).op,'relay')
  await link.handle({...relay,op:'relay-error',reason:'budget',generation:2})
  assert.equal(link.state,'relay-budget')
}
{
  const {link,peers,messages}=await host()
  peers[0].fail()
  const timer=globalThis.setTimeout
  let renew
  try{
    globalThis.setTimeout=(fn,ms)=>ms===540000?(renew=fn,undefined):timer(fn,ms)
    await link.handle({...relay,ttl:600})
    peers[1].open()
    peers[1].digest()
    renew()
    assert.equal(messages.at(-1).reason,'renew')
    assert(link.send(Uint8Array.of(1)))
    await link.handle({...relay,generation:2,ttl:600})
    assert.equal(messages.at(-1).op,'offer')
    assert.equal(peers.length,2)
    assert(await link.handle({...relay,generation:2,op:'answer',value:'test'}))
    assert(link.send(Uint8Array.of(2)))
  }finally{globalThis.setTimeout=timer;link.close()}
}
const lost=await host({eligible:()=>false})
assert.equal(lost.link.state,'signaling-lost')
assert.equal(lost.messages.length,0)
const timeout=await host({timeout:25})
await wait(32)
assert.equal(timeout.messages.at(-1).reason,'timeout')
await timeout.link.handle({...relay,op:'relay-error'})
assert.equal(timeout.link.state,'relay-denied')
// Before the data channel opens, neither agreement nor a pending map
// transfer should replace the transport failure with its own error.
const preset=await duelPreset('yuri',{saves:{build:'test'}})
for(const [seat,map] of [[0,preset.config.map],[1,preset.config.map],[1,'f'.repeat(64)]]) {
  let hooks
  const reasons=[]
  duel(preset,{transport:options=>{hooks=options;return {close(){},send:assert.fail}},
    onRoom(){},onStart:assert.fail,onEnd:reason=>reasons.push(reason)})
  hooks.onRoom({op:'start',game:'yuri',build:preset.config.build,map,scope,seat,
    players:[{name:'host'},{name:'guest'}]})
  hooks.onState('paused',1-seat)
  hooks.onState('relay-denied',1-seat)
  hooks.onEnd('signaling-lost')
  assert.deepEqual(reasons,['relay-denied'])
}
console.log('online direct, grace, timeout, single-link fallback, checkpoint and fail-closed OK')
