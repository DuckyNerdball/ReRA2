import assert from 'node:assert/strict'
import {movement,roster,distanceCensus,targetCensus,formationOrders,infantryGround} from './conscript-move.mjs'

const mem=new Uint8Array(0xa40000),view=new DataView(mem.buffer)
const get=p=>view.getUint32(p,true),put=(p,v)=>view.setUint32(p,v,true)
const host={mem,get,put}
const base=0x1000,house=0x2000,type=0x3000,q=0xa32338
const unit=i=>0x4000+i*0x600
put(0xa35e4c,base)
put(0xa35db4,house)
put(house+0x30,2)
mem.set([69,50,0],type+36)
function add(i){
  const p=unit(i)
  put(base+4*i,p)
  put(0xa35e58,i+1)
  put(p,0x7a3540)
  put(p+16,700+i)
  put(p+108,100)
  put(p+0x1b4,house)
  put(p+0x5a8,type)
  put(p+0x88,(40+i)*256)
  put(p+0x8c,50*256)
}
function drain(){
  put(q+4,get(q+8))
  put(q,0)
}

for(let i=0;i<131;i++)add(i)
put(unit(0)+108,0)
put(unit(1)+0x1b4,house+256)
put(unit(2)+0x5a8,type+256)
const live=roster(host)
assert.equal(live.size,128)
assert.deepEqual(live.get(703),{x:43*256,y:50*256})

const drains=[],moves=[]
const tick=movement(host,10,129,(event,data)=>{
  if(event==='DRAIN')drains.push(data)
  if(event==='MOVE')moves.push(JSON.parse(data))
})
assert.equal(tick(10),false)
assert.equal(get(q),0)
add(131) // Reinforcement fills the vacancy before selection.
tick(11)
assert.equal(get(q),128)
assert.equal(get(q+8),0) // Full ring wraps back to the start.
for(let i=0;i<128;i++)assert.equal(get(q+12+111*i+7),703+i)

put(unit(3)+108,0)
add(132)
put(base+4*4,unit(132))
put(base+4*132,unit(4))
tick(21)
assert.equal(get(q),128)
assert.equal(moves.at(-1).alive,128)
assert.equal(moves.at(-1).ever,0)
drain()
tick(22)
assert.equal(get(q),1)
assert.equal(get(q+12+7),831)
put(unit(132)+0x88,99*256) // Late reinforcement is outside the selected IDs.
assert.equal(tick(51),false)
assert.equal(moves.at(-1).ever,0)
assert.deepEqual(drains,[])
drain()
tick(52)
assert.deepEqual(drains,[52])
// ID 704 passes through its assigned cell and leaves before the last sample.
put(unit(4)+0x88,50*256)
put(unit(4)+0x8c,56*256)
tick(61)
assert.equal(moves.at(-1).visited,1)
assert.equal(moves.at(-1).atTarget,1)
tick(71)
assert.equal(moves.at(-1).visited,1)
put(unit(4)+0x88,45*256)
assert.equal(tick(81),false)
assert.equal(tick(82),true)
assert.equal(moves.at(-1).ever,1)
assert.equal(moves.at(-1).issued,129)
assert.equal(moves.at(-1).visited,1)
assert.equal(moves.at(-1).atTarget,0)

