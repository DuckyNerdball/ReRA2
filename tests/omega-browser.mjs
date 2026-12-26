import {runChrome} from './rtc-chrome.mjs'

async function play(mode,mission){
  const q=s=>document.querySelector(s)
  let tick=0,updates=0,failure
  document.addEventListener('gameexit',()=>{failure='Game exited before reaching test threshold'},true)
  window.addEventListener('unhandledrejection',e=>{failure=String(e.reason)})
  window.addEventListener('error',e=>{failure=e.message})
  const deadline=performance.now()+330000
  async function until(ready){
    while(!ready()){
      const error=failure||q('main p')?.textContent||q('[role=status]')?.textContent
      if(error||performance.now()>deadline)throw Error(JSON.stringify({
        mode,tick,updates,error,event:q('main div')?.dataset.event,hidden:document.hidden,
        text:document.body.innerText.trim().slice(-90)
      }))
      await new Promise(resolve=>setTimeout(resolve,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  // MO loads over a thousand resources. Keep the early module requests too.
  performance.setResourceTimingBufferSize(4096)
  performance.clearResourceTimings()
  q('button.poster[data-game="mental-omega"]').click()
  document.addEventListener('primary-update',({detail})=>{
    updates++
    if(detail.tick<100000)tick=detail.tick
  })
  q('section:not([hidden]) .'+mode).click()
  const select=q('.missions[open] .directory select')
  const choice=[...select.options].find(o=>mode==='campaign'?o.value===mission:/Action.*Reaction/i.test(o.text))
  if(!choice)throw Error('MO fixture unavailable')
  select.value=choice.value
  select.onchange()
  q('.missions[open] .launch').click()
  await until(()=>tick>=30)
  const paths=performance.getEntriesByType('resource').map(r=>new URL(r.name).pathname)
  const modules=[...new Set(paths.filter(path=>path.endsWith('.wasm')))]
  if(!modules.includes('/omega/debug.wasm') || !paths.includes('/omega/meta.json') ||
     !paths.includes('/omega/data.bin') || paths.some(path=>/\.dll$/i.test(path)))
    throw Error('Unexpected MO extension requests '+JSON.stringify(modules))
  return {mode,map:choice.text,tick,modules}
}
const mode=process.argv[2]??'skirmish'
console.log(await runChrome('('+play+')('+JSON.stringify(mode)+','+JSON.stringify(process.argv[3]??'AREDDAWN')+')',
  'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',360000))
