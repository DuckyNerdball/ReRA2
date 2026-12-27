import {runChrome} from './rtc-chrome.mjs'

async function play(mode,mission='AREDDAWN'){
  const q=s=>document.querySelector(s)
  let tick=0,updates=0,failure,firstTick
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
    if(detail.tick>0 && detail.tick<100000){
      tick=detail.tick
      firstTick??=tick
    }
  })
  q('section:not([hidden]) .'+mode).click()
  if(mode==='skirmish')q('.match[open] .customize').click()
  const select=q(mode==='campaign'?'.missions[open] .directory select':'.match[open] .map-list')
  if(mode==='skirmish' && mission!=='AREDDAWN'){
    const types=q('.match[open] .directory select')
    types.value=mission
    types.onchange()
  }
  const choice=[...select.options].find(o=>mode==='campaign'?o.value===mission:mission==='AREDDAWN'?/Action.*Reaction/i.test(o.text):mission==='Standard'?/^\(8\)/.test(o.text):true)
  if(!choice)throw Error('MO fixture unavailable')
  select.value=choice.value
  select.onchange()
  if(mode==='skirmish'){
    q('.match[open] .back').click()
    if(mission==='Standard'){
      for(let i=1;i<8;i++){
        const ai=q('.match[open] [aria-label="AI '+i+'"]')
        ai.value='1'
        ai.onchange()
      }
      if(q('.match[open] .player.empty:not([hidden])'))throw Error('Missing AI')
    }
    if(q('.match[open] .start-battle').disabled)throw Error('Match not ready')
  }
  q(mode==='campaign'?'.missions[open] .launch':'.match[open] .start-battle').click()
  await until(()=>firstTick!==undefined && tick-firstTick>=30)
  const paths=performance.getEntriesByType('resource').map(r=>new URL(r.name).pathname)
  const modules=[...new Set(paths.filter(path=>path.endsWith('.wasm')))]
  if(modules.length!==2 || !modules.some(path=>path.endsWith('/launcher/debug.wasm')) ||
     !modules.includes('/omega/debug.wasm') || !paths.includes('/omega/meta.json') ||
     !paths.includes('/omega/data.bin') || paths.some(path=>/\.dll$/i.test(path)))
    throw Error('Unexpected MO extension requests '+JSON.stringify(modules))
  return {mode,map:choice.text,firstTick,tick,modules}
}
const mode=process.argv[2]??'skirmish'
const cases=mode==='suite'
  ? [...['AREDDAWN','SBLEED','EPEACE','FNOBODY'].map(id=>['campaign',id]),['skirmish']]
  : [[mode,process.argv[3]??'AREDDAWN']]
for(const [kind,id] of cases){
  const expression='('+play+')('+JSON.stringify(kind)+','+JSON.stringify(id)+')'
  console.log(await runChrome(expression,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',360000))
}
