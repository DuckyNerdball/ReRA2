import {missionQueue} from './mission-queue.mjs'
import {bindAtSpawn} from './seat-control.mjs'

// One barrier per guest. The host must process a local batch synchronously
// when the other player's input arrived first, so arm the waiter before submit.
export function lockstep({game,scripted=false,seat,seeds,submit,validTarget,inspect,signal,timeout=60000}) {
  if(!['ra2','yuri'].includes(game)||![0,1].includes(seat)||seeds.length!==2||
     !seeds.every(n=>Number.isInteger(n)&&n>=0&&n<=0xffffffff)||typeof validTarget!=='function')
    throw Error('Invalid synchronized game')
  const ra2=game==='ra2',tick=ra2?0xa40d2c:0xa8ed84
  let frame=0,seed=0,control,ring,pending=[],waiting,closed
  function stop(error=Error('Match ended')) {
    closed??=error
    waiting?.reject(closed)
  }
  signal.throwIfAborted()
  signal.addEventListener('abort',()=>stop(signal.reason),{once:true})
  function apply(batch) {
    if(closed||!waiting||batch.frame!==frame)throw Error('Unexpected match batch')
    waiting.resolve(batch)
    waiting=undefined
  }
  async function barrier(host,next) {
    if(next!==frame+1||seed!==2)throw Error('Unexpected simulation step or seed')
    frame=next
    if(!control)throw Error('Missing local house')
    ring??=missionQueue(game,host,seat)
    inspect?.({frame,control,host,pending})
    if(closed)throw closed
    const commands=pending
    pending=[]
    let timer
    try {
      const batch=await new Promise((resolve,reject)=>{
        waiting={resolve,reject}
        timer=setTimeout(()=>stop(Error('Missing match input')),timeout)
        if(!submit(frame,commands))reject(Error('Match input rejected'))
      })
      if(closed)throw closed
      if(batch.inputs.some(i=>i.commands.length))
        ring.applyBatch(frame,batch.inputs,control,validTarget)
    } finally {
      clearTimeout(timer)
      waiting=undefined
    }
  }
  function poll(host,x,name) {
    if(closed)throw closed
    if(name==='kernel32.dll!GetTickCount'&&host.get(x.stack())===(ra2?0x5158e4:0x52fdf4)) {
      if(seed>=seeds.length)throw Error('Unexpected random initialization')
      x.reply(seeds[seed++],0)
      return true
    }
    if(seed<2)return
    control??=bindAtSpawn(game,host,seat,scripted)
    const next=host.get(tick)
    if(!frame&&next!==1)return
    if(next!==frame)return barrier(host,next)
    const orders=ring?.take(frame)
    if(orders)pending.push(...orders)
  }
  return {poll,apply,stop}
}
