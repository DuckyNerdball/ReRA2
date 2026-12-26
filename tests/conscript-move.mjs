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

export function onMap({get},units){
  const grid=get(0x8324e0+0x138)
  assert(grid,'missing map')
  return [...units].filter(([,pos])=>{
    const x=pos.x>>8,y=pos.y>>8
    return x>=0 && y>=0 && x<512 && y<512 && get(grid+4*(y*512+x))
  })
}

// Read-only diagnostic for a fixed-clock replay. Match ordered cells using
// RA2's map lookup (0x548070), without assuming a destination field offset.
// A retained pointer alone doesn't prove a move actually happened.
export function targetCensus({get},orders,units,moved){
  const base=get(0xa35e4c),length=get(0xa35e58),cells=get(0x8324e0+0x138)
  assert(base && length<=65536 && cells,'missing infantry or map')
  const targets=new Map(orders.map(({unit,target})=>[unit,target]))
  const fields=new Map()
  let alive=0,missing=0,matched=0,changed=0,arrived=0
  for(let i=0;i<length;i++){
    const p=get(base+4*i),id=get(p+16),position=units.get(id)
    if(!position || !targets.has(id))continue
    alive++
    const cell=targets.get(id),x=cell%1000,y=Math.floor(cell/1000)
    assert(x<512 && y<512)
    if((position.x>>8)===x && (position.y>>8)===y)arrived++
    const ptr=get(cells+4*(y*512+x))
    if(!ptr){missing++;continue}
    let found=false
    for(let k=0;k<=0x5a8;k+=4){
      if(get(p+k)!==ptr)continue
      found=true
      fields.set(k,1+(fields.get(k)??0))
    }
    if(found){
      matched++
      if(moved.has(id))changed++
    }
  }
  const offsets=Array.from(fields,([k,n])=>[k.toString(16),n]).sort((a,b)=>b[1]-a[1])
  return {alive,missing,matched,changed,arrived,offsets}
}

// Use cell deltas so subcell motion and changes of infantry slots do not
// count as progress. Split by occupancy at dispatch, not at observation.
export function distanceCensus(initial,units,orders,occupied){
  const group=()=>({alive:0,leftCell:0,closer:0,farther:0,maxTravel:0,maxGain:0,withinOne:0})
  const groups={vacant:group(),occupied:group()}
  for(const {unit,target} of orders){
    const current=units.get(unit)
    if(!current)continue
    const start=initial.get(unit),g=occupied.has(target)?groups.occupied:groups.vacant
    const x=start.x>>8,y=start.y>>8,u=current.x>>8,v=current.y>>8
    const tx=target%1000,ty=Math.floor(target/1000)
    const remaining=Math.hypot(tx-u,ty-v)
    const gain=Math.hypot(tx-x,ty-y)-remaining
    g.alive++
    if(x!==u || y!==v)g.leftCell++
    if(gain>0)g.closer++
    if(gain<0)g.farther++
    if(remaining<=1)g.withinOne++
    g.maxTravel=Math.max(g.maxTravel,Math.hypot(u-x,v-y))
    g.maxGain=Math.max(g.maxGain,gain)
  }
  return groups
}

