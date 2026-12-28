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
  // The native Techno vector includes infantry, vehicles, aircraft and
  // buildings, including neutral objects that may carry a player's bomb.
  const technos=yr?0xa8ec78:0xa40c20
  const tables=yr?[0x7f5c70,0x7eb058,0x7e22a4,0x7e3ebc]:[0x7addf8,0x7a3540,0x79b12c,0x79cbbc]
  function actors(){
    verify()
    require(get(player)===seats[local])
    const n=get(technos+16),list=get(technos+4)
    if(!n)return roster()
    require(n<=65536&&list&&list+n*4<=mem.length)
    const result=new Map()
    for(let i=0;i<n;i++){
      const p=get(list+i*4)
      require(p&&p+owner+4<=mem.length&&tables.includes(get(p)))
      const id=get(p+16),health=get(p+108)|0
      if(health<=0)continue
      require(id&&!result.has(id))
      result.set(id,{seat:seats.indexOf(get(p+owner)),id,health,x:get(p+xyz),y:get(p+xyz+4),p})
    }
    return result
  }
  // Pending orders may outlive a unit (e.g. a second click on a deploying
  // MCV). Only discard them before sending, so all seats get the same list.
  function currentOrders(commands){
    let live
    return commands.filter(({unit,op})=>{
      if(unit===undefined)return true
      live??=actors()
      const actor=live.get(unit)
      if(op==='detonate')return actor?.p&&get(actor.p+0x38)
      return actor?.seat===local
    })
  }
  function orders(inputs,validTarget,frame,delayed=false){
    require(inputs.length===count)
    const orders=[]
    let live
    for(const [i,{seat,commands}] of inputs.entries()){
      require(i===seat&&Array.isArray(commands)&&commands.length<=32)
      for(const command of commands){
        const {op,unit,target}=command
        if(op==='ally')require(command.player<count&&command.player!==seat)
        if(unit!==undefined){
          live??=actors()
          const actor=live.get(unit)
          // A delayed order can outlive its unit, owner or attached bomb.
          // Resolve against the same execution tick on every machine.
          if(delayed&&(!actor||(op!=='detonate'&&actor.seat!==i)))continue
          if(op==='detonate'){
            // The bomb belongs to the issuing house, its carrier may not.
            const bomb=actor?.p&&get(actor.p+0x38)
            if(delayed&&!bomb)continue
            require(bomb&&bomb+0x30<=mem.length&&get(bomb)===(yr?0x7e3d10:0x79ca08)&&
              get(bomb+0x2c)===actor.p&&get(bomb+0x28)===seats[i])
          }else{
            if(actor?.seat!==i){
              const reason=actor?'owner '+actor.seat:'no live unit'
              throw Error(`Unit ownership mismatch at frame ${frame}: seat ${i}, ${op} ${unit}, ${reason}`)
            }
            if(op==='move'||op==='deploy')require(validTarget(actor,op,target))
          }
        }
        orders.push({...command,house:i})
      }
    }
    return orders
  }
  return {roster,orders,currentOrders}
}
