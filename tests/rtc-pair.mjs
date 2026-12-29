import {createHash} from 'node:crypto'
import {pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {backgroundPair} from './rtc-background.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {directBattle,splitFixture} from './pair-endpoint.mjs'
import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'
const game=process.argv[2]
const report=path=>readFileSync(new URL('../reports/'+path,import.meta.url),'utf8').trim().split('\n').map(JSON.parse).find(r=>r.game===game)
const {seeds}=report('F1/results.jsonl')
const group=process.argv[3]==='group'
const orders=process.argv[3]==='orders'
const construction=orders||process.argv[3]==='construction'
const tabs=(group||construction)&&process.argv.includes('--tabs')
const shared=process.argv[3]==='shared'||construction||group
const pointer=process.argv[3]==='pointer'||shared
const expected=report(pointer?'F4/pointer.jsonl':'F4/spawn.jsonl')
let peer,build=expected.build
const root=shared && process.env.TEST_STAGE?pathToFileURL(process.env.TEST_STAGE+'/'):stage
if(pointer){
  const profile=JSON.parse(readFileSync(new URL('versions.json',root)))[game]
  const config=JSON.parse(readFileSync(new URL(profile.config,root)))
  const source=shared?new URL(config.wasm,root):new URL('../build/peer-'+game+'/debug.wasm',import.meta.url)
  const wasm=createHash('sha256').update(readFileSync(source)).digest('hex')
  if(shared) {
    if(!construction&&!group){
      const sums=JSON.parse(readFileSync(new URL('checksums.json',source)))
      assert.equal(wasm,sums[game+'.wasm'])
    }
    build=wasm
  } else {
    assert.equal(wasm,expected.build)
    assert.equal(JSON.parse(readFileSync(new URL('peer.json',source))).source,profile.workingSet)
    peer={path:new URL(config.wasm,'http://127.0.0.1/').pathname,source}
  }
}
const {url,dispose}=await rtcStage(peer,root)
try {
  const fixture={...splitFixture(game,pointer),pointer,peerBuild:pointer?build:undefined}
  if(process.argv.includes('--lookahead'))fixture.delay=tabs?2:4
  if(group)Object.assign(fixture,{group,tabs,end:240})
  if(group&&process.argv.includes('--bursts'))Object.assign(fixture,{groupMs:520,delay:4,maxDelay:32,end:300})
  if(construction)Object.assign(fixture,{construction,tabs,orders,end:fixture.deploy+(orders?2140:1010)})
  const args=JSON.stringify([game,seeds,fixture,directBattle(game)])
  const runner=process.argv.includes('--background')?backgroundPair:runChrome
  const result=await runner("import('/rtc-game.mjs').then(m=>m.verify(..."+args+"))",url,construction?360000:210000)
  console.log(JSON.stringify(result))
  assert.deepEqual(result.paths,tabs?[]:[['host','host'],['host','host']])
  assert.equal(result.build,build)
  if(group){
    const {ids,deployed,standing}=result.group
    if(fixture.groupMs)assert(result.group.moved)
    assert.equal(ids.length,5)
    assert.equal(new Set(ids).size,5)
    assert.deepEqual(deployed,Array(5).fill(28))
    assert(standing.every(sequence=>sequence!==27&&sequence!==28))
    const sent=result.inputs.flatMap(i=>i.commands)
    for(const op of ['deployUnit','move','stop']){
      const commands=sent.filter(c=>c.op===op)
      const times=op==='deployUnit'?2:1
      assert.equal(commands.length,5*times,op)
      for(let i=0;i<times;i++)assert.deepEqual(new Set(commands.slice(5*i,5*i+5).map(c=>c.unit)),new Set(ids))
    }
  }else if(orders){
    const host=result.inputs.filter(e=>e.seat===0).flatMap(e=>e.commands)
    assert(host.some(o=>o.op==='produce'&&o.kind==='infantry'))
    assert(host.some(o=>o.op==='place'&&o.building===3))
    assert(host.some(o=>o.op==='release'&&o.kind==='infantry'&&o.index===-1))
    assert(host.some(o=>o.op==='sell'))
    assert.equal(result.population[2][1],result.population[1][1]-1)
    for(const seat of [0,1]){
      const sent=result.inputs.filter(e=>e.seat===seat).flatMap(e=>e.commands)
      const group=age=>result.inputs.find(e=>e.seat===seat&&e.frame===fixture.deploy+age).commands
      const moves=group(1810),attacks=group(1830)
      assert(moves.length>=2&&moves.every(o=>o.op==='move'))
      assert(attacks.every(o=>o.op==='mission'&&o.mission===1))
      assert.deepEqual(moves.map(o=>o.unit),attacks.map(o=>o.unit))
      for(const op of ['scatter','stop','rally','repair'])assert(sent.some(o=>o.op===op))
      for(const m of [1,5])assert(sent.some(o=>o.op==='mission'&&o.mission===m))
    }
    assert(result.population[1][0]>result.population[0][0])
  }else if(construction){
    const commands=i=>result.inputs.filter(e=>e.seat===i&&e.frame>fixture.deploy).flatMap(e=>e.commands)
    const [x,y]=game==='ra2'?[131,77]:[63,29]
    const buildPower={op:'build',building:0},hold={op:'hold',building:0}
    assert.deepEqual(commands(0),[buildPower,hold,buildPower,{op:'place',building:0,x,y},{op:'build',building:3}])
    assert.deepEqual(commands(1),[buildPower,hold,{op:'cancel',building:0}])
    assert.deepEqual(result.bases.slice(0,2),expected.bases)
    assert.equal(result.bases.length,4)
    const [power,barracks]=result.bases.slice(2)
    assert(power.seat===0 && power.health===750 && power.x>>8===x && power.y>>8===y)
    assert(barracks.seat===0 && barracks.health===500 && barracks.x===0 && barracks.y===0)
  }else{
    assert.equal(result.frames,expected.frames)
    assert.deepEqual(result.bases,expected.bases)
    if(pointer)assert.deepEqual(result.inputs,expected.events.map(({seq,...event})=>event))
    assert.equal(result.simulation,expected.simulation)
  }
} finally {await dispose()}
