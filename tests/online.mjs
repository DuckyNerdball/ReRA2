import assert from 'node:assert/strict'
import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
const {Miniflare,Response}=createRequire(import.meta.url)('miniflare')
const calls=[]
let gate,invalid=false
async function issued(n){
  for(let i=0;i<100&&calls.length<n;i++)await new Promise(r=>setTimeout(r,10))
  assert.equal(calls.length,n)
}
const mf=new Miniflare({
  bindings:{TURN_ACCOUNT_ID:'c'.repeat(32),TURN_ANALYTICS_TOKEN:'read',TURN_KEY_ID:'mock',TURN_KEY_API_TOKEN:'test'},
  async outboundService(req) {
    if(req.url==='https://api.cloudflare.com/client/v4/graphql')
      return Response.json({data:{viewer:{accounts:[{turn:[],sfu:[]}]}}})
    const id=calls.push([req.url,req.method,req.headers.get('Authorization'),await req.json()])
    await gate
    return Response.json({iceServers:[
      {urls:'stun:example.test'},
      {urls:['stun:example.test','turn:turn.cloudflare.com:53?transport=udp','turn:example.test','turns:example.test'],
        username:'user'+id,credential:invalid && id%2?'':'password'+id,extra:'ignored'}
    ]})
  },
  cf:false,modules:true,script:readFileSync(new URL('../worker/online.mjs',import.meta.url),'utf8')+`
    // Advance the seat's cooldown without waiting a minute between mock attempts.
    export class TestRoom extends Room {
      handle(p,m,creator) {
        if (m.op==='expire') {
          this.members[1].expires=0
          p.ws.send('{"op":"expired"}')
          return
        }
        if (m.op==='advance') {
          this.members[1].nextRelay-=60000
          return
        }
        super.handle(p,m,creator)
      }
      async relay(host,...args) {
        await super.relay(host,...args)
        host.ws.send('{"op":"done"}')
      }
    }
  `,
  compatibilityDate:'2025-09-01',host:'127.0.0.1',
  durableObjects:{DIRECTORY:'Directory',ROOM:'TestRoom',TURN_BUDGET:'TurnBudget'}
})
const origin='https://online.test',build='b'.repeat(64),map='a'.repeat(64)
const path=origin+'/online/v1/ra2/'+build+'/'
const request=(action,base=path)=>mf.dispatchFetch(base+action,{headers:{Origin:origin,Upgrade:'websocket','CF-Connecting-IP':'192.0.2.1'}})
const rooms=async(base=path)=>(await (await mf.dispatchFetch(base+'list',{headers:{Origin:origin}})).json()).rooms
async function list(count) {
  for (let i=0;i<50;i++) {
    const rows=await rooms()
    if (rows.length===count) return rows
    await new Promise(resolve=>setTimeout(resolve,20))
  }
  assert.fail('directory timeout')
}
async function connect(action,name,capacity) {
  const {webSocket:ws}=await request(action)
  const queue=[],waiting=[]
  ws.addEventListener('message',({data})=>{
    const msg=JSON.parse(data)
    if (waiting.length) waiting.shift()(msg)
    else queue.push(msg)
  })
  ws.accept()
  const send=(op,fields)=>ws.send(JSON.stringify({op,...fields}))
  send(action==='create'?'create':'join',{name,...(action==='create'?{map,capacity}:{})})
  return {send,ws,assertEmpty:()=>assert.equal(queue.length,0),async next(op='room') {
    const m=queue.shift()||await new Promise((resolve,reject)=>{
      const timer=setTimeout(()=>reject(Error('timeout '+op)),2000)
      waiting.push(value=>{clearTimeout(timer);resolve(value)})
    })
    assert.equal(m.op,op)
    return m
  }}
}
try {
  assert.equal((await mf.dispatchFetch(path+'list')).status,403)
  const local={'Sec-Fetch-Site':'same-origin'}
  assert.equal((await mf.dispatchFetch(path+'list',{headers:local})).status,200)
  assert.equal((await mf.dispatchFetch(path+'list',{headers:{...local,Origin:'https://other.test'}})).status,403)
  assert.equal((await mf.dispatchFetch(path+'create',{headers:local})).status,403)
  const download='http://127.0.0.1:8941'
  const allowed=await mf.dispatchFetch(path+'list',{headers:{Origin:download}})
  assert.equal(allowed.status,200)
  assert.equal(allowed.headers.get('Access-Control-Allow-Origin'),download)
  assert.equal(allowed.headers.get('Vary'),'Origin')
  assert.equal(allowed.headers.has('Access-Control-Allow-Credentials'),false)
  for(const Origin of ['null','http://127.0.0.1:8940','http://127.0.0.1:8942','http://localhost:8941','https://other.test']){
    const denied=await mf.dispatchFetch(path+'list',{headers:{Origin}})
    assert.equal(denied.status,403)
    assert.equal(denied.headers.has('Access-Control-Allow-Origin'),false)
    assert.equal((await mf.dispatchFetch(path+'create',{headers:{Origin,Upgrade:'websocket'}})).status,403)
  }
  const duelHost=await connect('create','Duel',2)
  const duel=(await duelHost.next()).scope.session
  const duelGuest=await connect(duel,'Guest')
  await Promise.all([duelHost.next(),duelGuest.next()])
  const extra=await connect(duel,'Third')
  await extra.next('error')
  extra.ws.close()
  duelHost.send('leave')
  await list(0)
  const a=await connect('create','A'),b=await connect('create','B')
  const {scope:{session}}=await a.next()
  await b.next()
  await list(2)
  for (const base of [path.replace('ra2','yuri'),path.replace(build,map)]) {
    assert.deepEqual(await rooms(base),[])
    assert.equal((await request(session,base)).status,404)
  }
  const c=await connect(session,'C')
  const both=op=>Promise.all([a.next(op),c.next(op)])
  const [,joined]=await both()
  assert.equal(joined.seat,1)
  let revision=joined.scope.revision
  const value='v=0\r\nm=application 9 UDP/DTLS/SCTP webrtc-datachannel\r\n'
  const offer={revision,to:1,generation:0,value}
  a.send('offer',offer)
  assert.equal((await c.next('offer')).seat,0)
  c.send('answer',{...offer,to:0})
  assert.equal((await a.next('answer')).seat,1)
  c.send('ice',{...offer,to:0,value:{candidate:'candidate:1',sdpMid:'0',sdpMLineIndex:0}})
  await a.next('ice')
  for (const op of ['input','batch','digest','chat','offer']) {
    c.send(op,offer)
    await c.next('error')
  }
  a.send('offer',offer)
  await a.next('error')
  async function ready() {
    for (const p of [a,c]) {
      p.send('ready',{revision,ready:true})
      await both()
    }
  }
  await ready()
  const options={speed:0,credits:7500,units:0,shortGame:false,redeploy:false,crates:true,superWeapons:true}
  c.send('options',{revision,options})
  await c.next('error')
  for(const bad of [{speed:7},{units:-1},{credits:5001},{credits:50000},{units:1.5},{speed:false},{shortGame:1},{superWeapons:'yes'},{crates:null},{redeploy:undefined},{extra:1}]){
    a.send('options',{revision,options:{...options,...bad}})
    await a.next('error')
  }
  a.send('options',{revision,options})
  for(const m of await both()){
    assert.deepEqual(m.options,options)
    assert.equal(m.scope.revision,revision+1)
    assert(m.players.every(p=>!p.ready))
  }
  a.send('options',{revision,options})
  await a.next('error')
  revision++
  await ready()
  a.send('map',{revision,map:build})
  const [updated]=await both()
  assert(updated.players.every(p=>!p.ready))
  c.send('ready',{revision,ready:true})
  await c.next('error')
  revision=updated.scope.revision
  a.send('start',{revision})
  await a.next('error')
  const relay={revision,to:1,generation:0,reason:'failed'}
  a.send('offer',{...offer,revision})
  await c.next('offer')
  a.send('relay',relay)
  await a.next('error')
  await ready()
  a.send('start',{revision})
  for(const m of await both('start'))assert.deepEqual(m.options,options)
  for(const player of [a,c]){
    player.send('ping')
    assert.deepEqual(await player.next('pong'),{op:'pong'})
  }
  a.assertEmpty()
  c.assertEmpty()
  assert.equal((await list(1))[0].host,'B')
  assert.equal((await request(session)).status,404)
  c.send('relay',{...relay,to:0})
  await c.next('error')
  for (const bad of [{revision:0},{to:0},{to:2},{generation:1},{reason:'renew'},{reason:'disconnected'},{ttl:999}]) {
    a.send('relay',{...relay,...bad})
    await a.next('error')
  }
  assert.equal(calls.length,0)
  let release
  gate=new Promise(resolve=>{release=resolve})
  a.send('relay',relay)
  a.send('relay',relay)
  await a.next('error')
  release()
  const [host,guest]=await both('relay')
  await a.next('done')
  const expected={op:'relay',session,revision,generation:1,ttl:600}
  for (const [msg,seat] of [[host,1],[guest,0]]) {
    const {iceServers,...info}=msg
    assert.deepEqual(info,{...expected,seat})
    assert.deepEqual(iceServers,[{urls:['turn:example.test','turns:example.test'],
      username:iceServers[0].username,credential:iceServers[0].credential}])
  }
  assert.notEqual(host.iceServers[0].credential,guest.iceServers[0].credential)
  assert.equal(calls.length,2)
  for (const call of calls) assert.deepEqual(call,[
    'https://rtc.live.cloudflare.com/v1/turn/keys/mock/credentials/generate-ice-servers',
    'POST','Bearer test',{ttl:600}])
  a.send('relay',relay)
  await a.next('error')
  a.send('offer',{...offer,revision,generation:1})
  await c.next('offer')
  a.send('relay',{...relay,generation:1})
  await a.next('error')
  a.send('relay',{...relay,generation:1,reason:'renew'})
  assert.deepEqual(await a.next('relay-error'),{op:'relay-error',session,revision,seat:1,generation:2})
  assert.deepEqual(await c.next('relay-error'),{op:'relay-error',session,revision,seat:0,generation:2})
  assert.equal(calls.length,2)
  await a.next('done')
  const renew={...relay,generation:1,reason:'renew'}
  a.send('advance')
  a.send('relay',renew)
  for (const msg of await both('relay')) assert.equal(msg.generation,2)
  await a.next('done')

  // A newer direct offer supersedes both outstanding credential requests.
  a.send('offer',{...offer,revision,generation:3})
  await c.next('offer')
  gate=new Promise(resolve=>{release=resolve})
  a.send('advance')
  a.send('relay',{...relay,generation:3,reason:'timeout'})
  await issued(6)
  a.send('offer',{...offer,revision,generation:4})
  await c.next('offer')
  release()
  await a.next('done')

  // If only one credential is usable, neither participant receives it.
  invalid=true
  a.send('advance')
  a.send('relay',{...relay,generation:4})
  assert.deepEqual(await a.next('relay-error'),{op:'relay-error',session,revision,seat:1,generation:5})
  assert.deepEqual(await c.next('relay-error'),{op:'relay-error',session,revision,seat:0,generation:5})
  await a.next('done')
  assert.equal(calls.length,8)
  a.send('offer',{...offer,revision,generation:5})
  await c.next('offer')
  invalid=false
  gate=new Promise(resolve=>{release=resolve})
  a.send('advance')
  a.send('relay',{...relay,generation:5})
  await issued(10)
  a.send('expire')
  await a.next('expired')
  release()
  await a.next('done')
  assert.equal(calls.length,10)
  a.send('relay',{...relay,generation:5})
  await a.next('error')
  const closed=new Promise(resolve=>a.ws.addEventListener('close',resolve))
  c.send('leave')
  await closed
  c.assertEmpty()
  b.send('ready',{revision:1,ready:true})
  assert.equal((await b.next()).players.length,1)
  b.send('leave')
  await list(0)
  console.log('F3 online rooms and W2 mock TURN OK')
} finally { await mf.dispose() }
