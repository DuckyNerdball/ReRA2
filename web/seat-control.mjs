// Yuri discards a preliminary house list during loading. The first vehicle
// identifies the final list, before the engine centers the tactical view.
export function bindAtSpawn(game,host,local,scripted=false,count=2) {
  const yr=game==='yuri'
  if(host.get((yr?0x8b4108:0x866198)+16)===0)return
  if(host.get(yr?0xa8ed84:0xa40d2c)!==0)throw Error('Missed spawn window')
  return seatControl(game,host,local,scripted,count)
}

export function seatControl(game,{get,put,mem},local,scripted=false,count=2) {
  const yr=game==='yuri'
  const houses=yr?0xa80228:0xa32298,units=yr?0x8b4108:0x866198
  const player=yr?0xa83d4c:0xa35db4,human=yr?0x1ec:0x134
  const owner=yr?0x21c:0x1b4,xyz=yr?0x9c:0x88
  function require(ok) {if(!ok)throw Error('Invalid house or unit ownership')}
  require((yr||game==='ra2')&&Number.isInteger(count)&&count>=1&&count<=8&&Number.isInteger(local)&&local>=0&&local<count)
  const total=get(houses+16)
  require(get(yr?0xa8ed84:0xa40d2c)<=1&&(scripted && yr?total>count+2 && total<=10:total===count+2))
  const house=i=>get(get(houses+4)+4*i)
  const seats=Array.from({length:count},(_,i)=>house(i))
  function verify(){
    for(const [i,h] of seats.entries())
      require(h===house(i)&&get(h)===(yr?0x7ea8a0:0x7a2de0)&&get(h+0x30)===i)
  }
  verify()
  require(get(player)===seats[0])
  for(const [i,h] of seats.entries())
    require(mem[h+human]===Number(i===0)&&mem[h+human+1]===Number(i===0))
  for(const [i,h] of seats.entries()){
    mem[h+human]=1
    mem[h+human+1]=Number(i===local)
  }
  put(player,seats[local])
  function roster(){
    verify()
    require(get(player)===seats[local])
    const result=new Map(),n=get(units+16)
    require(n<=4096)
    for(let i=0;i<n;i++) {
      const p=get(get(units+4)+i*4)
      require(get(p)===(yr?0x7f5c70:0x7addf8))
      const seat=seats.indexOf(get(p+owner)),id=get(p+16)
      const health=get(p+108)|0
      if(seat<0||health<=0)continue
      require(id>0&&!result.has(id))
      result.set(id,{seat,id,health,x:get(p+xyz),y:get(p+xyz+4)})
    }
    return result
  }
  function orders(inputs,validTarget){
    require(inputs.length===count)
    const live=roster(),orders=[]
    for(const [i,{seat,commands}] of inputs.entries()){
      require(i===seat&&Array.isArray(commands)&&commands.length<=32)
      for(const {op,unit,target} of commands) {
        const actor=live.get(unit)
        require(actor?.seat===i&&validTarget(actor,op,target))
        orders.push({op,unit,target,house:i})
      }
    }
    return orders
  }
  return {roster,orders}
}
