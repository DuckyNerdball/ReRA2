import {pointerRoute} from './pointer-route.mjs'
import {onlineRoom} from './online-room.mjs'
import {lanTransport} from './lan-duel.mjs'
import {matchSession} from './match-session.mjs'
import {lockstep} from './lockstep.mjs'
import {launch} from './launcher.mjs'
import {run} from './runtime.mjs'
import {browserStore,preferences} from './files.mjs'
import {observer} from './observe.mjs'
import {rngState} from './sim-rng.mjs'

function pointer(box,type,x,y,right=false) {
  const canvas=box.querySelector('canvas')
  const r=canvas.getBoundingClientRect()
  canvas.dispatchEvent(new PointerEvent('pointer'+type,{
    clientX:r.left+(x+.5)*r.width/canvas.width,
    clientY:r.top+(y+.5)*r.height/canvas.height,
    pointerType:'mouse',pointerId:1,isPrimary:true,bubbles:true,
    button:type==='move'?-1:right?2:0,buttons:type==='down'?(right?2:1):0
  }))
}

// Select one GI and then all of its type (T). Exercise the actual keyboard
// handler rather than injecting one already-expanded order per unit.
function groupRoute(game,box,frame,bursts){
  const [x,y]=game==='ra2'?[180,285]:[388,245]
  for(const [at,px,py] of [[38,x,y],[180,680,460]]){
    const type={0:'move',6:'down',9:'up'}[frame-at]
    if(type)pointer(box,type,px,py)
  }
  for(const [at,key] of [[55,'T'],[75,'D'],[130,'D'],[bursts?260:215,'S']]){
    if(frame!==at&&frame!==at+3)continue
    box.querySelector('canvas').dispatchEvent(new KeyboardEvent(frame===at?'keydown':'keyup',
      {key,code:'Key'+key,keyCode:key.charCodeAt(0),bubbles:true}))
  }
}

function constructionRoute(game,seat,t,orders){
  const site=game==='ra2'?[400,191]:[198,422]
  const steps=seat?[[125,906,253],[160,906,253,true],[190,906,253,true]]:
    [[115,906,253],[170,906,253,true],[204,906,253],[760,906,253],[800,...site],[960,905,301]]
  if(orders&&!seat)steps.push([1290,905,301],[1390,360,388],[1580,955,210],[1640,908,245])
  for(const [at,x,y,right] of steps){
    const type={0:'move',6:'down',9:'up'}[t-at]
    if(type)return [type,x,y,right]
  }
}

