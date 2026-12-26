import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
import {runChrome} from './rtc-chrome.mjs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const read=file=>readFileSync(new URL('../'+file,import.meta.url),'utf8')
const modules=Object.fromEntries(['online-room','online-link','data-channel','protocol'].map(
  name=>['/'+name+'.mjs',read('web/'+name+'.mjs')]))
const mf=new Miniflare({
  cf:false,host:'127.0.0.1',modules:true,compatibilityDate:'2025-09-01',
  durableObjects:{DIRECTORY:'Directory',ROOM:'Room'},
  outboundService:()=>{throw Error('unexpected external request')},
  script:read('worker/online.mjs').replace('export default {','const worker={')+`
    const modules=${JSON.stringify(modules)}
    export default {fetch(req,env) {
      const path=new URL(req.url).pathname
      if(path==='/')return new Response('<!doctype html><title>RTC</title>',{headers:{'Content-Type':'text/html'}})
      if(Object.hasOwn(modules,path))return new Response(modules[path],{headers:{'Content-Type':'text/javascript'}})
      return worker.fetch(req,env)
    }}`
})
async function run() {
  const {onlineRoom,listRooms}=await import('/online-room.mjs')
  const {encode,decode}=await import('/protocol.mjs')
  const build='b'.repeat(64),map='a'.repeat(64),game='yuri'
  const states=[],clients=[],messages=[],opened=new Set()
  let failure
  async function until(check,phase) {
    for(let i=0;i<300;i++) {
      if(failure)throw Error(phase+' '+failure)
      if(await check())return
      await new Promise(r=>setTimeout(r,25))
    }
    throw Error('timeout '+phase)
  }
  function join(i,session) {
    clients.push(onlineRoom({game,build,name:'p'+i,map,session,
      openPeer:()=>new RTCPeerConnection({iceServers:[]}),
      onRoom:m=>states[i]=m,onEnd:r=>{failure=r},
      onState:(state,seat)=>{if(state==='open')opened.add(i+'-'+seat);else if(state!=='connecting')failure=state},
      receive:(bytes,from)=>{
        const m=decode(bytes)
        if(from!==m.seat||m.scope.session!==states[i].scope.session)failure='wrong route'
        messages.push([i,from,m.body.frame])
      }
    }))
  }
  try {
    join(0)
    await until(async()=>states[0]&&(await listRooms(game,build))[0]?.session===states[0].scope.session,'list')
    join(1,states[0].scope.session)
    await until(()=>states[1],'join')
    join(2,states[0].scope.session)
    await until(()=>states.length===3&&states.every(m=>m.players.length===3),'roster')
    clients.forEach(c=>c.ready(true))
    await until(()=>states.every(m=>m.players.every(p=>p.ready)),'ready')
    clients[0].start()
    await until(()=>opened.size===4,'open')
    for(let frame=0;frame<32;frame++)for(const [seat,to] of [[0,1],[0,2],[1,0],[2,0]]) {
      const bytes=encode({v:1,type:'digest',scope:states[seat].scope,seat,body:{frame,hash:map}})
      if(!clients[seat].send(to,bytes))throw Error('send')
    }
    await until(()=>messages.length===128,'receive')
    for(const key of opened) {
      const frames=messages.filter(([i,from])=>key===i+'-'+from).map(m=>m[2])
      if(frames.length!==32||frames.some((frame,i)=>frame!==i))throw Error('ordering')
    }
    const stats=(await Promise.all(clients.map(c=>c.stats()))).flat()
    if(!stats.every(s=>s.localType==='host'&&s.remoteType==='host'))throw Error('path')
    return {peers:clients.length,endpoints:stats.length,ordered:messages.length}
  } finally {clients.forEach(c=>c.close())}
}
try {console.log(await runChrome('('+run+')()',(await mf.ready).href))}
finally {await mf.dispose()}
