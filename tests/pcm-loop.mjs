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
const session={now:()=>0}
const close=bindMedia(session,ctx,page)
await session.audioReady
let args=[],top=512
const mem=new Uint8Array(4096), view=new DataView(mem.buffer)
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
const mono=new Processor({processorOptions:{pcm:Uint8Array.of(0,128,192),channels:1,bits:8,rate:22050,pos:0}})
const plane=new Float32Array(4)
mono.process([],[[plane]])
assert.deepEqual([...plane],[-1,0,.5,-1])
await close()
console.log('100 wrapped writes, stereo interpolation, seek, rate reset, stop and mono loop OK')
