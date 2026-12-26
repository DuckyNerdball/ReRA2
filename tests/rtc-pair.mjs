import {createHash} from 'node:crypto'
import {pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {directBattle,splitFixture} from './pair-endpoint.mjs'
import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'
const game=process.argv[2]
const report=path=>readFileSync(new URL('../reports/'+path,import.meta.url),'utf8').trim().split('\n').map(JSON.parse).find(r=>r.game===game)
const {seeds}=report('F1/results.jsonl')
const shared=process.argv[3]==='shared'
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
    const sums=JSON.parse(readFileSync(new URL('checksums.json',source)))
    assert.equal(wasm,sums[game+'.wasm'])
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
  const args=JSON.stringify([game,seeds,fixture,directBattle(game)])
  const result=await runChrome("import('/rtc-game.mjs').then(m=>m.verify(..."+args+"))",url,210000)
  console.log(JSON.stringify(result))
  assert.deepEqual(result.paths,[['host','host'],['host','host']])
  assert.equal(result.build,build)
  assert.equal(result.frames,expected.frames)
  assert.deepEqual(result.bases,expected.bases)
  if(pointer)assert.deepEqual(result.inputs,expected.events.map(({seq,...event})=>event))
  assert.equal(result.simulation,expected.simulation)
} finally {await dispose()}
