import {orderLimit} from './protocol.mjs'
import {missionQueue} from './mission-queue.mjs'
import {bindAtSpawn} from './seat-control.mjs'

// Only complete, ordered batches release a simulation step.
export function lockstep({game,scripted=false,seat,count=2,delay=0,maxDelay=delay,seeds,submit,validTarget,inspect,signal,timeout=60000,loadTimeout=300000}) {
  if(!['ra2','yuri'].includes(game)||!Number.isInteger(count)||count<1||count>8||!Number.isInteger(seat)||seat<0||seat>=count||seeds.length!==2||
     !Number.isInteger(delay)||delay<0||!Number.isInteger(maxDelay)||maxDelay<delay||maxDelay>60||(!delay&&maxDelay!==0)||(count===1&&delay!==0)||!seeds.every(n=>Number.isInteger(n)&&n>=0&&n<=0xffffffff)||typeof validTarget!=='function')
    throw Error('Invalid synchronized game')
  const ra2=game==='ra2',tick=ra2?0xa40d2c:0xa8ed84
  let released=false,frame=0,seed=0,control,ring,pending=[],waiting,closed
  // Network batches can arrive while the engine is still executing earlier
  // ticks. Never touch engine memory from the transport callback.
  const ready=[]
  let received=0,submitted=0
  // Buffer future local inputs only. Every seat must still consume the
  // same complete host batches in order, irrespective of its buffer depth.
  let ahead=delay,waitMs=0,stalls=0,stable=0,totalWait=0
  let longest=0,lastLate=-Infinity,lowWater=Infinity,peakWait=0
  function adapt(ms){
    totalWait+=ms
    peakWait=Math.max(peakWait,ms)
    if(maxDelay===delay||frame<=2)return
    lowWater=Math.min(lowWater,ready.length)
    if(ms>=3){
      waitMs+=ms
      stalls++
      longest=Math.max(longest,ms)
    }
    if(frame%12)return
    // At high RTT a whole window can arrive together. One long pause
    // per window then costs more than many small ones. Require recurrence
    // before reacting to a single spike or extending past the usual 12.
    const recurring=frame-lastLate<=48
    const late=longest>=18||waitMs>=60
    if(late)lastLate=frame
    if((stalls>=2&&waitMs>=18)||(late&&recurring)){
      const growth=late&&recurring?Math.min(8,Math.ceil(longest/32)+1):waitMs>=60?2:1
      const limit=late&&recurring?maxDelay:Math.min(maxDelay,Math.max(ahead,12))
      ahead=Math.min(limit,ahead+growth)
      stable=0
    }else if(waitMs<6&&lowWater>=2){
      // Shrinking skips one future submission. Only do it on an idle tick
      // so an order waiting in the native queue cannot be dropped.
      if(++stable>=10&&ahead>delay&&!pending.length){
        ahead--
        stable=0
      }
    }else stable=0
    waitMs=stalls=longest=0
    lowWater=Infinity
  }
  function stop(error=Error('Match ended')) {
    closed??=error
    waiting?.reject(closed)
    ready.length=0
  }
  signal.throwIfAborted()
  signal.addEventListener('abort',()=>stop(signal.reason),{once:true})
  function apply(batch) {
    if(closed||batch.frame!==received+1||batch.frame>submitted)throw Error('Unexpected match batch')
    received++
    if(waiting){
      waiting.resolve(batch)
      waiting=undefined
    }else ready.push(batch)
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
    // A new order may have arrived since deciding to shrink last tick.
    if(pending.length&&submitted===frame+ahead&&ahead<maxDelay)ahead++
    const commands=pending.length?control.currentOrders(pending.splice(0,orderLimit(count))):[]
    // Keep frame 1 as a real loading barrier. Prime the window only once
    // everyone has loaded. Mark each submission before a synchronous reply.
    const target=frame===1?1:frame+ahead
    while(submitted<target){
      submitted++
      if(!submit(submitted,submitted===target?commands:[]))throw Error('Match input rejected')
    }
    if(closed)throw closed
    let timer
    try {
      const since=ready.length||frame===1?undefined:performance.now()
      const batch=ready.shift()??await new Promise((resolve,reject)=>{
        waiting={resolve,reject,since}
        timer=setTimeout(()=>stop(Error(frame===1?'Player loading timed out':'Missing match input')),
          frame===1?loadTimeout:timeout)
      })
      if(closed)throw closed
      if(batch.frame!==frame)throw Error('Out of order match batch')
      adapt(since===undefined?0:performance.now()-since)
      released=true
      if(batch.inputs.some(i=>i.commands.length))
        ring.applyBatch(frame,batch.inputs,control,validTarget,delay>0)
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
  function takePeakWait(){
    const peak=peakWait
    peakWait=0
    return peak
  }
  return {poll,apply,stop,takePeakWait,get frame(){return frame},get ahead(){return ahead},get waitMs(){return totalWait+(waiting?.since===undefined?0:performance.now()-waiting.since)},get loading(){return !released}}
}
