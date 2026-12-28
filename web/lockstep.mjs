import {orderLimit} from './protocol.mjs'
import {missionQueue} from './mission-queue.mjs'
import {bindAtSpawn} from './seat-control.mjs'

// One barrier per guest. The host must process a local batch synchronously
// when the other player's input arrived first, so arm the waiter before submit.
export function lockstep({game,scripted=false,seat,count=2,seeds,submit,validTarget,inspect,signal,timeout=60000,loadTimeout=300000}) {
  if(!['ra2','yuri'].includes(game)||!Number.isInteger(count)||count<1||count>8||!Number.isInteger(seat)||seat<0||seat>=count||seeds.length!==2||
     !seeds.every(n=>Number.isInteger(n)&&n>=0&&n<=0xffffffff)||typeof validTarget!=='function')
    throw Error('Invalid synchronized game')
  const ra2=game==='ra2',tick=ra2?0xa40d2c:0xa8ed84
  let released=false,frame=0,seed=0,control,ring,pending=[],waiting,closed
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
    if(count>1){
      if(!control)throw Error('Missing local house')
      ring??=missionQueue(game,host,seat)
    }
    inspect?.({frame,control,host,pending})
    if(closed)throw closed
    // Reserve an equal share of the 128 native slots per player. A large
    // selection drains in order without overrunning a simultaneous batch.
    const commands=pending.length?control.currentOrders(pending.splice(0,orderLimit(count))):[]
    let timer
    try {
      const batch=await new Promise((resolve,reject)=>{
        waiting={resolve,reject}
        // A cold peer may still be fetching and compiling the game.
        timer=setTimeout(()=>stop(Error(frame===1?'Player loading timed out':'Missing match input')),
          frame===1?loadTimeout:timeout)
        if(!submit(frame,commands))reject(Error('Match input rejected'))
      })
      if(closed)throw closed
      released=true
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
    // A solo map can start without vehicles. Leave native control and orders
    // alone once it has passed the same first-frame readiness check.
    if(count===1 && released)return
    if(count>1)control??=bindAtSpawn(game,host,seat,scripted,count)
    const next=host.get(tick)
    if(!frame&&next!==1)return
    if(next!==frame)return barrier(host,next)
    const orders=ring?.take(frame)
    if(orders)pending.push(...orders)
  }
  return {poll,apply,stop,get loading(){return !released}}
}