// Model the three independent RA2 cursors, including non-zero initial heads.
// Interleaving with unrelated yields must not overwrite a live final event.
{
  const data=new Uint8Array(32*1024*1024),v=new DataView(data.buffer)
  const read=p=>v.getUint32(p,true),write=(p,n)=>v.setUint32(p,n,true)
  const ring=0x866270,dispatch=0xa35f30,stack=0x7000
  const x={stack:()=>stack},slot=(r,i)=>r+12+i*111
  const list=0x10000
  write(0xa35e4c,list)
  write(0xa35e58,10000)
  write(0xa35db4,house)
  data.set([69,50,0],type+36)
  for(let i=0;i<10000;i++){
    const p=0x1000000+i*0x600
    write(list+i*4,p)
    write(p,0x7a3540)
    write(p+16,100+i)
    write(p+108,100)
    write(p+0x1b4,house)
    write(p+0x5a8,type)
    write(p+0x88,(40+i%100)*256)
    write(p+0x8c,(50+Math.floor(i/100))*256)
  }
  write(dispatch+4,231)
  write(dispatch+8,231)
  const visits=[]
  const log=(event,...args)=>{if(event==='FIRST_VISIT')visits.push(args)}
  const step=movement({mem:data,get:read,put:write},7,10000,log,{burst:true,stream:true,adjacent:true,windowSteps:180})
  step(7)
  const ids=new Set()
  for(let i=0;i<10000;i++){
    const p=slot(q,read(q+4))
    data.copyWithin(slot(ring,i),p,p+111)
    write(stack,0x623a57)
    step.pump(7,x)
    write(q+4,(read(q+4)+1)%128)
    write(q,read(q)-1)
    write(ring,i+1)
    write(ring+8,i+1)
  }
  for(let i=0;i<256;i++){
    const p=slot(ring,i)
    data.copyWithin(slot(dispatch,read(dispatch+8)),p,p+111)
    write(stack,0x628c86)
    step.pump(7,x)
    write(dispatch+8,(read(dispatch+8)+1)%256)
    write(dispatch,i+1)
  }
  write(ring,0)
  for(let i=0;i<10000;i++){
    const p=slot(dispatch,read(dispatch+4)),n=read(dispatch)
    assert(n>0 && n<=256)
    write(stack,0x123456)
    step.pump(7,x)
    assert.equal(read(dispatch),n)
    write(stack,0x6290fd)
    step.pump(7,x)
    assert.deepEqual(data.subarray(p,p+111),data.subarray(slot(ring,i),slot(ring,i)+111))
    ids.add(read(p+7))
    write(dispatch+4,(read(dispatch+4)+1)%256)
    write(dispatch,read(dispatch)-1)
  }
  assert.equal(ids.size,10000)
  assert.equal(read(dispatch),0)
  step(8)
  write(0x1000000+0x88,41*256)
  assert.equal(step(116),false)
  assert.equal(step(185),false)
  assert.equal(step(186),true)
  assert.deepEqual(visits,[[116,100,50041]])
  assert.throws(()=>movement(host,1,1,log,{burst:true,windowSteps:109}),/110/)
}

// Several references to one ordered cell count as one unit. Ignore unrelated
// live IDs, preserve missing map slots, and distinguish arrival from movement.
{
  const cells=0x120000,ptr=0x740000
  put(0x8324e0+0x138,cells)
  put(cells+4*(50*512+45),ptr)
  put(unit(5)+0x20,ptr)
  put(unit(5)+0x40,ptr)
  put(unit(6)+0x20,ptr)
  const before=mem.slice()
  const ordered=[{unit:705,target:50045},{unit:706,target:50045},{unit:707,target:50048}]
  const counts=targetCensus(host,ordered,roster(host),new Set([705,707]))
  assert.deepEqual(counts,{alive:3,missing:1,matched:2,changed:1,arrived:1,offsets:[['20',2],['40',1]]})
  assert.deepEqual(mem,before)
}

{
  const cells=0x120000
  put(0x8324e0+0x138,cells)
  const selected=new Map([1,2,3,4].map(id=>[id,{x:50*256,y:50*256}]))
  const units=new Map([...selected,[5,{x:56*256,y:55*256}]])
  for(const [x,y] of [[56,55],[55,56],[55,55]])put(cells+4*(y*512+x),0x740000)
  const orders=formationOrders(host,selected,units)
  assert.deepEqual(orders.map(o=>o.target),[55055,55055,55055,56055])
  put(cells+4*(56*512+55),0)
  assert.throws(()=>formationOrders(host,selected,units),/No valid formation/)
  put(cells+4*(50*512+61),0x740000)
  assert.equal(formationOrders(host,selected,units).at(-1).target,50061)
}

