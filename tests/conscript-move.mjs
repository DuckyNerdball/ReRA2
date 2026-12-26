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
export function movement(host,sim,count,log=console.log){
  const {get}=host,q=0xa32338
  let last,initial,previous,orders,queue,start,startFrame,drained,drainTime
  const moved=new Set()
  let issued=0
  return frame=>{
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
      startFrame=frame
      start=performance.now()
      log('START',frame,initial.size,'of',units.size,'live E2')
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
    previous=units
    const done=drained!==undefined && frame>=drained+30
    const now=performance.now()
    if(done || (frame-startFrame)%10===0)
      log('MOVE',JSON.stringify({frame,issued,changed,ever:moved.size,alive,ms:now-start}))
    if(done){
      assert(issued===count)
      assert(moved.size>0,'no conscripts changed position')
      log('POST steps/s',1000*(frame-drained)/(now-drainTime))
    }
    return done
  }
}
