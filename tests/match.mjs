import {generate} from '../web/random-map.mjs'
import {parseMap} from '../web/maps.mjs'
import assert from 'node:assert/strict'
import {configureMatch,skirmishRequest} from '../web/skirmish.mjs'
import {maps,modes} from '../web/battle-maps.mjs'

for (const game of ['ra2','yuri']) {
  const catalog=maps[game]
  assert.equal(new Set(catalog.map(m=>m.id)).size,catalog.length)
  for (const entry of catalog) {
    const players=Array.from({length:entry.capacity},(_,color)=>({country:color,ai:color%3,color}))
    const rules={mode:modes.find(m=>entry.tags.includes(m[3]))[0],players,map:entry.id,credits:7000,units:3,speed:5,shortGame:false,
      crates:true,redeploy:true,superWeapons:true}
    assert.equal(skirmishRequest(game,{...rules,speed:undefined}).speed,4)
    for(const [mode,,,tag] of modes) {
      if(entry.tags.includes(tag))assert.equal(skirmishRequest(game,{...rules,mode}).mode,mode)
      else assert.throws(()=>skirmishRequest(game,{...rules,mode}))
    }
    const request=skirmishRequest(game,rules)
    assert.equal(request.players.length,entry.capacity)
    for(const patch of [{speed:7},{players:[]},{map:-1},{credits:9001},{units:-1},{crates:1},
      {players:[players[0],players[0]]},{players:[...players,players[1]]},
      {players:[players[0],{country:10,color:1,ai:2}]}])
      assert.throws(()=>skirmishRequest(game,{...rules,...patch}))
  }
}
console.log('Battle catalogs, roster limits and rule validation OK')

// Exercise the native registration inputs independently of the roster validator.
for(const game of ['ra2','yuri']){
  const ra2=game==='ra2',session=ra2?0xa3d298:0xa8b238,table=ra2?0xa3d8dc:0xa8b8cc
  const mem=new Uint8Array(0xb00000),view=new DataView(mem.buffer)
  const get=p=>view.getUint32(p,true),put=(p,v)=>view.setUint32(p,v,true)
  const cpu={enterGuest(){},stack:()=>0x1000}
  put(session,5)
  put(session-8,0x2000)
  put(table+12,1)
  put(table,0x4000)
  put(0x4000,0x5000)
  mem.set(new TextEncoder().encode('test.map\0'),0x5000+88)
  for(let country=0;country<(ra2?9:10);country++)for(let color=0;color<8;color++){
    const players=[{country,color},{country:3,color:(color+1)%8,ai:1}]
    const match=skirmishRequest(game,{map:0,players,credits:10000,units:5,
      shortGame:true,crates:false,superWeapons:false,redeploy:true})
    configureMatch(cpu,mem,get,put,match)
    assert.equal(get(ra2?0xa3d3bc:0xa8b3ac),country)
    assert.equal(get(ra2?0xa3d3b4:0xa8b394),color)
    assert.equal(get(session+100),players[1].country)
    assert.equal(get(session+132),players[1].color)
  }
}
console.log('Independent skirmish countries and colors OK')

for(const size of [68,88,112]){
  const spec={size,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:8,seed:314}
  const {text,rgb}=generate(spec)
  assert(text.startsWith('[Preview]'))
  assert.equal(text,generate(spec).text)
  for(const game of Object.keys(maps)){
    const parsed=parseMap(game,text,true)
    assert.equal(parsed.max,8)
    assert.deepEqual(parsed.preview.rgb,rgb)
  }
  assert.throws(()=>generate({...spec,players:9}))
}
const rules={mode:1,map:174,credits:5000,units:0,speed:4,crates:false,redeploy:true,superWeapons:false,shortGame:true}
const players=[0,1,0].map((team,i)=>({country:i,team,position:i,color:i,ai:1}))
assert.equal(skirmishRequest('yuri',{...rules,players}).players[2].team,0)
for(const patch of [{team:0},{team:4},{position:0}])
  assert.throws(()=>skirmishRequest('yuri',{...rules,players:[players[0],{...players[1],...patch}]}))
assert.throws(()=>skirmishRequest('yuri',{...rules,players,mode:2}))
console.log('Random terrain, previews, player starts and teams OK')
