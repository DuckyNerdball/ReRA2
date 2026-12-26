import assert from 'node:assert/strict'
import {skirmishRequest} from '../web/skirmish.mjs'
import {maps} from '../web/battle-maps.mjs'

for (const game of ['ra2','yuri']) {
  const catalog=maps[game]
  assert.equal(new Set(catalog.map(m=>m.id)).size,catalog.length)
  for (const entry of catalog) {
    const players=Array.from({length:entry.capacity},(_,color)=>({country:color,ai:color%3,color}))
    const rules={players,map:entry.id,credits:7000,units:3,speed:5,shortGame:false,
      crates:true,redeploy:true,superWeapons:true}
    const request=skirmishRequest(game,rules)
    assert.equal(request.players.length,entry.capacity)
    for(const patch of [{speed:7},{players:[]},{map:-1},{credits:9001},{units:-1},{crates:1},
      {players:[players[0],players[0]]},{players:[...players,players[1]]},
      {players:[players[0],{country:10,color:1,ai:2}]}])
      assert.throws(()=>skirmishRequest(game,{...rules,...patch}))
  }
}
console.log('Battle catalogs, roster limits and rule validation OK')
