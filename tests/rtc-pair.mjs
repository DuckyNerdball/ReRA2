import {rtcStage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {directBattle,splitFixture} from './pair-endpoint.mjs'
import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'
const game=process.argv[2]
const report=path=>readFileSync(new URL('../reports/'+path,import.meta.url),'utf8').trim().split('\n').map(JSON.parse).find(r=>r.game===game)
const {seeds}=report('F1/results.jsonl')
const expected=report('F4/direct.jsonl')
const {url,dispose}=await rtcStage()
try {
  const args=JSON.stringify([game,seeds,splitFixture(game),directBattle(game)])
  const result=await runChrome("import('/rtc-game.mjs').then(m=>m.verify(..."+args+"))",url,210000)
  console.log(JSON.stringify(result))
  assert.deepEqual(result.paths,[['host','host'],['host','host']])
  assert.equal(result.build,expected.build)
  assert.equal(result.frames,expected.frames)
  assert.deepEqual(result.bases,expected.bases)
  assert.equal(result.simulation,expected.simulation)
} finally {await dispose()}