// Secondary formation experiment, on the same unmodified save. Adjacent
// rows in this fixture alternate between occupied and vacant. Aim between
// the rows and spread overflow without changing any engine path decisions.
export function formationOrders({get},initial,units,ground,near=false){
  const minimum=near?1:49,preferred=near?2:100
  const cells=get(0x8324e0+0x138)
  assert(cells,'missing map')
  const occupied=new Set([...units.values()].map(({x,y})=>(y>>8)*1000+(x>>8)))
  const reserved=new Map()
  const candidates=[]
  for(let dx=-32;dx<=32;dx++)for(let dy=-32;dy<=32;dy++){
    const d=dx*dx+dy*dy
    if(d>=minimum && d<=1024)candidates.push([dx,dy])
  }
  const cost=([dx,dy])=>{
    const d=dx*dx+dy*dy
    return near?d:(d>preferred?2000:0)+(dx-6)**2+(dy-5)**2
  }
  candidates.sort((a,b)=>cost(a)-cost(b))
  const acceptable=(key,zone)=>{
    if(!ground)return !occupied.has(key)
    const cell=ground.get(key)
    return cell?.zone===zone && (cell.free || occupied.has(key))
  }
  let remote
  return Array.from(initial,([unit,pos])=>{
    const zone=ground?.get((pos.y>>8)*1000+(pos.x>>8))?.zone
    assert(!ground || (zone!==undefined && zone!==0xffff),'Unit started off ground')
    let fallback
    for(const [dx,dy] of candidates){
      const x=(pos.x>>8)+dx,y=(pos.y>>8)+dy
      if(x<0||x>=512||y<0||y>=512)continue
      const target=y*1000+x,n=reserved.get(target)??0
      if(n>=3||!acceptable(target,zone)||!get(cells+4*(y*512+x)))continue
      if(ground && occupied.has(target)){
        fallback??=target
        if(dx*dx+dy*dy>preferred)break
        continue
      }
      reserved.set(target,n+1)
      return {unit,op:'move',target}
    }
    if(fallback!==undefined){
      reserved.set(fallback,1+(reserved.get(fallback)??0))
      return {unit,op:'move',target:fallback}
    }
    // Units outside the map (including pending reinforcements) still
    // receive orders. Record very long distances separately in TARGETS.
    if(!remote){
      remote=ground?[...ground.keys()].sort((a,b)=>a-b):[]
      if(!ground)for(let y=0;y<512;y++)for(let x=0;x<512;x++){
        if(get(cells+4*(y*512+x)))remote.push(y*1000+x)
      }
    }
    let best=Infinity,choice
    for(const target of remote){
      if(reserved.get(target)>=3 || !acceptable(target,zone))continue
      const dx=target%1000-(pos.x>>8),dy=Math.floor(target/1000)-(pos.y>>8)
      const d=dx*dx+dy*dy
      if(d>=minimum && d<best){choice=target;best=d}
    }
    assert(choice!==undefined,'No valid formation target for '+unit)
    reserved.set(choice,1+(reserved.get(choice)??0))
    return {unit,op:'move',target:choice}
  })
}

