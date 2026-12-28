import {command} from './protocol.mjs'

// Only gameplay events cross the wire. Both engines share the event tags,
// but their type catalogs and house layouts are build-specific.
const length=111,capacity=128,objectTag=52,cellTag=11
const actors=new Map([[1,'powerOn'],[2,'powerOff'],[6,'stop'],[7,'scatter'],
  [9,'deployUnit'],[10,'detonate'],[17,'primary'],[21,'repair'],[22,'sell']])
const globals=new Map([[8,'resign'],[43,'planCommit'],[45,'cheer']])
const products=new Map([[11,['place','release']],[14,['build','produce']],
  [15,['hold','suspend']],[16,['cancel','abandon']],[46,['cancelAll','abandonAll']]])
const tags=new Map([...actors,...globals,[3,'ally'],[4,'mission'],[5,'formation'],
  [13,'speed'],[18,'superweapon'],[20,'animation'],[23,'sellCell'],[30,'rally'],
  [42,'planConnect'],[44,'planDelete']].map(([tag,op])=>[op,tag]))
for(const [tag,ops] of products)for(const op of ops)tags.set(op,tag)
tags.set('move',4)
tags.set('deploy',4)
// [instance, type, RA2 vector, RA2 vtable, YR vector, YR vtable]
const catalogs={
  building:[6,7,0xa35cd8,0x79d1f8,0xa83c68,0x7e4570],
  infantry:[15,16,0xa40350,0x7a3a78,0xa8e348,0x7eb610],
  vehicle:[1,40,0xa35d48,0x7ae328,0xa83ce0,0x7f6218],
  aircraft:[2,3,0xa3d278,0x79b678,0xa8b218,0x7e2868]
}
function check(ok) {
  if(!ok)throw Error('Inconsistent mission queue')
}

