import assert from 'node:assert/strict'
import {movement,roster} from './conscript-move.mjs'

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
put(unit(4)+0x88,45*256)
assert.equal(tick(81),false)
assert.equal(tick(82),true)
assert.equal(moves.at(-1).ever,1)
assert.equal(moves.at(-1).issued,129)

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
  const step=movement({mem:data,get:read,put:write},7,10000,()=>{},{burst:true,stream:true,adjacent:true})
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
}