// Count live members by ID. At the first tick some troops may have died.
// Allow the original mission's E2 reinforcements to fill vacancies.
export function movement(host,sim,count,log=console.log,{burst=false,adjacent=false,stream=false,census=false,formation=false,placed=false,ground=false,near=false,windowSteps=110}={}){
  assert(Number.isSafeInteger(windowSteps) && windowSteps>=110 && (burst || windowSteps===110),
    "Extended observations require a burst of at least 110 steps")
  const {get}=host,q=0xa32338
  let last,initial,previous,orders,queue,start,startFrame,drained,drainTime,placedCount
  const moved=new Set(),enteredTarget=new Set()
  const destinations=new Map()
  const ring=0x866270
  let expected,initialCells,firstVisit,issued=0,copied=0,peak=0,peakFrame,firstWindow
  const dispatch=0xa35f30
  let entered=0,slot,head,next=0,buffer
  function step(frame){
    if(frame===last)return false
    last=frame
    const units=roster(host)
    if(!initial){
      assert(frame-sim<(placed?180:60),'insufficient live conscripts on the map')
      if(units.size<count || get(q))return false
      const candidates=placed?onMap(host,units):[...units]
      if(placed){
        if(candidates.length!==placedCount){
          placedCount=candidates.length
          log('PLACED',frame,placedCount,'of',units.size)
        }
        if(placedCount<count)return false
      }
      initial=new Map(candidates.slice(0,count))
      previous=initial
      queue=missionQueue('ra2',host,get(get(0xa35db4)+0x30))
      assert(!formation || (stream && !adjacent),'formation requires stream and no fixed offset')
      assert(!near || ground,'near control requires ground')
      assert(!ground || formation,'ground requires formation')
      orders=formation?formationOrders(host,initial,units,ground?infantryGround(host):null,near):[...initial].map(([unit,{x,y}])=>{
        if(adjacent)return {unit,op:'move',target:(y>>8)*1000+(x>>8)+1}
        const step=x+y>145*256?-6:6
        return {unit,op:'move',target:((y>>8)+step)*1000+(x>>8)+step}
      })
      if(burst){
        // The burst is consumed within one tick, before the next census.
        for(const {unit,target} of orders)destinations.set(unit,target)
        if(stream){
          // Separate troops sharing a cell. The engine groups consecutive
          // equal destinations before dispatching its first 256 orders.
          const sorted=orders.slice().sort((a,b)=>a.target-b.target)
          assert(count===10000)
          orders=Array.from({length:count},(_,i)=>sorted[(i*4999)%count])
          assert(orders.every((o,i)=>!i||o.target!==orders[i-1].target))
          buffer=new Uint8Array(count*111)
        }
        expected=orders.slice()
        const occupied=new Set([...units.values()].map(({x,y})=>(y>>8)*1000+(x>>8)))
        initialCells=occupied
        const targets=new Map()
        let neighbors=0,extended=0,maxDistance=0,remote=0,unmapped=0
        const grid=formation && get(0x8324e0+0x138)
        for(const {unit,target} of orders){
          targets.set(target,1+(targets.get(target)??0))
          const {x,y}=initial.get(unit)
          const d=Math.hypot(target%1000-(x>>8),Math.floor(target/1000)-(y>>8))
          maxDistance=Math.max(maxDistance,d)
          if(d<=Math.SQRT2)neighbors++
          if(d>10)extended++
          if(d>32)remote++
          const u=x>>8,v=y>>8
          if(grid && (u<0||v<0||u>=512||v>=512||!get(grid+4*(v*512+u))))unmapped++
        }
        log('TARGETS',JSON.stringify({adjacent,formation,ground,...(near?{near,neighbors}:{}),extended,maxDistance,remote,unmapped,occupied:occupied.size,distinct:targets.size,
          crowded:orders.filter(o=>occupied.has(o.target)).length,
          excess:[...targets.values()].reduce((n,v)=>n+Math.max(0,v-3),0)}))
      }
      startFrame=frame
      start=performance.now()
      log('START',frame,initial.size,'of',units.size,'live E2')
    }
    if(burst && frame!==startFrame && !drained){
      assert(copied===count && !get(q),'Not all orders copied in one tick: '+copied)
      log('COPIED',startFrame,copied,'pending',get(ring))
      log('DISPATCH',entered,next,get(dispatch),head,get(dispatch+4))
      if(stream)assert(entered===256 && next===count && get(dispatch)===0 &&
        get(dispatch+4)===(head+count)%256,'Incomplete final queue: '+[entered,next,get(dispatch),head,get(dispatch+4)])
    }
    if(!get(q) && !drained){
      if(orders.length){
        const batch=orders.splice(0,128)
        if(!burst)for(const {unit,target} of batch)destinations.set(unit,target)
        queue.apply(frame,batch)
        issued+=batch.length
      }else{
        drained=frame
        drainTime=performance.now()
        log('DRAIN',frame,issued,drainTime-start)
      }
    }
    let changed=0,alive=0,atTarget=0
    for(const id of initial.keys()){
      const current=units.get(id),before=previous.get(id)
      if(!current)continue
      alive++
      // A transient visit is not necessarily a completed move. Count only
      // observed occupancy, and keep cumulative visits even after a unit dies.
      if(frame>startFrame && (current.y>>8)*1000+(current.x>>8)===destinations.get(id)){
        if(firstVisit===undefined){
          firstVisit=frame
          log('FIRST_VISIT',frame,id,destinations.get(id))
        }
        enteredTarget.add(id)
        atTarget++
      }
      if(before && (current.x!==before.x || current.y!==before.y)){
        moved.add(id)
        changed++
      }
    }
    if(census && stream && [0,1,2,6,10,31,60,109,windowSteps-1].includes(frame-startFrame)){
      const stats=targetCensus(host,expected,units,moved)
      log('CELLS',frame,JSON.stringify(stats))
      log('DISTANCE',frame,JSON.stringify(distanceCensus(initial,units,expected,initialCells)))
      if(frame>startFrame)assert(stats.arrived===atTarget,'Target census mismatch')
      if(placed && formation && frame===startFrame+1)
        assert(stats.offsets.some(([offset,n])=>offset==='494' && n===count),
          'Not all selected infantry received their assigned cell')
    }
    if(changed>peak){peak=changed;peakFrame=frame}
    previous=units
    const done=drained!==undefined && frame>=(burst?startFrame+windowSteps-1:drained+30)
    const now=performance.now()
    if(burst && drained && !firstWindow && frame>=drained+30){
      firstWindow=performance.now()
      log('WINDOW',frame,'steps/s',1000*(frame-drained)/(firstWindow-drainTime),'peak',peak)
    }
    if(done || frame===startFrame+109 || (frame-startFrame)%10===0)
      log('MOVE',JSON.stringify({frame,issued,changed,ever:moved.size,alive,atTarget,visited:enteredTarget.size,pending:burst?get(ring):undefined,ms:now-start}))
    if(done){
      assert(issued===count)
      assert(moved.size>0,'no conscripts changed position')
      if(burst){
        const groups=Array(10).fill(0)
        expected.forEach(({unit},i)=>{if(moved.has(unit))groups[Math.floor(i*10/count)]++})
        log('MOVED_BY_ORDER',JSON.stringify(groups))
      }
      log('PEAK',peakFrame,peak,'of',count)
      log('POST steps/s',1000*(frame-drained)/(now-drainTime))
    }
    return done
  }
  if(burst)step.pump=(frame,x)=>{
    if(frame!==startFrame)return
    const sp=x.stack()
    if(copied===count){
      if(entered<256 && get(sp)===0x628c86){
        if(!entered){slot=sp;head=get(dispatch+4)}
        assert(slot===sp && get(dispatch)===entered && get(dispatch+8)===(head+entered)%256,
          'Unexpected dispatch cursor')
        assert(get(dispatch+12+get(dispatch+8)*111+7)===expected[entered].unit,'Dispatch ID mismatch')
        entered++
        next=entered
      }
      if(!stream || entered<256 || next===count || sp>slot || get(slot)!==0x6290fd)return
      // The engine reloads its count after the event handler returns.
      // Only append during that call, never while the ring indices change.
      const n=get(dispatch),first=get(dispatch+4),end=get(dispatch+8)
      if(n>128)return
      assert(n>0 && first===(head+next-n)%256 && end===(head+next)%256,'Invalid dispatch queue')
      const add=Math.min(count-next,256-n)
      for(let i=0;i<add;i++){
        const index=(end+i)%256
        host.mem.set(buffer.subarray(next*111,(next+1)*111),dispatch+12+111*index)
        host.put(0xa3ce3c+index*4,get(0xa3ce3c+first*4))
        next++
      }
      host.put(dispatch+8,(end+add)%256)
      host.put(dispatch,n+add)
      return
    }
    if(get(sp)!==0x623a57)return
    // RA2's outgoing-event copy just finished, before updating its counters.
    const tail=get(ring+8)
    assert(tail<16384 && get(ring)<16384,'Execution ring full')
    const event=ring+12+tail*111
    const order=expected[copied]
    assert(host.mem[event]===4 && host.mem[event+12]===2 && get(event+3)===frame &&
      get(event+7)===order.unit && get(event+19)===order.target,'Unexpected event transfer')
    if(stream)buffer.set(host.mem.subarray(event,event+111),copied*111)
    copied++
    if(get(q)===1 && orders.length){
      const batch=orders.splice(0,127)
      queue.refill(frame,batch)
      issued+=batch.length
    }
  }
  return step
}

