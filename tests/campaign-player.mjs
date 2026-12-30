// Deliberately hold the fetch pending. Only indexed radar clips may return
// to the simulation before metadata is available.
import assert from 'node:assert/strict'
import {campaignPlayer} from '../web/bink.mjs'

const container=new EventTarget()
const canvas={width:800,height:600,getBoundingClientRect:()=>({width:800,height:600,right:800,top:0})}
container.querySelector=()=>canvas
let visible
container.append=video=>{visible=video}
globalThis.location=new URL('https://example.invalid/')
globalThis.window=new EventTarget()
globalThis.document=Object.assign(new EventTarget(),{baseURI:location.href,createElement(){
  const video=Object.assign(new EventTarget(),{style:{},dataset:{},play:async()=>{},pause(){},load(){},
    removeAttribute(){},remove(){if(visible===this)visible=undefined}})
  return Object.defineProperty(video,'src',{set(url){this.videoWidth=width;this.videoHeight=height
      queueMicrotask(()=>this.dispatchEvent(new Event('loadedmetadata')))}})
}})
globalThis.ResizeObserver=class{observe(){} disconnect(){}}
let width,height,release,request
globalThis.fetch=async(url,{signal})=>{
  request=signal
  return new Promise((resolve,reject)=>{
    signal.addEventListener('abort',()=>reject(signal.reason),{once:true})
    release=()=>resolve(new Response('fixture'))
  })
}
const tick=()=>new Promise(resolve=>setImmediate(resolve))
const session=new AbortController()
const play=campaignPlayer({clips:{'100:0':'a.bin','100:1':'b.bin','100:2':'c.bin'},radar:['100:0']},
  container,session.signal,{effects:50})
const file=i=>({size:async()=>100,tell:()=>i})
let complete=false
await Promise.race([play(file(0)).then(()=>{complete=true}),tick()])
assert(complete)
const first=request
let finished=false
const full=play(file(1)).then(()=>{finished=true})
await tick()
assert(first.aborted)
assert(!finished)
width=640
height=480
release()
await tick()
assert.equal(visible.dataset.clip,'briefing')
assert(!finished)
visible.dispatchEvent(new Event('click'))
await full
assert(finished)
assert(!visible)

width=140
height=110
complete=false
const legacy=play(file(2)).then(()=>{complete=true})
await tick()
assert(!complete)
release()
await legacy
assert.equal(visible.dataset.clip,'radar')
await play(file(0))
assert(!visible)
release()
await tick()
assert.equal(visible.dataset.clip,'radar')
await play(file(0))
assert(!visible)
session.abort()
await tick()
assert(request.aborted)
assert(!visible)
console.log('Campaign clip loading, briefing pause, replacement and abort OK')
