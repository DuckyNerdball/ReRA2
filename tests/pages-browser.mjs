// SITE=http://127.0.0.1:8989/ReRA2/ node tests/pages-browser.mjs ra2 campaign
import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

async function smoke(id,mode){
  const q=s=>document.querySelector(s)
  performance.setResourceTimingBufferSize(5000)
  const start=performance.now()
  let failure,tick=0
  addEventListener('unhandledrejection',e=>{failure=String(e.reason)})
  addEventListener('error',e=>{failure=e.message})
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick>0 && detail.tick<100000)tick=detail.tick
  })
  async function until(check){
    while(!check()){
      const error=failure||q('main p')?.textContent||q('[role=status]')?.textContent
      if(error||performance.now()-start>285000)throw Error((error||String(check))+' '+document.body.innerText.slice(-180))
      await new Promise(r=>setTimeout(r,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('button.poster[data-game="'+id+'"]').click()
  if(q('#pick'))throw Error('Unexpected folder picker')
  q('section:not([hidden]) .'+mode).click()
  const button=q(mode==='campaign'?'.missions[open] .launch':'.match[open] .start-battle')
  if(!button||button.disabled)throw Error('Cannot start '+id)
  const samples=[]
  const observer=new MutationObserver(()=>{
    const bar=q('main [role=progressbar]')
    if(bar?.hasAttribute('aria-valuenow'))samples.push(Number(bar.getAttribute('aria-valuenow')))
  })
  observer.observe(q('main'),{subtree:true,attributes:true,attributeFilter:['aria-valuenow']})
  button.click()
  await until(()=>tick>=15)
  observer.disconnect()
  if(q('main [data-loading]')||!samples.some(v=>v>0 && v<100)||samples.some((v,i)=>v<samples[i-1]))
    throw Error('Unexpected progress: '+samples)
  const entries=performance.getEntriesByType('resource')
  const bytes=entries.reduce((total,r)=>total+r.encodedBodySize,0)
  const paths=entries.map(r=>new URL(r.name).pathname)
  if(paths.some(path=>!path.startsWith(location.pathname)||path.includes('campaign-media')))
    throw Error('Out of scope '+paths.find(path=>!path.startsWith(location.pathname)))
  return {id,mode,tick,bytes,updates:samples.length,ms:Math.round(performance.now()-start),engines:paths.filter(p=>p.endsWith('.wasm.bin')),
    chunks:paths.filter(p=>p.includes('/content/')).length,canvas:q('main canvas')?.width}
}

const [, ,id='ra2',mode='campaign']=process.argv
const site=process.env.SITE??'http://127.0.0.1:8989/ReRA2/'
const result=await runChrome('('+smoke+')('+JSON.stringify(id)+','+JSON.stringify(mode)+')',site+'#measure',300000)
console.log(result)
assert.ok(result.tick>=15 && result.canvas && result.chunks>0)
assert.equal(result.engines.length,2)
