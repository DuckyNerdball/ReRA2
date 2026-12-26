// Local-only skirmish or campaign probe. All diagnostic outputs live in disposable stores.
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {mkdtempSync,readFileSync,realpathSync,rmSync,symlinkSync,writeFileSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join,resolve} from 'node:path'
import {fileURLToPath} from 'node:url'
import {localStore} from '../tools/local-store.mjs'

const mission=process.argv[3]
const army=process.env.CONSCRIPTS
if(army)assert(mission==='sov01t.map' && /^[1-9]\d*$/.test(army) && Number(army)<=10000)
const source=realpathSync(process.argv[2])
const mount=JSON.parse(readFileSync(join(source,'mount.json')))
mount.image=resolve(source,mount.image)
const driver=fileURLToPath(new URL('startup.mjs',import.meta.url))
const scratch=mkdtempSync(join(tmpdir(),'rera2-reload-'))
function run(env) {
  const dir=mkdtempSync(join(scratch,'session-'))
  for (const name of ['launcher','meta.json','pe.bin','server.bin','debug.wasm'])
    symlinkSync(join(source,name),join(dir,name))
  writeFileSync(join(dir,'mount.json'),JSON.stringify(mount))
  try {
    const log=execFileSync(process.execPath,[driver,dir],{
      env:{MEDIA:'skip',...(army?{CONSCRIPTS:army,ARMY_PROFILE:process.env.ARMY_PROFILE}:{}),...env},encoding:'utf8',timeout:army?1800000:480000,stdio:'pipe'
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
  const {dir,log}=run({PROBE_SAVE:'portable',...(mission?{MISSION:mission}:{SKIRMISH:'1'})})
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
  console.log(mount.game,names[0].split('/').at(-1),bytes.length,'package bytes, resumed',ticks[1],ticks[2])
} finally { rmSync(scratch,{recursive:true,force:true}) }