// SOV01T, ordinary ground only. Use the E2 type's speed index (0x5038ed)
// and movement zone (0x505dd9) with the engine's region lookup (0x54fa01).
export function infantryGround({get,mem}){
  const map=0x8324e0,grid=get(map+0x138)
  const view=new DataView(mem.buffer,mem.byteOffset,mem.byteLength)
  let type
  for(let i=0;i<get(0xa35e58);i++){
    const p=get(get(0xa35e4c)+4*i),t=get(p+0x5a8)
    if(get(p+0x1b4)===get(0xa35db4) && mem[t+36]===69 && mem[t+37]===50 && !mem[t+38]){
      type=t
      break
    }
  }
  assert(type,'No player E2 type')
  const speed=get(type+0x5a4),zones=get(map+0x18+4*get(type+0x500))
  const regions=get(map+0x64),stride=1+get(map+0xf0)+get(map+0xf4)
  assert(speed<9 && grid && regions && zones,'Missing E2 ground data')
  const ground=new Map()
  for(let v=12;v<186;v++)for(let u=6+v%2;u<104;u+=2){
    const x=1+(u+v)/2,y=55+(v-u)/2,cell=get(grid+4*(512*y+x))
    if(!cell || (get(cell+0x140)&256))continue
    const land=get(cell+0xec),index=x+y*stride
    if(land>=16 || !(view.getFloat32(0x850ea0+36*land+4*speed,true)>0))continue
    assert(index<get(map+0x68),'Cell outside region table')
    const region=get(regions+4*index)>>>16
    const zone=view.getUint16(zones+2*region,true)
    ground.set(y*1000+x,{zone,free:!mem[cell+0x124]})
  }
  return ground
}
