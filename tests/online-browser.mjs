import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
import {runChrome} from './rtc-chrome.mjs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const read=file=>readFileSync(new URL('../'+file,import.meta.url),'utf8')
const modules=Object.fromEntries(['online-room','online-link','match-session','data-channel','protocol'].map(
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
  const {matchSession}=await import('/match-session.mjs')
  const build='b'.repeat(64),map='a'.repeat(64),game='yuri'
  const states=[],clients=[],sessions=[],history=[[],[],[]],opened=new Set()
  const config={game,build,map,rules:map,mods:[],players:['p0','p1','p2'],seed:9,first:1,delay:1}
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
      onRoom:m=>{
        states[i]=m
        if(m.op==='start')sessions[i]=matchSession(m,config,{
          send:(to,bytes)=>clients[i].send(to,bytes),
          onStart:()=>{},onError:e=>{failure=e.message},apply:body=>history[i].push(body)
        })
      },onEnd:r=>{failure=r},
      onState:(state,seat)=>{
        if(state==='open')opened.add(i+'-'+seat)
        sessions[i]?.state(state,seat)
      },
      receive:(bytes,from)=>sessions[i].receive(bytes,from)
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
    await until(()=>sessions.every(s=>s.phase==='playing'),'agreement')
    for(let frame=1;frame<=32;frame++) {
      if(!sessions[1].submit(frame,[])||!sessions[0].submit(frame,[]))throw Error('submit')
      if(sessions[0].submit(frame,[]))throw Error('duplicate')
      if(frame===1) {
        await new Promise(r=>setTimeout(r,50))
        if(sessions.some(s=>s.frame!==1))throw Error('missing input')
      }
      if(!sessions[2].submit(frame,[{op:'move',unit:3,target:frame}]))throw Error('guest')
      await until(()=>sessions.every(s=>s.frame===frame+1),'advance')
    }
    if(history.some(h=>h.length!==32||JSON.stringify(h)!==JSON.stringify(history[0])||
      h.some((b,i)=>b.frame!==i+1||b.inputs[2].commands[0].target!==i+1)))throw Error('replay')
    const stats=(await Promise.all(clients.map(c=>c.stats()))).flat()
    if(!stats.every(s=>s.localType==='host'&&s.remoteType==='host'))throw Error('path')
    return {peers:clients.length,endpoints:stats.length,batches:history.map(h=>h.length)}
  } finally {clients.forEach(c=>c.close())}
}
try {console.log(await runChrome('('+run+')()',(await mf.ready).href))}
finally {await mf.dispose()}
