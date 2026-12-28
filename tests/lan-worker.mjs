import assert from 'node:assert/strict'
import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const mf=new Miniflare({
  bindings:{LAN_ORIGINS:'http://127.0.0.1:8940'},cf:false,modules:true,host:'127.0.0.1',compatibilityDate:'2025-09-01',
  script:readFileSync(new URL('../worker/lan.mjs',import.meta.url),'utf8')+`
    export class TestDiscovery extends Discovery {
      handle(p,m,now) {
        if(m.op==='advance') {
          this.expire(now+m.ms)
          return p.ws.send('{"op":"advanced"}')
        }
        return super.handle(p,m,now)
      }
    }`,
  durableObjects:{DISCOVERY:'TestDiscovery'}
})
const origin='https://lan.test'
const path=origin+'/lan/v1/ra2/'+'a'.repeat(64)
const request=(ip='192.0.2.1',url=path,from=origin)=>mf.dispatchFetch(url,
  {headers:{Origin:from,Upgrade:'websocket','CF-Connecting-IP':ip}})
const clients=[]
async function connect(...args) {
  const {webSocket:ws}=await request(...args)
  clients.push(ws)
  const queue=[],waiting=[]
  ws.addEventListener('message',({data})=>{
    const m=JSON.parse(data)
    if(waiting.length)waiting.shift()(m)
    else queue.push(m)
  })
  ws.accept()
  const send=(op,fields)=>ws.send(JSON.stringify({op,...fields}))
  async function next(op) {
    const m=queue.shift()||await new Promise((resolve,reject)=>{
      const timer=setTimeout(()=>reject(Error('timeout '+op)),2000)
      waiting.push(value=>{clearTimeout(timer);resolve(value)})
    })
    assert.equal(m.op,op)
    return m
  }
  return {close:()=>ws.close(),id:(await next('hello')).id,send,next}
}
try {
  assert.equal((await request(undefined,path,'https://other.test')).status,403)
  assert.equal((await request(undefined,path.replace('/lan/','/online/'))).status,404)
  const ipv6=await connect('2001:db8:0:1::1',path,'http://127.0.0.1:8940')
  ipv6.send('host')
  await ipv6.next('list')
  for(const [ip,ids] of [['2001:db8:0:1::2',[ipv6.id]],['2001:db8:0:2::1',[]]]) {
    const browser=await connect(ip)
    browser.send('list')
    assert.deepEqual((await browser.next('list')).ids,ids)
  }
  const host=await connect(),guest=await connect(),other=await connect()
  host.send('host')
  await host.next('list')
  guest.send('list')
  assert.deepEqual(await guest.next('list'),{op:'list',ids:[host.id]})
  for(const args of [['192.0.2.2'],[undefined,path.replace('ra2','yuri')],[undefined,path.slice(0,-1)+'b']]) {
    const isolated=await connect(...args)
    isolated.send('list')
    assert.deepEqual((await isolated.next('list')).ids,[])
  }
  const sdp='v=0\r\nm=application 9 UDP/DTLS/SCTP webrtc-datachannel\r\na=candidate:1 1 udp 1 peer.local 4000 typ host\r\n'
  for(const m of [{op:'input',frame:1},{op:'host',title:'private'},{op:'offer',id:host.id,sdp:sdp.replace('host','relay')}]) {
    guest.send(m.op,m)
    await guest.next('error')
  }
  for(const expire of [true,false]) {
    guest.send('offer',{id:host.id,sdp})
    const {id}=await host.next('offer')
    other.send('answer',{id,sdp})
    await other.next('error')
    if(expire){
      host.send('advance',{ms:21000})
      await host.next('advanced')
    }
    host.send('answer',{id,sdp})
    if(expire)await host.next('error')
    else assert.deepEqual(await guest.next('answer'),{op:'answer',id:host.id,sdp})
  }
  const mapped=sdp.replace('peer.local','203.0.113.2').replace('typ host','typ srflx raddr 0.0.0.0 rport 0')
  for(const [stun,value] of [[undefined,mapped],[true,mapped.replace('srflx','relay')]]){
    guest.send('offer',{id:host.id,stun,sdp:value})
    await guest.next('error')
  }
  guest.send('offer',{id:host.id,stun:true,sdp:mapped})
  const fallback=await host.next('offer')
  assert.equal(fallback.stun,true)
  host.send('answer',{id:fallback.id,sdp:mapped})
  await host.next('error')
  host.send('answer',{id:fallback.id,stun:true,sdp:mapped})
  assert.deepEqual(await guest.next('answer'),{op:'answer',id:host.id,sdp:mapped,stun:true})
  // Different proxy exits never see each other's list or target a known host
  // directly. Only an expiring ticket can carry an mDNS-only offer and answer.
  const split=await connect('2001:db8:7::1'),stranger=await connect('192.0.2.3')
  host.send('host-mdns')
  await host.next('list')
  split.send('list')
  assert.deepEqual((await split.next('list')).ids,[])
  const masked=sdp.replace('peer.local',crypto.randomUUID()+'.local')
  split.send('offer',{id:host.id,sdp:masked})
  await split.next('error')
  split.send('nearby')
  const ticket=(await split.next('nearby')).id
  assert.notEqual(ticket,host.id)
  for(const id of [ticket,host.id]){
    split.send('offer',{id,stun:true,sdp:mapped})
    await split.next('error')
  }
  stranger.send('offer',{id:ticket,sdp:masked})
  await stranger.next('error')
  for(const invalid of [sdp,sdp.replace('peer.local','192.168.0.1'),
    masked.replace('typ host','typ host raddr 10.0.0.1 rport 444'),
    masked+'c=IN IP4 10.0.0.2\r\n',masked+'\na=candidate:1 1 udp 1 10.0.0.1 444 typ host\r\n']) {
    split.send('offer',{id:ticket,sdp:invalid})
    await split.next('error')
  }
  split.send('offer',{id:ticket,sdp:masked})
  const offer=await host.next('offer')
  assert.equal(offer.mdns,ticket)
  assert.equal(offer.sdp,masked)
  host.send('answer',{id:offer.id,sdp})
  await host.next('error')
  host.send('answer',{id:offer.id,sdp:masked})
  assert.deepEqual(await split.next('answer'),{op:'answer',id:ticket,sdp:masked})
  split.send('offer',{id:ticket,sdp:masked})
  await split.next('error')
  host.close()
  for(let i=0;i<20;i++){
    guest.send('list')
    if(!(await guest.next('list')).ids.length)break
    assert.ok(i<19)
  }
  console.log('LAN candidate isolation, directed signaling, timeout and removal OK')
} finally {
  for(const ws of clients)if(ws.readyState===1)ws.close()
  await mf.dispose()
}