// Live but not yet on-map units must not use one of the selected slots.
{
  const cells=0x120000
  put(0xa35e58,3)
  for(let i=0;i<3;i++)add(i)
  put(0x8324e0+0x138,cells)
  put(cells+4*(50*512+41),0x740000)
  const placed=[]
  const select=movement(host,1,2,(event,frame,n)=>{
    if(event==='PLACED')placed.push([frame,n])
  },{placed:true})
  select(1)
  assert.equal(get(q),0)
  put(cells+4*(50*512+42),0x740004)
  const first=get(q+8)
  select(2)
  assert.deepEqual(placed,[[1,1],[2,2]])
  assert.equal(get(q),2)
  assert.equal(get(q+12+111*first+7),701)
  assert.equal(get(q+12+111*((first+1)%128)+7),702)
}

// Ground routing rejects occupied scenery and zones isolated from the start.
// A departing group may share its start as a destination on a crowded map.
{
  const cells=0x120000,unit={x:50*256,y:50*256}
  put(0x8324e0+0x138,cells)
  const selected=new Map([[1,unit]])
  const units=new Map([...selected,[2,{x:56*256,y:55*256}]])
  const ground=new Map([[50050,{zone:1,free:false}],[55056,{zone:1,free:false}],
    [56055,{zone:2,free:true}],[55055,{zone:1,free:false}]])
  for(const key of ground.keys())put(cells+4*(Math.floor(key/1000)*512+key%1000),0x740000)
  assert.equal(formationOrders(host,selected,units,ground)[0].target,55056)
  ground.get(55055).free=true
  assert.equal(formationOrders(host,selected,units,ground)[0].target,55055)
  ground.set(50051,{zone:1,free:true})
  put(cells+4*(50*512+51),0x740004)
  assert.equal(formationOrders(host,selected,units,ground,true)[0].target,50051)
  assert.equal(formationOrders(host,selected,units,ground)[0].target,55055)
  ground.delete(50050)
  assert.throws(()=>formationOrders(host,selected,units,ground),/off ground/)
}

{
  const map=0x8324e0,grid=0x120000,zones=0x600000,regions=0x610000
  const x=48,y=96,cell=0x740000
  add(0)
  put(map+0x138,grid)
  put(grid+4*(512*y+x),cell)
  put(map+0xf0,55)
  put(map+0xf4,100)
  put(map+0x64,regions)
  put(map+0x68,156*156)
  put(type+0x500,2)
  put(map+0x18+8,zones)
  put(regions+4*(x+156*y),3<<16)
  view.setUint16(zones+6,73,true)
  put(type+0x5a4,1)
  put(cell+0xec,7)
  const speed=0x850ea0+36*7+4
  const inspect=()=>infantryGround(host).get(96048)
  assert.equal(inspect(),undefined)
  view.setFloat32(speed,0.9,true)
  assert.deepEqual(inspect(),{zone:73,free:true})
  mem[cell+0x124]=1
  assert.deepEqual(inspect(),{zone:73,free:false})
  put(cell+0x140,256)
  assert.equal(inspect(),undefined)
}

{
  const {surveyStarts}=await import('./conscript.mjs')
  const ground=new Map([1,2,3,4,5,6,7].map((key,i)=>[key,{
    zone:[0xffff,1,2,3,3,3,2][i],free:i!==4
  }]))
  assert.deepEqual(surveyStarts(ground,10),[3,7,4,6])
  assert.throws(()=>surveyStarts(ground,16),/Insufficient/)
}

{
  const pos=(x,y)=>({x:x*256,y:y*256})
  const start=new Map([1,2,3,4,5].map(id=>[id,pos(7,10)]))
  const units=new Map([[1,pos(10,14)],[2,pos(7.75,10)],[3,pos(4,6)],[4,pos(8,10)]])
  const orders=[1,2,3,4,5].map(unit=>({unit,target:unit===4?10009:14010}))
  const stats=distanceCensus(start,units,orders,new Set([14010]))
  assert.deepEqual(stats.occupied,{alive:3,leftCell:2,closer:1,farther:1,maxTravel:5,maxGain:5,withinOne:1})
  assert.deepEqual(stats.vacant,{alive:1,leftCell:1,closer:1,farther:0,maxTravel:1,maxGain:1,withinOne:1})
}
