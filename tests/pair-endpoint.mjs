import {pointerRoute} from './pointer-route.mjs'
import {frameSample} from './frame-input.mjs'
import {missionQueue} from '../web/mission-queue.mjs'
import {bindAtSpawn} from '../web/seat-control.mjs'
import {once} from 'node:events'
import assert from 'node:assert/strict'

// Fixed-seed fixture. The Yuri starting area needs a clear deployment site.
export function directBattle(game) {
  return {game,kind:'skirmish',map:0,mode:1,
    speed:4,credits:10000,units:10,shortGame:true,crates:false,superWeapons:false,redeploy:true,
    players:[{country:0,color:2},{country:3,color:1,ai:1}]}
}
export function splitFixture(game,pointer=false) {
  if(pointer)return game==='yuri'?{deploy:346,end:480,target:30068}:{deploy:74,end:240}
  return game==='yuri'?{deploy:350,end:480,target:30068}:{deploy:40,end:240}
}

export function endpoint(game,host,seeds,local,session) {
  const sample=frameSample(game,host,seeds)
  const fixture=local===undefined?undefined:splitFixture(game,!!session)
  let control,actors,queue,frame=0,pending=[]
  return ()=>{
    if(local!==undefined&&!control&&seeds.length===2)
      control=bindAtSpawn(game,host,local)
    const row=sample()
    if(!row) {
      const orders=queue?.take(frame)
      if(orders)pending.push(...orders)
      return
    }
    frame=row.frame
    if(session)row.nextId=host.get(host.get(game==='yuri'?0xa8b230:0xa3d290)+0x214)
    queue??=missionQueue(game,host,local??0)
    if(local!==undefined) {
      assert(control,'missed spawn')
      const roster=control.roster()
      actors??=[0,1].map(seat=>[...roster.values()].find(u=>u.seat===seat&&u.health===1000).id)
      row.actors=actors.map(id=>roster.get(id))
      if(frame===fixture.deploy||frame===(fixture?.end??145)) {
        const yr=game==='yuri',v=yr?0xa8eb40:0xa40af8,{get}=host
        row.bases=[]
        for(let i=0;i<get(v+16);i++){
          const p=get(get(v+4)+4*i),owner=get(p+(yr?0x21c:0x1b4))
          const seat=get(owner+0x30),pos=p+(yr?0x9c:0x88)
          if(seat<2&&get(p)===(yr?0x7e3ebc:0x79cbbc))
            row.bases.push({seat,id:get(p+16),x:get(pos),y:get(pos+4),health:get(p+108)})
        }
      }
      if(session) {
        const event=pointerRoute(game,local,frame)
        if(event) {
          const [type,x,y]=event
          const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
          session.mouseX=x
          session.mouseY=y
          session.keys=type==='down'?new Set([1]):new Set()
          host.ui.post(win.hwnd,{move:0x200,down:0x201,up:0x202}[type],Number(type==='down'),y<<16|x)
        }
      }
      if(!session&&game==='yuri'&&frame===5&&local===0)pending.push({op:'move',unit:actors[0],target:fixture.target})
      if(frame===fixture.deploy) {
        if(fixture.target){
          const {x,y}=row.actors[0]
          assert.equal(Math.floor(y/256)*1000+Math.floor(x/256),fixture.target)
        }
        const deploy={op:'deploy',unit:actors[local],target:0}
        if(session)assert.deepEqual(pending,[deploy])
        else {
          assert.equal(pending.length,0)
          pending.push(deploy)
        }
      }
    }
    const response=once(process,'message')
    process.send({row,commands:pending})
    pending=[]
    return response.then(([batch])=>{
      assert.equal(batch.frame,frame)
      if(control && batch.inputs.some(i=>i.commands.length)) {
        const valid=(actor,op,target)=>actors[actor.seat]===actor.id&&(op==='deploy'&&target===0||game==='yuri'&&actor.seat===0&&op==='move'&&target===fixture.target)
        const apply=inputs=>queue.applyBatch(frame,inputs,control,valid)
        const bad=structuredClone(batch.inputs)
        if(bad[1].commands.length)bad[1].commands[0].unit=actors[0]
        else bad[0].commands[0].unit=actors[1]
        assert.throws(()=>apply(bad),/ownership/)
        apply(batch.inputs)
      } else if(batch.commands.length)queue.apply(frame,batch.commands)
      return frame===(fixture?.end??145)
    })
  }
}