export function missionQueue(game,{mem,get,put},house) {
  check(game==='ra2'||game==='yuri')
  check(Number.isInteger(house)&&house>=0&&house<8)
  const yr=game==='yuri',q=yr?0xa802c8:0xa32338
  function entry(vector,index){
    const list=get(vector+4),count=get(vector+16)
    check(index<count&&count<=65536&&list&&list+4*count<=mem.length)
    const p=get(list+4*index)
    check(p&&p+4<=mem.length)
    return p
  }
  function validate(order,seat){
    const {op,building,kind,index,mission,weapon,effect}=order
    const tag=tags.get(op)
    check(tag && (yr||tag!==46) && (mission===undefined||yr||mission<30))
    if(products.has(tag)){
      // Auto-exit names the factory's current product with -1, not a type.
      if(op==='release'&&index===-1)return
      const c=catalogs[kind??'building'],offset=yr?4:2
      check(get(entry(c[offset],building??index))===c[offset+1])
    }else if(op==='superweapon'){
      const h=entry(yr?0xa80228:0xa32298,seat)
      entry(h+(yr?0x254:0x19c),weapon)
    }else if(op==='animation'&&effect)entry(yr?0x8b4150:0x8661e0,effect-1)
  }
  function reference(p){
    const tag=mem[p+4]
    if(!tag)return null // The unused ID may contain padding.
    if(tag===objectTag)return {id:get(p)}
    check(tag===cellTag)
    return {cell:get(p)}
  }
  function putRef(p,ref){
    if(!ref)return
    put(p,ref.id??ref.cell)
    mem[p+4]=ref.id===undefined?cellTag:objectTag
  }
  const point=p=>({x:get(p)&65535,y:get(p)>>>16})
  const putPoint=(p,o)=>put(p,(o.y<<16)|o.x)
  function read(p){
    const tag=mem[p],arg=get(p+7)
    if(globals.has(tag))return {op:globals.get(tag)}
    if(products.has(tag)){
      const kind=Object.keys(catalogs).find(k=>catalogs[k][tag===11?0:1]===arg)
      check(kind&&get(p+15)<=1)
      const index=get(p+11),naval=!!get(p+15),coords=tag===11?point(p+19):{}
      if(kind==='building'){
        check(!naval)
        return {op:products.get(tag)[0],building:index,...coords}
      }
      return {op:products.get(tag)[1],kind,index:tag===11?index|0:index,naval,...coords}
    }
    if(tag===3)return {op:'ally',player:arg}
    if(tag===13)return {op:'speed',speed:arg}
    if(tag===18)return {op:'superweapon',weapon:arg,...point(p+11)}
    if(tag===20){
      check(get(p+11)===house||get(p+11)===0xffffffff)
      return {op:'animation',effect:(arg+1)>>>0,x:get(p+15),y:get(p+19),owned:get(p+11)===house}
    }
    if(tag===23)return {op:'sellCell',...point(p+7)}
    if(tag===44)return {op:'planDelete',target:reference(p+7)}
    if(mem[p+11]!==objectTag)throw Error('Invalid actor for multiplayer event '+tag)
    if(actors.has(tag))return tag===6?{op:'stop',unit:arg,target:0}:{op:actors.get(tag),unit:arg}
    if(tag===30||tag===42)return {op:tag===30?'rally':'planConnect',unit:arg,target:reference(p+12)}
    if(tag!==4&&tag!==5)throw Error('Unsupported multiplayer event '+tag)
    const mission=mem[p+12],target=reference(p+14),destination=reference(p+19),follow=reference(p+24)
    check(mem[p+29]<=1)
    const planned=!!mem[p+29]
    if(tag===4&&!target&&!follow&&!planned){
      if(mission===2&&destination?.cell!==undefined)return {op:'move',unit:arg,target:destination.cell}
      if(mission===16&&!destination)return {op:'deploy',unit:arg,target:0}
    }
    return {op:tag===4?'mission':'formation',unit:arg,mission,target,destination,follow,planned}
  }
  function encode(p,o,seat){
    const {op,unit,target}=o,tag=tags.get(op)
    mem[p]=tag
    if(products.has(tag)){
      put(p+7,catalogs[o.kind??'building'][tag===11?0:1])
      put(p+11,o.building??o.index)
      put(p+15,Number(!!o.naval))
      if(tag===11)putPoint(p+19,o)
    }else if(tag===3)put(p+7,o.player)
    else if(tag===13)put(p+7,o.speed)
    else if(tag===18){
      put(p+7,o.weapon)
      putPoint(p+11,o)
    }else if(tag===20){
      put(p+7,o.effect-1)
      put(p+11,o.owned?seat:0xffffffff)
      put(p+15,o.x)
      put(p+19,o.y)
    }else if(tag===23)putPoint(p+7,o)
    else if(tag===44)putRef(p+7,target)
    else if(unit){
      putRef(p+7,{id:unit})
      if(tag===30||tag===42)putRef(p+12,target)
      if(tag===4||tag===5){
        mem[p+12]=op==='move'?2:op==='deploy'?16:o.mission
        if(op==='move')putRef(p+19,{cell:target})
        else if(op!=='deploy'){
          putRef(p+14,target)
          putRef(p+19,o.destination)
          putRef(p+24,o.follow)
          mem[p+29]=Number(o.planned)
        }
      }
    }
  }
  const slot=i=>q+12+i*length
  const time=i=>slot(capacity)+i*4
  let cursor=get(q+8),injectedFull=false
  check(cursor<capacity&&!get(q))
  function take(frame){
    const end=get(q+8),head=get(q+4),n=get(q)
    check(n<=capacity&&head<capacity&&(head+n)%capacity===end)
    if(n<capacity)injectedFull=false
    // The game can append local input while consuming a synchronized batch.
    // Keep its unread prefix. A full ring and an empty one have equal indices.
    const added=n===capacity&&cursor===end&&!injectedFull?capacity:(end+capacity-cursor)%capacity
    if(!added)return
    check(added<=n)
    const orders=[],local=[]
    for(let i=0;i<added;i++){
      const p=slot((cursor+i)%capacity)
      check(mem[p+2]===house&&get(p+3)===frame)
      // Options, exit and save belong to the local UI. Never let a peer
      // open a menu, terminate the game or write a save on another machine.
      if([12,19,29].includes(mem[p])){
        local.push((cursor+i)%capacity)
        continue
      }
      try{
        const order=command(read(p))
        validate(order,house)
        orders.push(order)
      }catch(error){
        throw Error(`Event ${mem[p]} at frame ${frame}: ${error.message}`,{cause:error})
      }
    }
    // Compact local-only events after validating the whole suffix.
    for(const source of local){
      if(source!==cursor){
        mem.copyWithin(slot(cursor),slot(source),slot(source)+length)
        put(time(cursor),get(time(source)))
      }
      cursor=(cursor+1)%capacity
    }
    // The engine copies the next event into the free tail slot, calls
    // timeGetTime, then reads the tail again to commit. A poll inside that
    // call can drain the preceding events. Move the uncommitted slot too,
    // or the engine will commit a previous unit's order a second time.
    if(n<capacity&&cursor!==end){
      mem.copyWithin(slot(cursor),slot(end),slot(end)+length)
      put(time(cursor),get(time(end)))
    }
    put(q+8,cursor)
    put(q,n-orders.length)
    injectedFull=n-orders.length===capacity
    if(orders.length)return orders
  }
  function apply(frame,orders){
    write(frame,orders.map(order=>({...order,house})))
  }
  function applyBatch(frame,inputs,control,validTarget,delayed=false){
    write(frame,control.orders(inputs,validTarget,frame,delayed))
  }
  // Never overwrite the event that the local pump is currently copying.
  function refill(frame,orders){
    const head=get(q+4)
    check(!yr&&get(q)===1&&head<capacity&&(head+1)%capacity===cursor&&
      get(slot(head)+3)===frame&&mem[slot(head)+2]===house)
    write(frame,orders.map(order=>({...order,house})),1)
  }
  function write(frame,orders,pending=0){
    check(Number.isInteger(frame)&&frame>0&&frame<=0xffffffff)
    check(get(q)===pending&&(get(q+4)+pending)%capacity===cursor&&get(q+4)<capacity&&
      get(q+8)===cursor&&orders.length<=capacity-pending)
    // Validate the whole batch before changing even the first slot.
    const checked=orders.map(({house:seat,...order})=>{
      check(Number.isInteger(seat)&&seat>=0&&seat<8)
      const value=command(order)
      validate(value,seat)
      return {seat,value}
    })
    for(const {seat,value} of checked){
      const p=slot(cursor)
      mem.fill(0,p,p+length)
      mem[p+2]=seat
      put(p+3,frame)
      encode(p,value,seat)
      put(time(cursor),0)
      cursor=(cursor+1)%capacity
    }
    put(q+8,cursor)
    put(q,pending+orders.length)
    injectedFull=pending+orders.length===capacity
  }
  return {take,apply,applyBatch,refill}
}
