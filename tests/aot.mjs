// Exercise both prelinked modules using the same host as the translation diagnostic.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {resolve} from 'node:path'
import {spawn} from 'node:child_process'
import {createInterface} from 'node:readline'
import {fileURLToPath} from 'node:url'

const dir=resolve(process.argv[2])
const {game,image,entries}=JSON.parse(readFileSync(resolve(dir,'mount.json')))
assert(['ra2','yuri'].includes(game))
assert.equal(image,'assets.bin')
assert(!Object.keys(entries).some(name=>/\.(exe|dll)$/i.test(name)))
for (const sub of ['launcher','.']) {
  const module=new WebAssembly.Module(readFileSync(resolve(dir,sub,'debug.wasm')))
  assert(!WebAssembly.Module.imports(module).some(i=>i.name==='guest_more'))
  assert.equal(readFileSync(resolve(dir,sub,'pe.bin')).readUInt16LE(),0)
}
assert.equal(readFileSync(resolve(dir,'server.bin')).readUInt16LE(),0)
const env={...process.env,C3_EXTEND:'',MEDIA:'skip',PATH:''}
const child=spawn(process.execPath,[fileURLToPath(new URL('./startup.mjs',import.meta.url)),dir],
  {cwd:dir,env,stdio:['ignore','pipe','inherit']})
const done=new Promise((resolve,reject)=>{
  child.once('error',reject)
  child.once('exit',resolve)
})
let first, last, active=false
const intervals=[]
for await (const line of createInterface({input:child.stdout})) {
  if (line.startsWith('FRAME_TIMES ')) {
    if (!active) continue
    const sample=JSON.parse(line.slice(12))
    if (last) intervals.push(sample.now-last.now)
    first??=sample
    last=sample
  } else {
    console.log(line)
    if (line==='dialog:226') active=true
  }
}
assert.equal(await done,0)
if (env.SKIRMISH!=='1') {
  const reference=new URL('../reports/'+(game==='ra2'?'C5':'C3')+'/skip.json',import.meta.url)
  assert.deepEqual(JSON.parse(readFileSync(resolve(dir,'events.json'))),JSON.parse(readFileSync(reference)))
}
if (env.FRAME_TIMES) {
  assert(intervals.length>0)
  intervals.sort((a,b)=>a-b)
  console.log('Distinct RGB565 updates after menu entry',JSON.stringify({
    count:intervals.length+1, elapsedMs:last.now-first.now,
    fps:1000*intervals.length/(last.now-first.now),
    p95Ms:intervals[Math.ceil(intervals.length*.95)-1], maxMs:intervals.at(-1),
    missed120:intervals.filter(ms=>ms>1000/120).length
  }))
}
