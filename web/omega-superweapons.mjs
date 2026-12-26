// E3 No Rush experiment. The caller supplies a snapshot of live buildings
// each simulation tick and applies the returned events to the game.
export const superweaponABI='mo/no-rush/sw/1'
const counter=n=>Number.isSafeInteger(n)&&n>=0
function check(ok){
  if(!ok)throw Error('Invalid No Rush rules, event or state')
}
function flag(s){
  check(/^(yes|true|1|no|false|0)$/i.test(s))
  return /^(yes|true|1)$/i.test(s)
}
const list=s=>s.split(',').map(v=>v.trim().toUpperCase())
function parse(text,ticksPerMinute){
  const sections=new Map()
  let section
  for(const line of text.split('\n')){
    const value=line.split(';',1)[0].trim()
    if(!value)continue
    const match=/^\[([^\]]+)\]$/.exec(value)
    if(match){
      const name=match[1].trim(),id=name.toUpperCase()
      if(!sections.has(id))sections.set(id,{name,keys:new Map()})
      section=sections.get(id)
    }else if(section && value.includes('=')){
      const i=value.indexOf('=')
      section.keys.set(value.slice(0,i).trim().toLowerCase(),value.slice(i+1).trim())
    }
  }
  const rules=[]
  for(const {name,keys} of sections.values()){
    if(!keys.has('sw.initialready'))continue
    const get=key=>keys.get(key)??''
    // This adapter only knows the two finite, unpowered, self-targeting
    // weapon forms in the standalone map-code overlay.
    const type=get('type')
    check(['UnitDelivery','GenericWarhead'].includes(type)&&!flag(get('ispowered'))&&
      get('sw.aitargeting').toLowerCase()==='self'&&flag(get('sw.useaitargeting'))&&
      ['sw.requirestarget','sw.airequirestarget'].every(k=>get(k).toLowerCase()==='land')&&
      get('sw.deferment')==='0')
    const grants=list(get('sw.auxbuildings')).filter(id=>
      list(sections.get(id)?.keys.get('superweapons')??'').includes(name.toUpperCase()))
    const shots=Number(get('sw.shots')),recharge=Math.round(Number(get('rechargetime'))*ticksPerMinute)
    check(grants.length&&counter(shots)&&shots>0&&counter(recharge)&&recharge>0)
    rules.push({name,type,grants,shots,recharge,initial:flag(get('sw.initialready')),
      auto:flag(get('sw.autofire')),manual:flag(get('sw.manualfire'))})
  }
  check(rules.length>0)
  return rules
}

export function omegaSuperweapons(iniText,{ticksPerMinute=900,state}={}){
  check(counter(ticksPerMinute)&&ticksPerMinute>0)
  const rules=parse(iniText,ticksPerMinute)
  const key=JSON.stringify([ticksPerMinute,rules])
  const owners=new Map()
  let frame=-1,closed=false
  function create(owner){
    check(!closed&&counter(owner)&&!owners.has(owner))
    owners.set(owner,rules.map(()=>({due:null,used:0,ready:false})))
  }
  if(state!==undefined){
    check(state?.abi===superweaponABI&&state.key===key&&Array.isArray(state.owners)&&
      (state.frame===-1||counter(state.frame)))
    frame=state.frame
    for(const {owner,slots} of state.owners){
      create(owner)
      check(Array.isArray(slots)&&slots.length===rules.length)
      owners.set(owner,slots.map(({due,used,ready},i)=>{
        const rule=rules[i]
        check(counter(used)&&used<=rule.shots&&typeof ready==='boolean')
        if(due===null)check(!ready&&(used===0||used===rule.shots))
        else check(frame>=0&&counter(due)&&due<=frame+rule.recharge&&used<rule.shots&&
          (!ready||due<=frame))
        return {due,used,ready}
      }))
    }
  }
  const ordered=()=>[...owners.keys()].sort((a,b)=>a-b)
  function save(){
    check(!closed)
    return {abi:superweaponABI,key,frame,owners:ordered().map(owner=>({
      owner,slots:owners.get(owner).map(slot=>({...slot}))
    }))}
  }
  function step(next,buildings,manual=[]){
    check(!closed&&counter(next)&&(frame===-1||next===frame+1))
    const ids=new Set()
    for(const b of buildings){
      check(counter(b.id)&&!ids.has(b.id)&&counter(b.owner)&&typeof b.type==='string'&&
        counter(b.cell)&&typeof b.land==='boolean')
      ids.add(b.id)
    }
    for(const cmd of manual)check(owners.has(cmd.owner)&&rules.some(r=>r.name===cmd.weapon)&&
      counter(cmd.cell)&&typeof cmd.land==='boolean')
    frame=next
    const events=[]
    for(const owner of ordered()){
      const own=buildings.filter(b=>b.owner===owner).sort((a,b)=>a.id-b.id)
      rules.forEach((rule,i)=>{
        const slot=owners.get(owner)[i]
        const grants=own.filter(b=>rule.grants.includes(b.type.toUpperCase()))
        const base={frame,owner,weapon:rule.name}
        if(grants.length&&slot.used<rule.shots){
          slot.due??=frame+(rule.initial?0:rule.recharge)
          if(!slot.ready&&frame>=slot.due){
            slot.ready=true
            events.push({...base,event:'ready'})
          }
        }
        function fire(cell,source){
          slot.used++
          slot.ready=false
          slot.due=slot.used===rule.shots?null:frame+rule.recharge
          events.push({...base,event:'fire',cell,source,type:rule.type,shot:slot.used})
        }
        for(const cmd of manual){
          if(cmd.owner!==owner||cmd.weapon!==rule.name)continue
          const reason=!rule.manual?'disabled':!grants.length?'unavailable':
            !slot.ready?'charging':!cmd.land?'target':null
          if(reason)events.push({...base,event:'rejected',reason,cell:cmd.cell})
          else fire(cmd.cell,'manual')
        }
        if(rule.auto&&slot.ready){
          const target=grants.find(b=>b.land)
          if(target)fire(target.cell,'auto')
        }
      })
    }
    return events
  }
  return {create,step,save,release(owner){check(!closed&&owners.delete(owner))},
    close(){closed=true;owners.clear()}}
}
