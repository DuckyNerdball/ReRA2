// Local-only skirmish or campaign probe. All diagnostic outputs live in disposable stores.
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {mkdirSync,mkdtempSync,readFileSync,realpathSync,rmSync,symlinkSync,writeFileSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {fileURLToPath} from 'node:url'
import {localStore} from '../tools/local-store.mjs'

const mission=process.argv[3]
const army=process.env.CONSCRIPTS
const output=process.env.ARMY_EXPORT
if(output)assert.equal(army,'10000')
if(army)assert(mission==='sov01t.map' && /^[1-9]\d*$/.test(army) && Number(army)<=10000)
const source=realpathSync(process.argv[2])
// The private save identity includes the exact mount bytes. Resolve the
// image relative to its package without rewriting the fixture's manifest.
const manifest=readFileSync(join(source,'mount.json'))
const mount=JSON.parse(manifest)
const driver=fileURLToPath(new URL('startup.mjs',import.meta.url))
const scratch=mkdtempSync(join(tmpdir(),'rera2-reload-'))
function run(env) {
  const dir=mkdtempSync(join(scratch,'session-'))
  mkdirSync(join(dir,'launcher'))
  for (const name of ['meta.json','pe.bin','server.bin','launcher/meta.json','launcher/pe.bin'])
    symlinkSync(join(source,name),join(dir,name))
  for(const [name,override] of [['debug.wasm','ARMY_MODULE'],['launcher/debug.wasm','ARMY_LAUNCHER']])
    symlinkSync(army && process.env[override]?realpathSync(process.env[override]):join(source,name),join(dir,name))
  writeFileSync(join(dir,'mount.json'),manifest)
  try {
    const log=execFileSync(process.execPath,[driver,dir],{
      cwd:source,env:{MEDIA:'skip',...(army?{CONSCRIPTS:army,ARMY_EXACT:output?'1':'0',ARMY_PROFILE:process.env.ARMY_PROFILE}:{}),...env},encoding:'utf8',timeout:army?1800000:480000,stdio:'pipe'
    })
    if(army)console.log(log.trim())
    return {dir,log}
  } catch(e) {
    if(army)console.error(e.stdout?.slice(-700))
    const miss=e.stdout?.match(/Missing block [^\n]+|unresolved [^\n]+/)
    throw Error(miss?.[0]??e.stderr?.slice(0,500)??e.message)
  }
}

try {
  const terrain=process.env.ARMY_GROUND==='1'
  const survey=join(scratch,'ground.json')
  if(terrain){
    assert(output)
    run({MISSION:mission,CONSCRIPTS:'1',ARMY_EXACT:'0',ARMY_SURVEY:survey})
  }
  const {dir,log}=run({PROBE_SAVE:'portable',...(terrain?{ARMY_GROUND_FILE:survey}:{}),...(mission?{MISSION:mission}:{SKIRMISH:'1'})})
  const boundary=mission?log.match(/guest ticks (\d+) (\d+)/):log.match(/Paused frame range (\d+) (\d+)/)
  assert(boundary && Number(boundary[1])>0,'missing simulation frame')
  if (!mission) assert.equal(boundary[1],boundary[2],'simulation advanced while paused')
  const store=await localStore(join(dir,'user'))
  const names=(await store.keys()).filter(k=>k.startsWith('saves/'+mount.game+'/') && k.endsWith('.sav'))
  assert.equal(names.length,1)
  const file=join(scratch,'transfer.r2save')
  const bytes=new Uint8Array(await (await store.get(names[0])).arrayBuffer())
  writeFileSync(file,bytes)
  const loaded=run({LOAD_SAVE:file})
  const ticks=loaded.log.match(/Loaded save guest ticks (\d+) (\d+)/)
  assert(ticks && ticks[1]===boundary[1] && Number(ticks[2])>=Number(ticks[1])+10,'progress mismatch')
  const restored=await localStore(join(loaded.dir,'user'))
  assert.deepEqual(new Uint8Array(await (await restored.get(names[0])).arrayBuffer()),bytes)
  if(output){
    for(const text of [log,loaded.log])assert.match(text,/PLACED 1 10000 of 10000/)
    writeFileSync(output,bytes,{flag:'wx'})
  }
  console.log(mount.game,names[0].split('/').at(-1),bytes.length,'package bytes, resumed',ticks[1],ticks[2])
} finally { rmSync(scratch,{recursive:true,force:true}) }
