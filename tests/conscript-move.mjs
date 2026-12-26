import {missionQueue} from '../web/mission-queue.mjs'

function assert(ok,message='Unexpected conscript state'){
  if(!ok)throw Error(message)
}

export function roster({get,mem}){
  const base=get(0xa35e4c),length=get(0xa35e58),house=get(0xa35db4)
  assert(house && base && length<=65536)
  const units=new Map()
  for(let i=0;i<length;i++){
    const p=get(base+4*i)
    assert(get(p)===0x7a3540)
    if(get(p+0x1b4)!==house || (get(p+108)|0)<=0)continue
    const type=get(p+0x5a8)+36
    if(mem[type]!==69 || mem[type+1]!==50 || mem[type+2]!==0)continue
    const id=get(p+16)
    assert(id && !units.has(id))
    units.set(id,{x:get(p+0x88),y:get(p+0x8c)})
  }
  return units
}

// Count live members by ID. At the first tick some troops may have died.
// Allow the original mission's E2 reinforcements to fill vacancies.
export function movement(host,sim,count,log=console.log,burst=false){
  const {get}=host,q=0xa32338
  let last,initial,previous,orders,queue,start,startFrame,drained,drainTime
  const moved=new Set()
  const ring=0x866270
  let expected,issued=0,copied=0,peak=0,peakFrame,firstWindow
  function step(frame){
    if(frame===last)return false
    last=frame
    const units=roster(host)
    if(!initial){
      assert(frame-sim<60,'insufficient live conscripts')
      if(units.size<count || get(q))return false
      initial=new Map([...units].slice(0,count))
      previous=initial
      queue=missionQueue('ra2',host,get(get(0xa35db4)+0x30))
      orders=[...initial].map(([unit,{x,y}])=>{
        const step=x+y>145*256?-6:6
        return {unit,op:'move',target:((y>>8)+step)*1000+(x>>8)+step}
      })
      if(burst)expected=orders.slice()
      startFrame=frame
      start=performance.now()
      log('START',frame,initial.size,'of',units.size,'live E2')
    }
    if(burst && frame!==startFrame && !drained){
      assert(copied===count && !get(q),'Not all orders copied in one tick: '+copied)
      log('COPIED',startFrame,copied,'pending',get(ring))
    }
    if(!get(q) && !drained){
      if(orders.length){
        const batch=orders.splice(0,128)
        queue.apply(frame,batch)
        issued+=batch.length
      }else{
        drained=frame
        drainTime=performance.now()
        log('DRAIN',frame,issued,drainTime-start)
      }
    }
    let changed=0,alive=0
    for(const id of initial.keys()){
      const current=units.get(id),before=previous.get(id)
      if(!current)continue
      alive++
      if(before && (current.x!==before.x || current.y!==before.y)){
        moved.add(id)
        changed++
      }
    }
    if(changed>peak){peak=changed;peakFrame=frame}
    previous=units
    const done=drained!==undefined && frame>=(burst?startFrame+109:drained+30)
    const now=performance.now()
    if(burst && drained && !firstWindow && frame>=drained+30){
      firstWindow=performance.now()
      log('WINDOW',frame,'steps/s',1000*(frame-drained)/(firstWindow-drainTime),'peak',peak)
    }
    if(done || (frame-startFrame)%10===0)
      log('MOVE',JSON.stringify({frame,issued,changed,ever:moved.size,alive,pending:burst?get(ring):undefined,ms:now-start}))
    if(done){
      assert(issued===count)
      assert(moved.size>0,'no conscripts changed position')
      log('PEAK',peakFrame,peak,'of',count)
      log('POST steps/s',1000*(frame-drained)/(now-drainTime))
    }
    return done
  }
  if(burst)step.pump=(frame,x)=>{
    if(frame!==startFrame || copied===count || get(x.stack())!==0x623a57)return
    // RA2's outgoing-event copy just finished, before updating its counters.
    const tail=get(ring+8)
    assert(tail<16384 && get(ring)<16384,'Execution ring full')
    const event=ring+12+tail*111
    const order=expected[copied]
    assert(host.mem[event]===4 && host.mem[event+12]===2 && get(event+3)===frame &&
      get(event+7)===order.unit && get(event+19)===order.target,'Unexpected event transfer')
    copied++
    if(get(q)===1 && orders.length){
      const batch=orders.splice(0,127)
      queue.refill(frame,batch)
      issued+=batch.length
    }
  }
  return step
}
