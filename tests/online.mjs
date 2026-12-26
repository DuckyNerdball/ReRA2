import assert from 'node:assert/strict'
import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const mf=new Miniflare({
  cf:false,modules:true,script:readFileSync(new URL('../worker/online.mjs',import.meta.url),'utf8'),
  compatibilityDate:'2025-09-01',host:'127.0.0.1',
  durableObjects:{DIRECTORY:'Directory',ROOM:'Room'}
})
const origin='https://online.test',build='b'.repeat(64),map='a'.repeat(64)
const path=origin+'/online/v1/ra2/'+build+'/'
const request=(action,base=path)=>mf.dispatchFetch(base+action,{headers:{Origin:origin,Upgrade:'websocket'}})
const rooms=async(base=path)=>(await (await mf.dispatchFetch(base+'list',{headers:{Origin:origin}})).json()).rooms
async function list(count) {
  for (let i=0;i<50;i++) {
    const rows=await rooms()
    if (rows.length===count) return rows
    await new Promise(resolve=>setTimeout(resolve,20))
  }
  assert.fail('directory timeout')
}
async function connect(action,name) {
  const {webSocket:ws}=await request(action)
  const queue=[],waiting=[]
  ws.addEventListener('message',({data})=>{
    const msg=JSON.parse(data)
    if (waiting.length) waiting.shift()(msg)
    else queue.push(msg)
  })
  ws.accept()
  const send=(op,fields)=>ws.send(JSON.stringify({op,...fields}))
  send(action==='create'?'create':'join',{name,...(action==='create'?{map}:{})})
  return {send,ws,async next(op='room') {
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
  a.send('map',{revision,map:build})
  const [updated]=await both()
  assert(updated.players.every(p=>!p.ready))
  c.send('ready',{revision,ready:true})
  await c.next('error')
  revision=updated.scope.revision
  a.send('start',{revision})
  await a.next('error')
  await ready()
  a.send('start',{revision})
  await both('start')
  assert.equal((await list(1))[0].host,'B')
  assert.equal((await request(session)).status,404)
  const closed=new Promise(resolve=>a.ws.addEventListener('close',resolve))
  c.send('leave')
  await closed
  b.send('ready',{revision:1,ready:true})
  assert.equal((await b.next()).players.length,1)
  b.send('leave')
  await list(0)
  console.log('F3 online rooms OK')
} finally { await mf.dispose() }
