import assert from 'node:assert/strict'
import {trackFrames} from '../web/frame-times.mjs'

let t=0
const session={async present() { t+=4 }}
const samples=[]
trackFrames(session,s=>samples.push(s),()=>t)
const data=new Uint8Array(12)
const shape={w:2,h:2,bits:16,pitch:6}
await session.present(data,shape)
data[5]=7
await session.present(data,shape)
data[9]=9
await session.present(data,shape)
await session.present(data,shape)
assert.deepEqual(samples.map(s=>[s.updates,s.changes,s.intervalMs]),[[1,1,null],[3,2,8]])
