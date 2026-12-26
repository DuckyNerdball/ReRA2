import assert from 'node:assert/strict'
import {directBattle,splitFixture} from './pair-endpoint.mjs'
import {fork} from 'node:child_process'
import {createReadStream,mkdtempSync,readFileSync,rmSync,symlinkSync,writeFileSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join,resolve} from 'node:path'
import {createHash} from 'node:crypto'
import {createSession,decode} from '../web/protocol.mjs'

const pkg=resolve(process.argv[2])
const mount=JSON.parse(readFileSync(join(pkg,'mount.json')))
mount.image=resolve(pkg,mount.image)
const game=mount.game
const hash=bytes=>createHash('sha256').update(bytes).digest('hex')
const baseline=readFileSync(new URL('../reports/F1/results.jsonl',import.meta.url),'utf8')
  .trim().split('\n').map(JSON.parse).find(row=>row.game===game)
const build=hash(readFileSync(join(pkg,'debug.wasm')))
const pointer=process.argv[3]==='pointer'
const direct=pointer||process.argv[3]==='direct'
const split=direct||process.argv[3]==='split'
const staged=readFileSync(new URL('../reports/D2/drag.jsonl',import.meta.url),'utf8')
  .trim().split('\n').map(JSON.parse).find(row=>row.game===game&&row.passed)
if(pointer) {
  const peer=JSON.parse(readFileSync(join(pkg,'peer.json')))
  assert.equal(peer.source,staged.wasm)
  assert.equal(peer.wasm,build)
} else assert(build===baseline.wasm||(split&&build===staged.wasm))
const room={mode:'lan',session:'memory',revision:1}
// The fixture is bound to the full private resource image, including the map.
const assets=createHash('sha256')
for await(const chunk of createReadStream(mount.image))assets.update(chunk)
const config={game,build,rules:hash(JSON.stringify(mount.entries)),map:assets.digest('hex'),
  mods:[],players:['primary','secondary'],seed:baseline.seeds[1],first:1,delay:1}
const peers=[0,1].map(i=>createSession(room,config,i))
const [host]=peers
const offer=host.send('room',config)
for(const [seat,peer] of peers.entries()){
  peer.receive(offer,0)
  host.receive(peer.send('ready',config),seat)
}
const start=host.send('start',config)
for(const p of peers)p.receive(start,0)

const root=mkdtempSync(join(tmpdir(),'pair-')),children=[],rows=[],events=[]
const fixture=split&&splitFixture(game,pointer),end=split?fixture.end:baseline.frames
const driver=split?-1:Number(process.argv[3]??1)
assert(split||driver===0 || driver===1)
const messages=new Map()
function accept(seat,{row,commands}){
  const {frame}=row
  if(!split&&seat!==driver)assert.deepEqual(commands,[])
  assert.equal(frame,host.frame)
  assert(!messages.has(seat))
  messages.set(seat,row)
  const bytes=peers[seat].send('input',{frame,seq:frame-1,commands})
  host.receive(bytes,seat)
  host.receive(bytes,seat)
  const batch=host.batch()
  if(messages.size===1)return assert.equal(batch,null)
  assert(batch)
  const answers=peers.map(p=>p.receive(batch,0))
  assert.deepEqual(answers[0],answers[1])
  for(const p of peers)assert.equal(p.receive(batch,0),undefined)
  if(split)assert.deepEqual(messages.get(0),messages.get(1))
  for(const [i,{frame,hash}] of messages){
    const sample={frame,hash}
    const digest=peers[i].send('digest',sample)
    for(const p of peers)p.receive(digest,i)
  }
  rows.push(messages.get(0))
  messages.clear()
  const orders=decode(batch).body.inputs.flatMap(input=>{
    if(input.commands.length)events.push({frame,...input})
    return input.commands
  })
  for(const child of children)child.send({frame,commands:orders,inputs:answers[0].inputs})
}
try {
  await Promise.all(peers.map((_,seat)=>new Promise((done,fail)=>{
    const path=mkdtempSync(join(root,'guest-'))
    for(const file of ['launcher','meta.json','pe.bin','server.bin','debug.wasm'])
      symlinkSync(join(pkg,file),join(path,file))
    writeFileSync(join(path,'mount.json'),JSON.stringify(mount))
    const env={MEDIA:'skip',SKIRMISH:'1',PAIR_TEST:JSON.stringify({pointer,battle:direct?directBattle(game):undefined,local:split?seat:undefined,drive:seat===driver,seeds:baseline.seeds})}
    const child=fork(new URL('startup.mjs',import.meta.url),[path],{env,timeout:180000,stdio:['ignore','pipe','inherit','ipc']})
    children.push(child)
    child.stdout.on('data',chunk=>{if(chunk.toString().includes('Missing block'))console.error(chunk.toString())})
    child.on('message',message=>{try{accept(seat,message)}catch(e){fail(e)}})
    child.once('error',fail)
    child.once('exit',code=>code===0 && rows.length===end?done():fail(Error('guest '+seat+' exited at '+rows.length)))
  })))
  const leave=peers[1].send('leave')
  for(const peer of peers){peer.receive(leave,1);assert.equal(peer.phase,'closed')}
  assert.equal(rows.length,end)
  if(split) {
    const deploy=events.filter(e=>e.commands[0].op==='deploy')
    const before=rows[fixture.deploy-1]
    assert.deepEqual(deploy.map(e=>e.seat),[0,1])
    assert(before.actors.every((u,i)=>u.seat===i&&deploy[i].commands[0].unit===u.id))
    assert(rows.at(-1).actors.every(u=>!u),JSON.stringify(rows.at(-1)))
    const bases=rows.at(-1).bases
    assert.deepEqual(before.bases,[])
    assert.equal(bases.length,2)
    for(const [seat,unit] of before.actors.entries()){
      const base=bases.find(b=>b.seat===seat)
      assert(base?.health>0 && Math.abs(base.x-unit.x)<=3*256 && Math.abs(base.y-unit.y)<=3*256,JSON.stringify({unit,bases}))
    }
    console.log(JSON.stringify({game,build,frames:rows.length,events,bases,simulation:hash(JSON.stringify(rows))}))
  } else {
    assert.equal(events.length,1)
    assert.equal(events[0].seat,driver)
    assert.equal(events[0].frame,baseline.commandFrame)
    assert.equal(events[0].commands.length,1)
    assert.equal(events[0].commands[0].op,game==='ra2'?'deploy':'move')
    const simulation=hash(JSON.stringify(rows))
    assert.equal(simulation,baseline.simulation)
    console.log(JSON.stringify({game,frames:rows.length,events,simulation}))
  }
} finally {
  for(const child of children)if(child.exitCode===null)child.kill()
  rmSync(root,{recursive:true,force:true})
}
