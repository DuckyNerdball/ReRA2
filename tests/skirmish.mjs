import {createHash} from 'node:crypto'
import assert from 'node:assert/strict'
import {writeFileSync} from 'node:fs'

// Replay for the pinned YR skirmish defaults. Timings refer to primary
// updates since StartGame, never to the engine's simulation frame.
const route=[
  ['select MCV',792,822,832,524,299],
  ['deploy MCV',null,942,952,524,299],
  ['order power plant',1592,1612,1622,906,253],
  ['check production',null,2492,2502,906,253],
  ['preview site',2542,null,null,405,355],
  ['select completed plant',2892,2912,2922,906,253],
  ['preview blocked site',2972,null,null,405,355],
  ['place power plant',3292,3592,3602,370,310],
  ['order barracks',4892,4912,4922,905,301],
  ['select completed barracks',null,5692,5702,905,301],
  ['place barracks',5752,6062,6072,656,276],
  ['infantry tab',6412,6422,6432,955,210],
  ['order GI',6992,7012,7022,908,245],
  ['select GI',7912,7932,7942,688,321],
  ['move GI',8072,8102,8112,760,380],
  ['show players',9092,9122,9132,900,27],
]
// RGB565 patches from the independently inspected run. No action may
// proceed on timing alone if its prerequisite is missing.
const checkpoints=[
  ['battlefield',792,record=>record.credits==='f9ae396e1c6f03ab'],
  ['selected MCV',942,record=>record.mcv==='7940d1e427e49ad2'],
  ['deployed',1592,record=>record.first==='e798bab361f2a7f1'],
  ['power plant ready',2892,record=>record.credits==='1137769a256fd234' && record.first==='5974e12ea88f9aab'],
  ['valid power plant site',3592,record=>record.site==='db92fff2c17ee24c'],
  ['power plant placed',4892,record=>record.power==='1fbdeb5c63f5181d' && record.third==='ae7fd41dd583fac4'],
  ['barracks ready',5692,record=>record.credits==='5ea29c1345b36b16' && record.third==='8e44e64d25feb81e'],
  ['barracks placed',6412,record=>record.power==='99735c2e5725179f'],
  ['infantry available',6992,record=>record.first==='affdbb67c3825229' && record.second==='33a07ca0bf3baba4'],
  ['GI at exit',7912,record=>record.credits==='0a4203899516358b' && record.exit==='ee4bccdd9ac4ad54'],
  ['GI selected',8072,record=>record.exit==='c2012a269fa784f8'],
  ['GI moved',9092,record=>record.exit==='4706618cf042af5c' && record.target==='abd9885b053d5ec1'],
  ['players screen',9500,record=>record.map==='52e48c966d116c11'],
]
const digest=bytes=>createHash('sha256').update(bytes).digest('hex')
function region(bytes,pitch,x,y,w,h) {
  const hash=createHash('sha256')
  for (let row=y;row<y+h;row++) hash.update(bytes.subarray(row*pitch+2*x,row*pitch+2*(x+w)))
  return hash.digest('hex').slice(0,16)
}

export function skirmishReplay(session,dir,saveProbe=false) {
  const path=saveProbe?[['options',792,822,832,980,27]]:route
  const steps=path.flatMap(([label,move,down,up,x,y])=>
    [move,down,up].map((at,button)=>({at,button,x,y,label})).filter(s=>s.at!==null))
  let index=0,checkpoint=0
  const evidence=[]
  return {
    input(host,elapsed) {
      const step=steps[index]
      if (!step || elapsed<step.at) return
      const pending=checkpoints[checkpoint]
      if (pending && pending[1]<=step.at) {
        assert(elapsed<step.at+20,'missing '+pending[0]+' before '+step.label)
        return
      }
      const {button,x,y,label}=step
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      assert(win,'expected the default 1024x768 battlefield')
      assert(elapsed<=step.at+20,'missed input deadline for '+label)
      const position=y<<16|x
      session.mouseX=x
      session.mouseY=y
      session.keys=new Set(button===1?[1]:[])
      host.ui.post(win.hwnd,0x200,button===1?1:0,position)
      if (button) host.ui.post(win.hwnd,0x200+button,button===1?1:0,position)
      if (button===2) console.log('released',label,elapsed,x,y)
      index++
    },
    present(bytes,{w,h,pitch},elapsed) {
      if (w!==1024 || h!==768 || elapsed%25!==17) return
      const credits=region(bytes,pitch,869,3,108,13)
      const first=region(bytes,pitch,879,229,58,20)
      const second=region(bytes,pitch,940,229,57,20)
      const third=region(bytes,pitch,879,280,58,18)
      const power=region(bytes,pitch,861,603,8,52)
      const mcv=region(bytes,pitch,500,282,50,25)
      const site=region(bytes,pitch,345,315,50,12)
      const exit=region(bytes,pitch,675,306,26,30)
      const target=region(bytes,pitch,769,341,26,34)
      const map=region(bytes,pitch,216,511,80,18)
      const record={elapsed,credits,first,second,third,power,mcv,site,exit,target,map}
      const next=checkpoints[checkpoint]
      if (!next || !next[2](record)) return
      const event={event:next[0],...record,sha256:digest(bytes)}
      evidence.push(event)
      console.log('observed',JSON.stringify(event))
      checkpoint++
      if (process.env.CAPTURE) writeFileSync(dir+'/field-'+elapsed+'.rgb565',bytes)
    },
    get complete() { return !saveProbe && checkpoint===checkpoints.length && index===steps.length },
    evidence
  }
}
