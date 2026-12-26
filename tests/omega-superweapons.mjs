import assert from 'node:assert/strict'
import {readFile} from 'node:fs/promises'
import {join} from 'node:path'
import {omegaSuperweapons} from '../web/omega-superweapons.mjs'

const yard={id:5,owner:0,type:'Yard',cell:123,land:true}
const input={owner:0,weapon:'Probe',cell:240,land:true}
const ini=`[Yard]
SuperWeapons=Probe
[Probe]
Type=UnitDelivery
IsPowered=no
RechargeTime=.1
SW.RequiresTarget=land
SW.AIRequiresTarget=land
SW.AITargeting=Self
SW.UseAITargeting=yes
SW.InitialReady=false
SW.AutoFire=no
SW.ManualFire=1
SW.Deferment=0
SW.AuxBuildings=Yard
SW.Shots=2`
const manual=omegaSuperweapons(ini,{ticksPerMinute:10})
manual.create(0)
assert.equal(manual.step(0,[yard],[input])[0].reason,'charging')
assert.deepEqual(manual.step(1,[yard]).map(e=>e.event),['ready'])
assert.equal(manual.step(2,[yard],[{...input,land:false}])[0].reason,'target')
assert.equal(manual.step(3,[],[input])[0].reason,'unavailable')
const [first,duplicate]=manual.step(4,[yard],[input,input])
assert.deepEqual([first.cell,first.source,duplicate.reason],[240,'manual','charging'])
const snapshot=manual.save()
assert.throws(()=>omegaSuperweapons(ini,{state:snapshot}))
assert.throws(()=>omegaSuperweapons(ini.replace('Fire=no','Fire=yes'),{ticksPerMinute:10,state:snapshot}))
assert.throws(()=>omegaSuperweapons(ini,{ticksPerMinute:10,state:{...snapshot,abi:'older'}}))
const restored=omegaSuperweapons(ini,{ticksPerMinute:10,state:snapshot})
snapshot.owners[0].slots[0].used=0
assert.throws(()=>restored.step(4,[yard]))
assert.deepEqual(restored.step(5,[yard],[input]),manual.step(5,[yard],[input]))
assert.deepEqual(restored.step(6,[yard]),[])
restored.release(0)
assert.deepEqual(restored.step(7,[yard]),[])
restored.close()
assert.throws(()=>restored.step(8,[]))
assert.throws(()=>restored.save())
console.log('No Rush control, manual, cooldown, lifecycle and save validation passed')

if(process.argv.length>2){
  const roots=process.argv.slice(2)
  async function overlay(file){
    for(const root of roots.toReversed()){
      try{return await readFile(join(root,'INI',file),'utf8')}
      catch(error){if(error.code!=='ENOENT')throw error}
    }
    throw Error('Missing '+file)
  }
  const maps=await overlay('MentalOmegaMaps.ini')
  assert.match(maps,/\[No Rush\][^[]*MultiplayerOnly=true/i)
  const actual=await overlay('Map Code/No Rush.ini')
  const sim=omegaSuperweapons(actual)
  for(const owner of [3,0,2,1])sim.create(owner)
  const yards=['GACNST','NACNST','YACNST','FACNST'].map((type,owner)=>({
    type,owner,id:5+owner,land:true,cell:123+owner
  }))
  yards.push({...yards[0],id:9,cell:900})
  const fire=events=>events.filter(e=>e.event==='fire')
  const commands=['CeasefireSpawn','CeasefireSpecial'].map(weapon=>({...input,weapon}))
  const first=sim.step(1,yards.toReversed(),commands)
  assert.deepEqual(first.filter(e=>e.event==='rejected').map(e=>e.reason),['disabled','disabled'])
  assert.equal(first.filter(e=>e.event==='ready').length,8)
  assert.deepEqual(fire(first).map(e=>[e.owner,e.cell,e.source,e.type]),[0,1,2,3].flatMap(owner=>
    ['UnitDelivery','GenericWarhead'].map(type=>[owner,123+owner,'auto',type])))
  const replay=omegaSuperweapons(actual,{state:JSON.parse(JSON.stringify(sim.save()))})
  const frames=[]
  for(let frame=2;frame<=6100;frame++){
    const events=sim.step(frame,yards)
    assert.deepEqual(events,replay.step(frame,yards.toReversed()))
    for(const shot of fire(events)){
      assert.equal(shot.weapon,'CeasefireSpecial')
      if(shot.owner===0)frames.push(shot.frame)
    }
  }
  assert.deepEqual(frames,Array.from({length:41},(_,i)=>145+i*144))
  assert.deepEqual(sim.save(),replay.save())
  const deferred=omegaSuperweapons(actual)
  deferred.create(0)
  assert.deepEqual(fire(deferred.step(1,[{...yards[0],land:false}])),[])
  const deferredReplay=omegaSuperweapons(actual,{state:deferred.save()})
  assert.equal(fire(deferredReplay.step(2,yards)).length,2)
  console.log('Local No Rush overlay, 4 owners, 6100 ticks, ready and reload replay passed')
}
