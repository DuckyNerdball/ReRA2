import {rngState} from '../tools/sim-rng.mjs'
import {observer} from '../tools/observe.mjs'
import {createHash} from 'node:crypto'
import assert from 'node:assert/strict'
import {writeFileSync} from 'node:fs'

export function frameInput(game,host,output,source,seeds) {
  // Only handle the local fixture's mission event. The 111-byte record
  // contains build-specific data and must never be sent over the network.
  if(source) {
    assert(Array.isArray(source.commands) && source.commands.length<=1)
    for(const {frame,bytes} of source.commands) {
      assert.equal(frame,110)
      assert(/^04[0-9a-f]{220}$/.test(bytes))
      assert.equal(Buffer.from(bytes,'hex').readUInt32LE(3),frame)
    }
  }
  const sample=frameSample(game,host,seeds),ra2=game==='ra2'
  const ring=ra2?0xa32338:0xa802c8
  const rows=[],commands=[]
  let tail=0,step=0
  return ()=>{
    const row=sample()
    if(row){
      rows.push(row)
      step=0
    }
    if(source && step===1) {
      for(const command of source.commands)if(command.frame===rows.length){
        const slot=host.get(ring+8),count=host.get(ring)
        assert(slot<128 && count<128)
        host.mem.set(Buffer.from(command.bytes,'hex'),ring+12+slot*111)
        host.put(ring+12+128*111+slot*4,0)
        host.put(ring+8,(slot+1)%128)
        host.put(ring,count+1)
      }
    }
    const end=host.get(ring+8)
    assert(end<128)
    while(tail!==end) {
      const addr=ring+12+tail*111
      const bytes=Buffer.from(host.mem.subarray(addr,addr+111)).toString('hex')
      commands.push({frame:rows.length,bytes})
      tail=(tail+1)%128
    }
    step++
    if(rows.length===145){
      writeFileSync(output,JSON.stringify({game,seeds,rows,commands}),{flag:"wx"})
      return true
    }
  }
}

export function frameSample(game,host,seeds) {
  const read=observer(game)
  let seen=0
  return ()=>{
    const row=read(host.get)
    if(row){
      const [frame,...groups]=row
      assert.equal(frame,++seen)
      const objects=groups.map((list,k)=>list.map(v=>k===3?[v[1],v[3]]:v.slice(1,5)))
      const rng=rngState(game,host.get)
      assert.equal(seeds.length,2)
      assert.equal(rng.seed,seeds[1])
      assert.equal((rng.i1+103)%250,rng.i2)
      const hash=createHash('sha256').update(JSON.stringify([objects,rng])).digest('hex')
      return {frame,hash}
    }
  }
}

// At the pinned 1024x768 starting locations, deploy the MCV or move a tank.
export function drive(game,session,delay=0) {
  const [a,b]=game==='ra2'?[405,269]:[400,372]
  const inputs=process.env.DRAG_TEST ?
    [[8,100,90,0],[11,100,90,1],[14,450,350,1],[16,800,620,1],[19,800,620,2],
      [26,400,510,0],[30,400,510,1],[33,400,510,2]] :
    [[65,a,b,0],[74,a,b,1],
    [79,a,b,2],...(game==='ra2'?[[105,a,b,1],[110,a,b,2]]:[[90,276,460,0],[105,276,460,1],[110,276,460,2]])]
  inputs.at(-1)[0]-=delay
  let held=false
  return {
    present(){},
    input(host){
      if(!inputs.length)return
      const frame=host.get(game==='ra2'?0xa40d2c:0xa8ed84)
      if(frame<inputs[0][0] || frame>100000)return
      const [at,x,y,button]=inputs.shift()
      assert.equal(frame,at)
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      assert(win)
      session.mouseX=x
      session.mouseY=y
      session.keys=new Set(button===1?[1]:[])
      const flags=Number(button===1),pos=y<<16|x
      host.ui.post(win.hwnd,0x200,flags,pos)
      if(held!==!!flags)host.ui.post(win.hwnd,0x200+button,flags,pos)
      held=!!flags
    }
  }
}
