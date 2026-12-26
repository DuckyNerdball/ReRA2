// Private diagnostic. Never accept wire messages or external replay files.
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {mkdtempSync,readFileSync,rmSync,symlinkSync,writeFileSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join,resolve} from 'node:path'
import {fileURLToPath} from 'node:url'
import {createHash} from 'node:crypto'

const pkg=resolve(process.argv[2])
const mount=JSON.parse(readFileSync(join(pkg,'mount.json')))
mount.image=resolve(pkg,mount.image)
const game=mount.game
const hash=bytes=>createHash('sha256').update(bytes).digest('hex')
const wasm=hash(readFileSync(join(pkg,'debug.wasm')))
function run(source) {
  const root=mkdtempSync(join(tmpdir(),'replay-'))
  try {
    for(const file of ['launcher','meta.json','pe.bin','server.bin','debug.wasm'])
      symlinkSync(join(pkg,file),join(root,file))
    writeFileSync(join(root,'mount.json'),JSON.stringify(mount))
    const env={DRAG_TEST:process.env.DRAG_TEST,SKIRMISH:'1',MEDIA:'skip',FRAME_LOG:join(root,'result.json')}
    if(source) {
      env.FRAME_REPLAY=join(root,'local.json')
      writeFileSync(env.FRAME_REPLAY,JSON.stringify(source))
    }
    execFileSync(process.execPath,[fileURLToPath(new URL('startup.mjs',import.meta.url)),root],
      {env,timeout:180000,stdio:process.env.DRAG_TEST?'inherit':'pipe'})
    return JSON.parse(readFileSync(env.FRAME_LOG))
  } finally {rmSync(root,{recursive:true,force:true})}
}
function first(a,b) {
  assert.equal(a.rows.length,b.rows.length)
  return a.rows.find((row,i)=>row.hash!==b.rows[i].hash)?.frame
}
const live=run()
assert.equal(live.game,game)
if(process.env.DRAG_TEST) {
  assert.equal(live.rows.length,145)
  const moves=live.commands.filter(c=>c.frame===33 && c.bytes.startsWith('04') && c.bytes.slice(24,26)==='02')
  console.log(JSON.stringify({game,wasm,frames:live.rows.length,moveOrders:moves.length,
    selectedUnits:new Set(moves.map(c=>c.bytes.slice(14,22))).size}))
  assert(new Set(moves.map(c=>c.bytes.slice(14,22))).size>=2,'no group move')
  process.exit(0)
}
assert.equal(live.commands.length,1)
assert.equal(live.rows.length,145)
const {commands,seeds}=live
const command=commands[0]
assert.equal(command.frame,110)
for(const [name,other] of [['second',run()],['replay',run({game,seeds,commands})]]) {
  assert.deepEqual(other.seeds,seeds)
  assert.deepEqual(other.commands,commands)
  assert.equal(first(live,other),undefined,name+' simulation divergence')
}
const altered=run({game,seeds,commands:[]})
assert.deepEqual(altered.seeds,seeds)
assert.deepEqual(altered.commands,[])
const divergence=first(live,altered)
assert(divergence>command.frame && divergence<=145,'missing or premature divergence')
console.log(JSON.stringify({game,wasm,seeds,frames:live.rows.length,commandFrame:command.frame,
  type:command.bytes.slice(0,2),divergence,simulation:hash(JSON.stringify(live.rows))}))
