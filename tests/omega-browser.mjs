import {pathToFileURL} from 'node:url'
import {runChrome} from './rtc-chrome.mjs'

export async function play(mode,mission='AREDDAWN',sampleMs=0,resolution,steps=30,speed=4){
  const q=s=>document.querySelector(s)
  let clicked, first, last, boundary
  const windows=[], intervals=[], stalls=[], recent=[]
  let worst30=null, overSecond=0, measured30=0
  let tick=0,updates=0,failure,firstTick
  document.addEventListener('gameexit',()=>{failure='Game exited before reaching test threshold'},true)
  window.addEventListener('unhandledrejection',e=>{failure=String(e.reason)})
  window.addEventListener('error',e=>{failure=e.message})
  const deadline=performance.now()+330000
  async function until(ready){
    while(!ready()){
      const error=failure||q('main p')?.textContent||q('[role=status]')?.textContent
      if(error||performance.now()>deadline || (last && performance.now()-last.time>20000))throw Error(JSON.stringify({
        mode,tick,updates,error,elapsed:last?.time-first?.time,windows,event:q('main div')?.dataset.event,hidden:document.hidden,
        text:document.body.innerText.trim().slice(-90)
      }))
      await new Promise(resolve=>setTimeout(resolve,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  if(resolution || speed!==4){
    q('#options').click()
    const form=q('form')
    if(resolution)form.resolution.value=resolution
    if((resolution && form.resolution.value!==resolution) || form.speed.value!=='4')throw Error('Unexpected game settings')
    form.speed.value=speed
    if(+form.speed.value!==speed)throw Error('Invalid test speed')
    form.requestSubmit()
    await until(()=>!q('dialog[open]'))
  }
  // MO loads over a thousand resources. Keep the early module requests too.
  performance.setResourceTimingBufferSize(4096)
  performance.clearResourceTimings()
  q('button.poster[data-game="mental-omega"]').click()
  document.addEventListener('primary-update',({detail})=>{
    updates++
    if(detail.tick>0 && detail.tick<100000){
      tick=detail.tick
      if(!firstTick && (mode==='skirmish' || mission==='ASUNLIGHT' || mission==='SBLEED')){
        // Headless Chrome starts at the top-left, which scrolls into fog.
        const canvas=q('main canvas'),rect=canvas.getBoundingClientRect()
        canvas.dispatchEvent(new PointerEvent('pointermove',{pointerType:'mouse',
          clientX:rect.left+rect.width/2,clientY:rect.top+rect.height/2}))
      }
      firstTick??=tick
      // Capture inside the event, before polling or a long frame can overshoot.
      if(!last || (last.tick!==tick && (last.tick-firstTick<steps || last.time-first.time<sampleMs))){
        const time=performance.now()
        if(last){
          const ms=time-last.time
          intervals.push(ms)
          if(ms>50)stalls.push({tick,ms:Math.round(ms),wasm:Math.round(detail.wasmMs-last.wasmMs)})
        }
        last={...detail,time}
        // Measure every complete 30-tick interval, including those that
        // straddle a reporting boundary. Do not interpolate missing paints.
        while(recent.length && tick-recent[0].tick>30)recent.shift()
        if(recent.length && tick-recent[0].tick===30){
          const ms=time-recent[0].time
          measured30++
          if(ms>1000)overSecond++
          if(!worst30 || ms>worst30.ms)worst30={tick,ms}
        }
        recent.push({tick,time})
        first??=last
        boundary??=first
        if(tick-boundary.tick>=30){
          windows.push({tick,ms:Math.round(time-boundary.time),wasm:Math.round(last.wasmMs-boundary.wasmMs),
            wait:last.requestedMs-boundary.requestedMs,steps:tick-boundary.tick})
          boundary=last
        }
      }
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
  const countries=[0,3,6,9,1,4,7,10]
  const choice=[...select.options].find(o=>mode==='campaign'?o.value===mission:mission==='AREDDAWN'?/Action.*Reaction/i.test(o.text):mission==='Standard'?/^\(8\)/.test(o.text):true)
  if(!choice)throw Error('MO fixture unavailable')
  select.value=choice.value
  select.onchange()
  if(mode==='skirmish'){
    q('.match[open] .back').click()
    const pace=q('.match[open] [aria-label="Game speed"]')
    pace.value=speed
    pace.oninput()
    if(+pace.value!==speed)throw Error('Unexpected speed')
    if(mission==='Standard'){
      for(let i=1;i<8;i++){
        const ai=q('.match[open] [aria-label="AI '+i+'"]')
        ai.value='1'
        ai.onchange()
      }
      // Keep the same roster and spawn points across performance runs.
      for(const [i,country] of countries.entries()){
        for(const [field,value] of [['Country',country],['Start',i]]){
          const slot=q('.match[open] [aria-label="'+field+' '+(i+1)+'"]')
          slot.value=value
          if(slot.value!==String(value))throw Error('Invalid '+field+' '+value)
          slot.onchange()
        }
      }
      if(q('.match[open] .player.empty:not([hidden])'))throw Error('Missing AI')
    }
    if(q('.match[open] .start-battle').disabled)throw Error('Match not ready')
  }
  clicked=performance.now()
  q(mode==='campaign'?'.missions[open] .launch':'.match[open] .start-battle').click()
  await until(()=>firstTick!==undefined && tick-firstTick>=steps && last.time-first.time>=sampleMs)
  const paths=performance.getEntriesByType('resource').map(r=>new URL(r.name).pathname)
  const modules=[...new Set(paths.filter(path=>path.endsWith('.wasm')))]
  if(modules.length!==2 || !modules.some(path=>path.endsWith('/launcher/debug.wasm')) ||
     !modules.includes('/omega/debug.wasm') || !paths.includes('/omega/meta.json') ||
     paths.some(path=>/\/(?:pe|server|omega\/data)\.bin$/i.test(path)) || paths.some(path=>/\.dll$/i.test(path)))
    throw Error('Unexpected MO extension requests '+JSON.stringify(modules))
  const canvas=q('main canvas')
  const size=canvas.width+'x'+canvas.height
  if(resolution && size!==resolution)throw Error('Actual game resolution '+size)
  if(mode==='skirmish' && mission==='Standard'){
    for(const sample of [first,last]){
      if(sample.gameSpeed!==6-speed || sample.aiCount!==7 || sample.players?.length!==8 ||
         sample.players.some((p,i)=>p.country!==countries[i] || p.position!==i || (i && p.ai!==1)))throw Error('Unexpected match '+JSON.stringify(sample))
    }
  }
  if(mode==='campaign' && mission==='AWITHER' && speed===4 &&
      (first.gameSpeed!==2 || last.gameSpeed!==2))throw Error('Unexpected WITHERSHINS game speed')
  const elapsed=last.time-first.time
  const requests=performance.getEntriesByType('resource').filter(r=>r.startTime>=clicked && r.startTime<=first.time)
  const stages={}
  for(const r of requests){
    const path=new URL(r.name).pathname
    const group=path.includes('/omega/files/')?'omega':path.includes('/objects/')?'yuri':path.endsWith('.wasm')?'wasm':'other'
    const row=stages[group]??={count:0,mb:0,start:Math.round(r.startTime-clicked),end:0}
    row.count++
    row.mb+=r.encodedBodySize/1048576
    row.end=Math.max(row.end,Math.round(r.responseEnd-clicked))
  }
  intervals.sort((a,b)=>a-b)
  const percentile=p=>intervals[Math.floor((intervals.length-1)*p)]
  const pacing={p50:percentile(.5),p95:percentile(.95),p99:percentile(.99),max:intervals.at(-1),
    over50:stalls.length,stalls,windows,worst30,measured30,overSecond}
  return {mode,speed,size,pacing,map:choice.text,firstTick,tick:last.tick,modules,loadMs:Math.round(first.time-clicked),stages,
    elapsed,tps:(last.tick-firstTick)*1000/elapsed,first,last}
}
// A gap in observation cannot establish that every interval met its deadline.
export function sustained30({firstTick,tick,pacing}){
  const expected=tick-firstTick-29
  return expected>0 && pacing.measured30===expected && pacing.overSecond===0
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href){
  const mode=process.argv[2]??'skirmish'
  const cases=mode==='suite'
    ? [...['AREDDAWN','SBLEED','EPEACE','FNOBODY'].map(id=>['campaign',id]),['skirmish']]
    : [[mode,process.argv[3]??'AREDDAWN']]
  for(const [kind,id] of cases){
    const expression='('+play+')('+JSON.stringify(kind)+','+JSON.stringify(id)+','+Number(process.env.SAMPLE_MS??0)+','+JSON.stringify(process.env.RESOLUTION)+','+Number(process.env.STEPS??30)+','+Number(process.env.SPEED??4)+')'
    const result=await runChrome(expression,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',360000)
    console.log(JSON.stringify(result))
    if(process.env.REQUIRE_30==='1' && !sustained30(result)){
      console.error(result.map,'did not demonstrate 30 steps per second across all rolling windows')
      process.exitCode=1
    }
  }
}
