import assert from 'node:assert/strict'
import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const mf=new Miniflare({
  cf:false,modules:true,host:'127.0.0.1',compatibilityDate:'2025-09-01',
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
  return {id:(await next('hello')).id,send,next}
}
try {
  assert.equal((await request(undefined,path,'https://other.test')).status,403)
  assert.equal((await request(undefined,path.replace('/lan/','/online/'))).status,404)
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
  clients[0].close()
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