async function hash(value) {
  const bytes=new TextEncoder().encode(JSON.stringify(value))
  return new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)).toHex()
}
export async function verify(game,seeds,fixture,campaign) {
  const index=await (await fetch('/versions.json')).json()
  const build=fixture.peerBuild??index[game].workingSet,map=await hash([index[game].saves.content,campaign.map])
  const config={game,build,map,rules:await hash([campaign,seeds]),mods:[],players:['host','guest'],
    seed:seeds[1],first:1,delay:fixture.maxDelay??fixture.delay??0}
  const rooms=[],clients=[],sessions=[],history=[[],[]],signals=[],boxes=[],syncs=[]
  const inputs=[],movement=[[],[]]
  let failure,phase='init'
  const fail=e=>{failure??=e.message??e}
  async function until(label,test) {
    phase=label
    const end=performance.now()+(fixture.construction?300000:150000)
    while(!test()){
      const error=failure||boxes.find(b=>b.querySelector('p'))?.querySelector('p').textContent
      if(error||performance.now()>end)throw Error([phase,error||'timeout',...history.map(h=>h.length),...boxes.map(b=>b.dataset.event)].join(' '))
      await new Promise(r=>setTimeout(r,20))
    }
  }
  function join(i,session,transport=onlineRoom) {
    // Hold ordered deliveries to the guest, including real move and stop
    // commands. The host must still observe the same units and RNG each tick.
    const queued=[]
    function receive(bytes,from){
      if(!i||!fixture.groupMs||!syncs[i]?.frame)return sessions[i].receive(bytes,from)
      queued.push(bytes)
      if(queued.length===1)setTimeout(()=>{
        if(!signals[i].signal.aborted)for(const data of queued.splice(0))sessions[i].receive(data,from)
      },fixture.groupMs)
    }
    clients[i]=transport({game,build,map,name:config.players[i],session,
      openPeer:()=>new RTCPeerConnection({iceServers:[]}),
      onRoom:m=>{
        rooms[i]=m
        if(m.op==='start')sessions[i]=matchSession(m,config,{
          send:(to,bytes)=>clients[i].send(to,bytes),onStart(){},onError:fail,
          apply:batch=>syncs[i].apply(batch)
        })
      },onEnd:fail,onState:(state,seat)=>sessions[i]?.state(state,seat),
      receive})
  }
  async function start(i) {
    const controller=signals[i]=new AbortController(),signal=controller.signal
    const store=await browserStore((await navigator.storage.getDirectory()).getDirectoryHandle('seat'+i,{create:true}))
    await preferences(store,{resolution:'1024x768',music:0,effects:0})
    const box=boxes[i]=document.createElement('div')
    box.addEventListener('gameexit',e=>fail(e.detail?.error??'early game exit'),{signal})
    box.style.cssText='width:480px;height:360px;display:inline-block'
    document.body.append(box)
    const read=observer(game)
    let actors
    const sync=syncs[i]=lockstep({game,seat:i,seeds,delay:fixture.delay??0,maxDelay:config.delay,signal,submit:sessions[i].submit,
      validTarget:(actor,op,target)=>fixture.group||fixture.orders||actors[actor.seat]===actor.id&&
        (op==='deploy'&&target===0||actor.seat===0&&op==='move'&&target===fixture.target),
      inspect({frame,control,host,pending}){
        if(window.framesSeen)window.framesSeen[i]=frame
        const {get}=host
        const [, ...groups]=read(get)
        const roster=control.roster()
        actors??=[0,1].map(seat=>[...roster.values()].find(u=>u.seat===seat&&u.health===1000)?.id)
        if(!actors.every(Boolean))throw Error('missing MCV '+JSON.stringify([...roster.values()].slice(0,4)))
        const rng=rngState(game,get)
        const objects=groups.map((list,k)=>list.map(v=>k===3?[v[1],v[3]]:v.slice(1,5)))
        const row={frame,hash:hash([objects,rng])}
        if(fixture.pointer)row.nextId=get(get(game==='yuri'?0xa8b230:0xa3d290)+0x214)
        row.actors=actors.map(id=>roster.get(id))
        if(frame===fixture.deploy||frame===fixture.end) {
          row.bases=[]
          for(const [p,health,x,y] of groups[2]) {
            const seat=get(get(p+(game==='yuri'?0x21c:0x1b4))+0x30)
            if(seat<2)row.bases.push({seat,id:get(p+16),x,y,health})
          }
        }
        if(fixture.group){
          const yr=game==='yuri'
          const gi=groups[0].filter(([p])=>get(get(p+(yr?0x21c:0x1b4))+0x30)===0)
          if(frame===70&&!i){
            const selected=get((yr?0xa8ecb8:0xa40c60)+16)
            if(selected!==5||gi.some(([p])=>!host.mem[p+(yr?131:119)]))
              throw Error('Expected five selected GIs, got '+selected)
          }
          // Infantry sequence 27 is deploying, 28 is the deployed idle pose.
          row.gi=gi.map(([p])=>[get(p+16),get(p+(yr?0x6c4:0x5ac))])
          if(fixture.groupMs){
            row.positions=gi.map(([,health,x,y])=>[x,y])
            if(frame>=225&&frame<=260)movement[i].push(performance.now())
          }
        }
        if(fixture.orders){
          const age=frame-fixture.deploy
          const owned=k=>groups[k].filter(([p,h])=>h>0&&get(get(p+(game==='yuri'?0x21c:0x1b4))+0x30)===i)
          const infantry=owned(0),vehicles=owned(1),buildings=owned(2)
          if(age===100||age===1850||frame===fixture.end)row.population=[groups[0].length,groups[2].length]
          if(age===1810||age===1830||age===1845){
            // A single selection can contain both infantry and vehicles. Send
            // the same destination, then attack the other seat's MCV building.
            const enemy=groups[2].find(([p])=>get(get(p+(game==='yuri'?0x21c:0x1b4))+0x30)===1-i)
            const target=get(enemy[0]+16)
            const cell=(enemy[3]>>8)*1000+(enemy[2]>>8)
            if(!infantry.length||!vehicles.length)throw Error('missing mixed selection')
            for(const [p] of [...infantry,...vehicles]){
              const unit=get(p+16)
              if(age===1810)pending.push({op:'move',unit,target:cell})
              if(age===1830)pending.push({op:'mission',unit,mission:1,target:{id:target},
                destination:null,follow:null,planned:false})
              if(age===1845)pending.push({op:'stop',unit,target:0})
            }
          }
          if(age>=1850){
            const unit=get(infantry.at(-1)[0]+16)
            const tank=get(vehicles[0][0]+16)
            const base=get(buildings[0][0]+16)
            if(age===1850)pending.push({op:'scatter',unit})
            if(age===1875)pending.push({op:'stop',unit,target:0})
            if(age===1900)pending.push({op:'mission',unit,mission:5,target:null,destination:null,follow:null,planned:false})
            if(age===1930)pending.push({op:'rally',unit:base,target:{cell:fixture.target??79134}})
            if(age===1950)pending.push({op:'repair',unit:base})
            if(age===1980)pending.push({op:'mission',unit:tank,mission:1,target:{id:get(buildings[0][0]+16)},destination:null,follow:null,planned:false})
            if(age===2010)pending.push({op:'stop',unit:tank,target:0})
            if(age===2020&&!i&&buildings.length>=3)pending.push({op:'sell',unit:get(buildings[2][0]+16)})
          }
        }
        history[i].push(row)
        if(!fixture.pointer&&i===0&&fixture.target&&frame===5)pending.push({op:'move',unit:actors[0],target:fixture.target})
        if(fixture.pointer) {
          if(fixture.group&&frame===1)pointer(box,'move',430,370)
          if(fixture.group&&!i)groupRoute(game,box,frame,fixture.groupMs)
          const event=fixture.group?null:fixture.construction&&frame>fixture.deploy
            ? constructionRoute(game,i,frame-fixture.deploy,fixture.orders) : pointerRoute(game,i,frame)
          if(event)pointer(box,...event)
          if(pending.length)inputs.push({frame,seat:i,commands:structuredClone(pending)})
        } else if(frame===fixture.deploy)pending.push({op:'deploy',unit:actors[i],target:0})
      }})
    const play=Object.assign(opts=>run({...opts,sync}),{prepareAudio:run.prepareAudio})
    await launch({id:game,index,store,signal,run:play,container:box,campaign,options(){}})
  }
  try {
    if(fixture.tabs){
      // Exercise the game ports that assisted LAN hands to the two seats.
      const {port1,port2}=new MessageChannel()
      for(const [i,port] of [port1,port2].entries()){
        const players=config.players.map((id,j)=>({id,me:i===j,host:!j}))
        const room={session:'construction',revision:1,build,players}
        join(i,room.session,lanTransport(room,null,()=>port))
      }
    }else{
      join(0)
      await until('create',()=>rooms[0])
      join(1,rooms[0].scope.session)
      await until('join',()=>rooms[1]&&rooms[0].players.length===2)
      clients.forEach(c=>c.ready(true))
      await until('ready',()=>rooms.every(r=>r.players.every(p=>p.ready)))
      clients[0].start()
    }
    await until('agree',()=>sessions.length===2&&sessions[0]?.phase==='playing'&&sessions[1]?.phase==='playing')
    await Promise.all([start(0),start(1)])
    await until('simulation',()=>history.every(h=>h.length>=fixture.end)&&sessions.every(s=>s.frame>fixture.end))
    const stats=fixture.tabs?[]:(await Promise.all(clients.map(c=>c.stats()))).flat()
    const rows=history.map(h=>h.slice(0,fixture.end))
    for(const row of rows.flat())row.hash=await row.hash
    const diff=rows[0].findIndex((r,i)=>JSON.stringify(r)!==JSON.stringify(rows[1][i]))
    if(diff!==-1)throw Error('divergence '+(diff+1)+' '+JSON.stringify(rows.map(h=>{
      const {hash,nextId,bases}=h[diff]
      return [hash.slice(0,8),nextId,bases?.map(b=>[b.id,b.x,b.y,b.health])]
    })))
    inputs.sort((a,b)=>a.frame-b.frame||a.seat-b.seat)
    const group=fixture.group?{ids:rows[0][69].gi.map(u=>u[0]),
      // With long buffers, inspect poses just before the next order.
      deployed:rows[0][fixture.groupMs?129:109].gi.map(u=>u[1]),
      standing:rows[0][fixture.groupMs?188:169].gi.map(u=>u[1])}:undefined
    if(fixture.groupMs){
      group.moved=rows[0][259].positions.some(([x,y],j)=>{
        const [oldX,oldY]=rows[0][188].positions[j]
        return x!==oldX||y!==oldY
      })
      group.longestGapMs=movement.map(times=>Math.round(Math.max(...times.slice(1).map((t,j)=>t-times[j]))))
    }
    return {inputs,game,build,group,population:rows[0].filter(r=>r.population).map(r=>r.population),frames:fixture.end,initial:rows[0][0].actors,bases:rows[0].at(-1).bases,
      simulation:await hash(rows[0]),paths:stats.map(s=>[s.localType,s.remoteType])}
  } finally {signals.forEach(c=>c.abort());clients.forEach(c=>c.close())}
}
