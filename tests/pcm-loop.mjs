import assert from 'node:assert/strict'
import {bindMedia} from '../web/media.mjs'
import {sound} from '../web/sound.mjs'

// Drive the same processor and guest interface as Chrome with a known
// sample clock, using a copy boundary on each side of the port.
let Processor
globalThis.AudioWorkletProcessor=class {port={}}
globalThis.registerProcessor=(name,p)=>{assert.equal(name,'pcm-loop');Processor=p}
globalThis.sampleRate=22050
const streams=[],patches=[]
class Node {
  connect(node){return node}
  disconnect(){this.disconnected=true}
  gain={}
  pan={}
}
globalThis.AudioWorkletNode=class extends Node {
  constructor(ctx,name,options){
    super()
    const processor=new Processor(structuredClone(options))
    this.processor=processor
    this.reports=[]
    processor.port.postMessage=data=>this.reports.push(structuredClone(data))
    this.port={
      postMessage(data,transfer){
        if(data.pcm)patches.push([data.offset,data.pcm.length])
        processor.port.onmessage({data:structuredClone(data,{transfer})})
      },
      close(){this.closed=true}
    }
    streams.push(this)
  }
}
const ctx={audioWorklet:{addModule:url=>import(url)},createGain:()=>new Node(),
  createStereoPanner:()=>new Node(),resume(){},close(){}}
const page=new EventTarget()
page.document=Object.assign(new EventTarget(),{hasFocus:()=>true})
let time=0
const session={now:()=>time}
const close=bindMedia(session,ctx,page)
await session.audioReady
let args=[],top=512
const mem=new Uint8Array(100000), view=new DataView(mem.buffer)
const put=(a,v)=>view.setUint32(a,v,true),get=a=>view.getUint32(a,true)
const ds=sound({session,mem,put,get,now:session.now,imports:{},arg:i=>args[i],
  alloc:n=>{top+=n;return top-n},x:{reply:v=>v}})
args=[0,4];ds.create()
put(16,20);put(24,16);put(32,128)
put(128,1|(2<<16));put(132,22050);put(140,4|(16<<16))
args=[get(4),16,8,0];ds.device(3)
const call=(slot,...a)=>{
  args=[get(8),...a]
  assert.equal(ds.buffer(slot),0)
}
call(12,0,0,1)
const src=streams[0]
const render=()=>{
  const out=[new Float32Array(1),new Float32Array(1)]
  assert(src.processor.process([], [out]))
  return out.map(a=>a[0])
}
for(let i=0;i<100;i++){
  call(11,12,8,64,68,72,76,0)
  mem.set([0,128,0,64],get(64))
  mem.set([0,32,0,192],get(72))
  call(19,get(64),get(68),get(72),get(76))
  assert.deepEqual(patches.slice(-2),[[12,4],[0,4]])
}
assert.equal(streams.length,1)
assert.deepEqual(render(),[.25,-.5])
assert.deepEqual(render(),[0,0])
call(13,12)
call(17,11025)
assert.deepEqual(render(),[-1,.5])
assert.deepEqual(render(),[-.375,0])
call(17,0)
assert.deepEqual(render(),[.25,-.5])
assert.equal(streams.length,1)
call(18)
assert(src.disconnected&&src.port.closed)
assert.equal(src.processor.process([],[]),false)
assert.equal(src.reports.length,0)
const mono=new Processor({processorOptions:{pcm:Uint8Array.of(0,128,192),channels:1,bits:8,rate:22050,pos:0}})
const plane=new Float32Array(4)
mono.process([],[[plane]])
assert.deepEqual([...plane],[-1,0,.5,-1])

// Stream numbered sectors through the actual DirectSound lock/unlock path.
// The wall clock starts ahead and gains more time while audio is suspended.
globalThis.sampleRate=44100
globalThis.currentFrame=1024
ctx.sampleRate=sampleRate
ctx.currentTime=currentFrame/sampleRate
const sector=5376*4
put(24,4*sector)
args=[get(4),16,8,0];ds.device(3)
function fill(n){
  call(11,n%4*sector,sector,64,68,72,76,0)
  for(let p=get(64);p<get(64)+sector;p+=4)view.setInt16(p,n+1,true)
  call(19,get(64),get(68),get(72),get(76))
}
for(let n=0;n<4;n++)fill(n)
args=[get(8),0,0,1]
assert.equal(ds.buffer(12,{themePending:true}),0)
let music=streams.at(-1)
const flush=()=>{
  for(const data of music.reports.splice(0))music.port.onmessage({data})
}
const position=()=>{call(4,100,0);return get(100)}
time=23
assert.equal(position(),0)
const stereo=[new Float32Array(128),new Float32Array(128)]
function quantum(){
  music.processor.process([],[stereo])
  globalThis.currentFrame+=128
  ctx.currentTime=currentFrame/sampleRate
}
let next=0
for(let i=0;i<84*1500;i++){
  if(i%8000===0){
    const before=position()
    time+=35
    assert.equal(position(),before)
  }
  quantum()
  time+=128000/sampleRate
  const n=Math.floor(i/84)
  // The final sample in a sector interpolates into its successor.
  if(stereo[0][0]*32768!==n+1 || stereo[0][126]*32768!==n+1)
    assert.fail('wrong music sector at quantum '+i)
  if(i%11===0){
    flush()
    if(Math.floor(position()/sector)!==next%4){
      fill(next+4)
      next++
    }
  }
}
assert.equal(next,1499)
// Force a frame discontinuity, then deliver its stale anchor after a seek.
globalThis.currentFrame+=128
quantum()
assert(music.reports.length)
call(13,sector)
flush()
assert.equal(position(),sector)
call(17,11025)
quantum()
flush()
assert.equal(position(),sector+32*4)
call(18)
assert.equal(session.musicPosition(get(8)),undefined)
// At 48 kHz the playback step is fractional. Deliver the start message
// late and verify that the reported position catches up across wraps.
globalThis.sampleRate=ctx.sampleRate=48000
ctx.currentTime=currentFrame/sampleRate
call(13,0)
call(17,22050)
args=[get(8),0,0,1]
assert.equal(ds.buffer(12,{themePending:true}),0)
music=streams.at(-1)
for(let i=1;i<=1800;i++){
  quantum()
  if(i===70)flush()
  if(i>=70)assert.equal(position(),Math.floor(i*128*22050/sampleRate)*4%(sector*4))
}
call(18)
await close()
assert.equal(session.musicPosition,undefined)
console.log('Wrapped writes, interpolation, seek, rate, stop, mono and 1500 streamed music sectors OK')
