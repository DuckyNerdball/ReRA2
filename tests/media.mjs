import assert from 'node:assert/strict'
import {bindMedia} from '../web/media.mjs'
import {sound} from '../web/sound.mjs'

let time=0,visible=true
const page=new EventTarget()
page.document=Object.assign(new EventTarget(),{hasFocus:()=>visible})
const sources=[], states=[], gains=[], pans=[]
function node() {
  return {connect(dest){return dest},disconnect(){},gain:{},pan:{},playbackRate:{},
    start(...args){this.args=args},stop(){this.stopped=true}}
}
const context={
  currentTime:1, resume:()=>states.push('resume'),suspend:()=>states.push('suspend'),
  close:()=>states.push('close'), createGain(){const n=node();gains.push(n);return n},
  createStereoPanner(){const n=node();pans.push(n);return n},
  createBufferSource(){const s=node();sources.push(s);return s},
  createBuffer(channels,n,sampleRate){
    const data=Array.from({length:channels},()=>new Float32Array(n))
    return {sampleRate,duration:n/sampleRate,getChannelData:i=>data[i]}
  }
}
const session={keys:new Set([1]),now:()=>time}
const close=bindMedia(session,context,page)
let args=[],top=512
const mem=new Uint8Array(10000), view=new DataView(mem.buffer)
const put=(a,v)=>view.setUint32(a,v,true),get=a=>view.getUint32(a,true)
const ds=sound({session,mem,put,get,now:session.now,imports:{},arg:i=>args[i],
  alloc:n=>{top+=n;return top-n},x:{reply:v=>v}})
args=[0,4];ds.create()
put(16,20)
put(24,8820)
put(32,128)
function wave(channels,rate) {
  put(128,1|(channels<<16))
  put(132,rate)
  put(136,rate*channels*2)
  put(140,channels*2|(16<<16))
}
wave(2,22050)
args=[get(4),16,8,0];ds.device(3)
const id=get(8)
function call(slot,...a) {
  args=[id,...a]
  assert.equal(ds.buffer(slot),0)
}
call(12,0,0,1)
const src=sources[0]
assert(src.loop)
call(15,-2000)
call(16,-2000)
assert.equal(gains[0].gain.value,.1)
assert.equal(pans[0].pan.value,-.9)
call(17,44100)
assert.equal(src.playbackRate.value,2)
call(17,0)
assert.equal(src.playbackRate.value,1)
time=20
visible=false
page.dispatchEvent(new Event('blur'))
assert.equal(session.keys.size,0)
time=520
assert.equal(session.now(),520)
assert.equal(session.foreground,undefined)
assert.equal(gains[0].gain.value,.1)
assert(!src.stopped)
page.document.hidden=true
page.document.dispatchEvent(new Event('visibilitychange'))
time=560
assert.equal(session.now(),560)
assert.equal(session.foreground,undefined)
assert.deepEqual(states,['resume'])
page.document.hidden=false
page.document.dispatchEvent(new Event('visibilitychange'))
visible=true
page.dispatchEvent(new Event('focus'))
// 560 ms on a looping 100 ms buffer leaves the play cursor at 60 ms.
call(4,100,0)
assert.equal(get(100),1323*4)
call(13,882*4)
assert(src.stopped)
assert.deepEqual(sources[1].args,[0,.04])
call(2)
assert(sources[1].stopped)
session.pcm([new Uint8Array(1764),new Uint8Array(1764)],32768,7)
assert.equal(sources[3].args[0],1.01)
session.movie(7,'volume',16384)
assert.equal(gains.at(-1).gain.value,.5)
context.currentTime=1.005
session.movie(7,'pause')
context.currentTime=2
session.movie(7,'resume')
assert(Math.abs(sources[4].args[1]-.005)<1e-6)
assert(Math.abs(sources[5].args[0]-2.005)<1e-6)
session.pcm([new Uint8Array(1),new Uint8Array(3)],32768,7)
assert.equal(sources[6].buffer.duration,1/44100)
session.movie(7,'stop')
assert(sources[6].stopped)
assert(sources[2].stopped && sources[3].stopped)
// Secondary mono buffers have twice the duration of stereo at equal byte size.
wave(1,22050)
put(24,440)
args=[get(4),16,8,0];ds.device(3)
const mono=get(8)
args=[mono,0,0,0];ds.buffer(12)
assert.equal(sources.at(-1).buffer.duration,220/22050)
time+=5
args=[mono,100,0];ds.buffer(4)
assert.equal(get(100),110*2)
args=[mono];ds.buffer(2)
assert(sources.at(-1).stopped)
await close()
await close()
assert.deepEqual(states,['resume','close'])
console.log('DirectSound, movie PCM and continuous single-player clock OK')

// Losing focus must not block an opponent's simulation barrier.
const mark=states.length
const peer={sync:{},keys:new Set([1]),now:()=>time}
const stopPeer=bindMedia(peer,context,page)
visible=false
page.dispatchEvent(new Event('blur'))
assert.equal(peer.foreground,undefined)
assert.equal(peer.keys.size,0)
page.document.hidden=true
page.document.dispatchEvent(new Event('visibilitychange'))
time+=300
assert.equal(peer.now(),time)
assert.equal(peer.foreground,undefined)
assert.deepEqual(states.slice(mark),['resume'])
page.document.hidden=false
page.document.dispatchEvent(new Event('visibilitychange'))
visible=true
page.dispatchEvent(new Event('focus'))
assert.equal(peer.now(),time)
await stopPeer()
assert.deepEqual(states.slice(mark),['resume','close'])
visible=false
page.document.hidden=true
const hidden={sync:{},keys:new Set([1]),now:()=>time}
const stopHidden=bindMedia(hidden,context,page)
assert.equal(hidden.foreground,undefined)
assert.equal(hidden.keys.size,0)
assert.equal(hidden.now(),time)
await stopHidden()
assert.deepEqual(states.slice(mark),['resume','close','resume','close'])
console.log('Multiplayer audio and clock continue on blur, hidden start and visibility changes')
