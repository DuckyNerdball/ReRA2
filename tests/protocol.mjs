import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {createSession,encode,decode} from '../web/protocol.mjs'

const hash=s=>createHash('sha256').update(s).digest('hex')
const vector='{"v":1,"scope":{"mode":"lan","session":"sample","revision":4},"seat":1,"type":"input","body":{"frame":10,"seq":0,"commands":[]}}'
const wire=Buffer.from(vector)
assert.deepEqual(Buffer.from(encode(decode(wire))),wire)
for (const bad of [wire.slice(0,-1),Buffer.from([255]),Buffer.alloc(32769),
  Buffer.from(vector.replace('"v":1','"v":2')),Buffer.from(vector.replace('"v":1','"v":1,"v":1')),
  Buffer.from(vector.replace('input','ipx')),Buffer.from(vector.replace('"seq":0','"seq":-1'))])
  assert.throws(()=>decode(bad))

const outputs=new Set()
for (const mode of ['lan','online']) for (const game of ['ra2','yuri']) {
  const room={mode,session:'sample',revision:4}
  const config={game,build:hash(game),rules:hash('rules'),map:hash('map'),
    mods:['a','b'].map(id=>({id,digest:hash(id)})),players:['host','guest'],seed:17,first:10,delay:2}
  const host=createSession(room,config,0),guest=createSession(room,config,1)
  const offer=host.send('room',config)
  for (const mismatch of [{game:game==='ra2'?'yuri':'ra2'},{mods:[...config.mods].reverse()},
    {delay:0},{map:hash('wrong')},{seed:18},{players:['guest','host']}])
    assert.throws(()=>createSession(room,{...config,...mismatch},1).receive(offer,0),/incompatible/)
  for (const mismatch of [{mode:mode==='lan'?'online':'lan'},{session:'old'},{revision:3}])
    assert.throws(()=>createSession({...room,...mismatch},config,1).receive(offer,0),/session/)
  for (const peer of [host,guest]) peer.receive(offer,0)
  host.receive(host.send('ready',config),0)
  assert.throws(()=>host.send('start',config),/not ready/)
  host.receive(guest.send('ready',config),1)
  const start=host.send('start',config)
  for (const peer of [host,guest]) peer.receive(start,0)
  const loading=(peer,...values)=>peer.send('loading',{values})
  assert.deepEqual(host.receive(loading(guest,43),1),[43])
  assert.deepEqual(guest.receive(loading(host,21,43),0),[21,43])
  assert.throws(()=>host.receive(loading(guest,21,43),1),/loading/)
  assert.throws(()=>guest.receive(loading(host,21),0),/loading/)
  assert.throws(()=>host.receive(loading(guest,43),0),/seat/)
  for(const bad of [-1,101,3.5,'2'])assert.throws(()=>loading(guest,bad))
  const input=(peer,seq,commands=[])=>peer.send('input',{frame:10+seq,seq,commands})
  const building=[{op:'build',building:0},{op:'hold',building:0},{op:'cancel',building:0},
    {op:'place',building:3,x:131,y:77}]
  assert.deepEqual(decode(input(guest,0,building)).body.commands,building)
  for(const bad of [{...building[0],house:0},{...building[0],building:-1},
    {...building.at(-1),x:512},{...building.at(-1),y:0.5},{op:'place',building:0}])
    assert.throws(()=>input(guest,0,[bad]))
  const move={op:'move',unit:2,target:42},stop={op:'stop',unit:2,target:0}
  assert.throws(()=>host.receive(input(guest,0),0),/seat/)
  assert.throws(()=>input(host,0,[{...move,packet:''}]))
  const second=input(guest,1,[stop])
  host.receive(second,1)
  host.receive(second,1)
  assert.throws(()=>host.receive(input(guest,1,[move]),1),/conflicting/)
  host.receive(input(host,0),0)
  assert.equal(host.batch(),null)
  host.receive(input(guest,0),1)
  host.receive(input(host,1,[move]),0)
  const replay=[]
  for (const frame of [10,11]) {
    const batch=host.batch()
    const first=host.receive(batch,0),other=guest.receive(batch,0)
    assert.deepEqual(first,other)
    assert.equal(guest.receive(batch,0),undefined)
    assert.equal(guest.frame,frame+1)
    replay.push(first.inputs.flatMap(input=>input.commands))
    const digest={frame,hash:hash(JSON.stringify(replay))}
    host.receive(host.send('digest',digest),0)
    host.receive(guest.send('digest',digest),1)
  }
  assert.deepEqual(replay,[[],[move,stop]])
  assert.throws(()=>host.receive(loading(guest,99),1),/loading/)
  outputs.add(JSON.stringify(replay))
  host.receive(second,1)
  assert.equal(host.batch(),null)
  assert.throws(()=>host.receive(guest.send('digest',{frame:11,hash:hash('different')}),1),/desync at frame 11/)
  guest.receive(guest.send('leave'),1)
  for (const peer of [host,guest]) {
    assert.equal(peer.phase,'closed')
    assert.throws(()=>peer.receive(offer,0),/closed/)
  }
  console.log(mode,game,'synthetic protocol OK')
}
assert.equal(outputs.size,1)

// A peer cannot exhaust the shared ring, even by bypassing local batching.
{
  const scope={mode:'lan',session:'full',revision:1}
  const players=Array.from({length:8},(_,i)=>'seat'+i)
  const config={game:'ra2',build:hash('test'),rules:hash('r'),map:hash('m'),
    mods:[],players,seed:1,first:1,delay:1}
  const peers=players.map((_,seat)=>createSession(scope,config,seat))
  const host=peers[0],room=host.send('room',config)
  for(const [seat,peer] of peers.entries()){
    peer.receive(room,0)
    host.receive(peer.send('ready',config),seat)
  }
  const start=host.send('start',config)
  for(const peer of peers)peer.receive(start,0)
  const commands=Array(17).fill({op:'formation',unit:0xffffffff,mission:29,target:{id:0xffffffff},
    destination:{cell:511511},follow:{id:0xffffffff},planned:true})
  const body={frame:1,seq:0,commands}
  assert.throws(()=>host.receive(peers[1].send('input',body),1),/too many orders/)
  commands.pop()
  for(const [seat,peer] of peers.entries())host.receive(peer.send('input',body),seat)
  const batch=host.batch()
  for(const peer of peers)assert.equal(peer.receive(batch,0).inputs.flatMap(i=>i.commands).length,128)
}
