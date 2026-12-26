// Run each scenario in a fresh process and store. Never mutate an AOT package.
import {createHash} from 'node:crypto'
import {execFileSync} from 'node:child_process'
import {mkdtempSync,readFileSync,realpathSync,rmSync,symlinkSync,writeFileSync,existsSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join,resolve} from 'node:path'
import {fileURLToPath} from 'node:url'
import {campaigns} from '../web/campaign.mjs'
import {parseCompound} from '../web/compound.mjs'

const [, ,folder,...selected]=process.argv
if (!folder) throw Error('Expected an AOT package directory and optional mission filenames')
const source=realpathSync(folder)
const mount=JSON.parse(readFileSync(join(source,'mount.json')))
const game=mount.game
if (!Object.hasOwn(campaigns,game)) throw Error('Unsupported profile')
const sample={ra2:['all01t.map','all02s.map','sov05u.map'],yuri:['all01umd.map','all02umd.map']}
const missions=selected.length===1 && selected[0]==='--sample'?sample[game]:
  selected.length?selected:campaigns[game]
if (!missions.every(m=>campaigns[game].includes(m))) throw Error('Mission does not belong to '+game)
mount.image=resolve(source,mount.image)
const wasm=createHash('sha256').update(readFileSync(join(source,'debug.wasm'))).digest('hex')
const driver=fileURLToPath(new URL('startup.mjs',import.meta.url))

function run(mission) {
  const dir=mkdtempSync(join(tmpdir(),'campaign-'))
  try {
    for (const name of ['launcher','meta.json','pe.bin','server.bin','debug.wasm'])
      symlinkSync(join(source,name),join(dir,name))
    writeFileSync(join(dir,'mount.json'),JSON.stringify(mount))
    let log
    try {
      log=execFileSync(process.execPath,[driver,dir],{
        env:{MEDIA:'skip',DIFFICULTY:process.env.DIFFICULTY,MISSION:mission,STAGED_TREE:process.env.STAGED_TREE},stdio:'pipe',encoding:'utf8',timeout:360000
      })
    } catch(e) {
      if(process.env.DEBUG) console.error(e.stdout?.slice(-500),e.stderr?.slice(-500))
      const status={passed:false,requested:!!e.stdout?.includes('Guest requested '+mission)}
      const miss=e.stdout?.match(/Missing block (0x[\da-f]+) -> (0x[\da-f]+)/)
      if (miss) return {...status,error:'missing-block',caller:miss[1],target:miss[2]}
      const failure=e.stdout?.match(/unresolved [^\n]+/) ?? e.stderr?.match(/\w+Error[^\n]+/)
      return {...status,error:failure?.[0]?.slice(0,160) ?? e.code ?? 'failed'}
    }
    const ticks=log.match(/guest ticks (\d+) (\d+)/)
    if (!ticks || !log.includes('Guest requested '+mission)) throw Error('Missing campaign evidence')
    const events=JSON.parse(readFileSync(join(dir,'events.json')))
    const file=join(dir,'user',encodeURIComponent(game+'/'+mission.replace(/\.map$/,'.sav')))
    let autosave=null
    if (existsSync(file)) {
      const bytes=readFileSync(file)
      autosave={size:bytes.length,contents:parseCompound(bytes).streams.get('CONTENTS')?.size}
    }
    if (process.env.TRACE_DIR && process.env.STAGED_TREE) {
      const ranges=readFileSync(join(dir,'ranges.jsonl'),'utf8').trim().split('\n').map(JSON.parse)
      writeFileSync(join(process.env.TRACE_DIR,game+'-'+mission+'.json'),JSON.stringify({game,mission,wasm,ranges}))
    }
    return {passed:true,firstTick:Number(ticks[1]),lastTick:Number(ticks[2]),events,autosave}
  } finally {
    rmSync(dir,{recursive:true,force:true})
  }
}
for (const mission of missions) {
  const result=run(mission)
  console.log(JSON.stringify({game,mission,wasm,...result}))
  if (!result.passed) process.exitCode=1
}
