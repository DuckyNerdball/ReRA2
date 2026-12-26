import {onlineRoom} from './online-room.mjs'
import {matchSession} from './match-session.mjs'
import {lockstep} from './lockstep.mjs'
import {launch} from './launcher.mjs'
import {run} from './runtime.mjs'
import {browserStore,preferences} from './files.mjs'
import {observer} from './observe.mjs'
import {rngState} from './sim-rng.mjs'

async function hash(value) {
  const bytes=new TextEncoder().encode(JSON.stringify(value))
  return new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)).toHex()
}
export async function verify(game,seeds,fixture,campaign) {
  const index=await (await fetch('/versions.json')).json()
  const build=index[game].workingSet,map=await hash([index[game].saves.content,campaign.map])
  const config={game,build,map,rules:await hash([campaign,seeds]),mods:[],players:['host','guest'],
    seed:seeds[1],first:1,delay:1}
  const rooms=[],clients=[],sessions=[],history=[[],[]],signals=[],boxes=[],syncs=[]
  let failure,phase='init'
  const fail=e=>{failure??=e.message??e}
  async function until(label,test) {
    phase=label
    const end=performance.now()+150000
    while(!test()){
      const error=failure||boxes.find(b=>b.querySelector('p'))?.querySelector('p').textContent
      if(error||performance.now()>end)throw Error([phase,error||'timeout',...history.map(h=>h.length),...boxes.map(b=>b.dataset.event)].join(' '))
      await new Promise(r=>setTimeout(r,20))
    }
  }
  function join(i,session) {
    clients[i]=onlineRoom({game,build,map,name:config.players[i],session,
      openPeer:()=>new RTCPeerConnection({iceServers:[]}),
      onRoom:m=>{
        rooms[i]=m
        if(m.op==='start')sessions[i]=matchSession(m,config,{
          send:(to,bytes)=>clients[i].send(to,bytes),onStart(){},onError:fail,
          apply:batch=>syncs[i].apply(batch)
        })
      },onEnd:fail,onState:(state,seat)=>sessions[i]?.state(state,seat),
      receive:(bytes,from)=>sessions[i].receive(bytes,from)})
  }
  async function start(i) {
    const controller=signals[i]=new AbortController(),signal=controller.signal
    const store=await browserStore((await navigator.storage.getDirectory()).getDirectoryHandle('seat'+i,{create:true}))
    await preferences(store,{resolution:'1024x768',music:0,effects:0})
    const box=boxes[i]=document.createElement('div')
    box.style.cssText='width:480px;height:360px;display:inline-block'
    document.body.append(box)
    const read=observer(game)
    let actors
    const sync=syncs[i]=lockstep({game,seat:i,seeds,signal,submit:sessions[i].submit,
      validTarget:(actor,op,target)=>actors[actor.seat]===actor.id&&
        (op==='deploy'&&target===0||actor.seat===0&&op==='move'&&target===fixture.target),
      inspect({frame,control,host,pending}){
        const {get}=host
        const [, ...groups]=read(get)
        const roster=control.roster()
        actors??=[0,1].map(seat=>[...roster.values()].find(u=>u.seat===seat&&u.health===1000)?.id)
        if(!actors.every(Boolean))throw Error('missing MCV '+JSON.stringify([...roster.values()].slice(0,4)))
        const rng=rngState(game,get)
        const objects=groups.map((list,k)=>list.map(v=>k===3?[v[1],v[3]]:v.slice(1,5)))
        const row={frame,hash:hash([objects,rng]),actors:actors.map(id=>roster.get(id))}
        if(frame===fixture.deploy||frame===fixture.end) {
          row.bases=[]
          for(const [p,health,x,y] of groups[2]) {
            const seat=get(get(p+(game==='yuri'?0x21c:0x1b4))+0x30)
            if(seat<2)row.bases.push({seat,id:get(p+16),x,y,health})
          }
        }
        history[i].push(row)
        if(i===0&&fixture.target&&frame===5)pending.push({op:'move',unit:actors[0],target:fixture.target})
        if(frame===fixture.deploy)pending.push({op:'deploy',unit:actors[i],target:0})
      }})
    const play=Object.assign(opts=>run({...opts,sync}),{prepareAudio:run.prepareAudio})
    await launch({id:game,index,store,signal,run:play,container:box,campaign,options(){}})
  }
  try {
    join(0)
    await until('create',()=>rooms[0])
    join(1,rooms[0].scope.session)
    await until('join',()=>rooms[1]&&rooms[0].players.length===2)
    clients.forEach(c=>c.ready(true))
    await until('ready',()=>rooms.every(r=>r.players.every(p=>p.ready)))
    clients[0].start()
    await until('agree',()=>sessions.length===2&&sessions[0]?.phase==='playing'&&sessions[1]?.phase==='playing')
    await Promise.all([start(0),start(1)])
    await until('simulation',()=>sessions.every(s=>s.frame>fixture.end))
    const stats=(await Promise.all(clients.map(c=>c.stats()))).flat()
    const rows=history.map(h=>h.slice(0,fixture.end))
    for(const row of rows.flat())row.hash=await row.hash
    const diff=rows[0].findIndex((r,i)=>JSON.stringify(r)!==JSON.stringify(rows[1][i]))
    if(diff!==-1)throw Error('divergence '+(diff+1)+' '+JSON.stringify(rows.map(h=>h[diff])))
    return {game,build,frames:fixture.end,initial:rows[0][0].actors,bases:rows[0].at(-1).bases,
      simulation:await hash(rows[0]),paths:stats.map(s=>[s.localType,s.remoteType])}
  } finally {signals.forEach(c=>c.abort());clients.forEach(c=>c.close())}
}
