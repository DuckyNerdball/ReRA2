// Pinned local event ring. Only high-level orders leave this adapter.
// Call after each guest yield and before resuming the next simulation tick.
const length=111,capacity=128
function check(ok) {
  if(!ok) throw Error('Unsupported or inconsistent mission queue')
}
function validate({op,unit,target}) {
  check(Number.isInteger(unit) && unit>0 && unit<=0xffffffff)
  check(op==='deploy' ? target===0 :
    op==='move' && Number.isInteger(target) && target>=0 && target%1000<512 && target<512000)
}
export function missionQueue(game,{mem,get,put},house) {
  check(game==='ra2'||game==='yuri')
  check(Number.isInteger(house) && house>=0 && house<8)
  const q=game==='ra2'?0xa32338:0xa802c8
  const slot=i=>q+12+i*length
  const time=i=>slot(capacity)+i*4
  let cursor=get(q+8)
  check(cursor<capacity && !get(q))
  function take(frame) {
    const end=get(q+8)
    if(cursor===end)return
    const n=get(q)
    check(n>0 && n<=32 && get(q+4)===cursor && (cursor+n)%capacity===end)
    const orders=[]
    for(let i=0;i<n;i++){
      const p=slot((cursor+i)%capacity)
      check(mem[p]===4 && mem[p+2]===house && get(p+3)===frame && mem[p+11]===0x34)
      check(!mem[p+18] && !mem[p+28] && !mem[p+29])
      const move=mem[p+12]===2
      check((move || mem[p+12]===16) && mem[p+23]===(move?11:0))
      const order={op:move?'move':'deploy',unit:get(p+7),target:move?get(p+19):0}
      validate(order)
      orders.push(order)
    }
    // Hold local orders until the coordinator includes them in a batch.
    put(q+8,cursor)
    put(q,0)
    return orders
  }
  function apply(frame,orders) {
    write(frame,orders.map(({op,unit,target})=>({op,unit,target,house})))
  }
  function applyBatch(frame,inputs,control,validTarget) {
    write(frame,control.orders(inputs,validTarget))
  }
  // Refill behind the last item while the local event pump is copying it.
  // Never move the consumer cursor or overwrite the outstanding event.
  function refill(frame,orders) {
    const head=get(q+4)
    check(game==='ra2' && get(q)===1 && head<capacity &&
      (head+1)%capacity===cursor && get(slot(head)+3)===frame && mem[slot(head)+2]===house)
    write(frame,orders.map(({op,unit,target})=>({op,unit,target,house})),1)
  }
  function write(frame,orders,pending=0) {
    check(Number.isInteger(frame) && frame>0 && frame<=0xffffffff)
    check(get(q)===pending && (get(q+4)+pending)%capacity===cursor && get(q+4)<capacity && get(q+8)===cursor && orders.length<=capacity-pending)
    for(const order of orders)validate(order)
    for(const {op,unit,target,house} of orders){
      const p=slot(cursor)
      mem.fill(0,p,p+length)
      mem[p]=4
      mem[p+2]=house
      put(p+3,frame)
      put(p+7,unit)
      mem[p+11]=0x34
      mem[p+12]=op==='move'?2:16
      if(op==='move'){
        put(p+19,target)
        mem[p+23]=11
      }
      put(time(cursor),0)
      cursor=(cursor+1)%capacity
    }
    put(q+8,cursor)
    put(q,pending+orders.length)
  }
  return {take,apply,applyBatch,refill}
}
