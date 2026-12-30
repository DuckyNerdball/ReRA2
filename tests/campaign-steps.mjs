// PORT=8940 node tests/campaign-steps.mjs omega ra2 yuri
// Keep the simulation counter independent of changed primary-surface pixels.
import assert from 'node:assert/strict'
import {runChrome} from './rtc-chrome.mjs'
import {play} from './omega-browser.mjs'

async function soviet(steps,game){
  const mission=game==='ra2'?'sov01t.map':'sov04dmd.map'
  const q=s=>document.querySelector(s)
  const deadline=performance.now()+240000
  let first,last,failure
  window.addEventListener('error',e=>{failure=e.message})
  window.addEventListener('unhandledrejection',e=>{failure=String(e.reason)})
  async function until(ready){
    while(!ready()){
      const error=failure||q('main p')?.textContent||q('[role=status]')?.textContent
      if(error||performance.now()>deadline)throw Error(error||mission+' timeout')
      await new Promise(resolve=>setTimeout(resolve,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('#options').click()
  const form=q('form')
  form.resolution.value='1920x1080'
  form.speed.value=4
  form.requestSubmit()
  await until(()=>!q('dialog[open]'))
  document.addEventListener('primary-update',({detail:d})=>{
    if(d.tick<=0||d.tick>=100000||d.tick===last?.tick||last?.tick-first?.tick>=steps)return
    last={...d,time:performance.now()}
    first??=last
  })
  q('button.poster[data-game="'+game+'"]').click()
  q('section:not([hidden]) .campaign').click()
  const menu=q('.missions[open] [name=mission]')
  menu.value=[...menu.options].find(o=>o.value.toLowerCase()===mission).value
  menu.onchange()
  q('.missions[open] .launch').click()
  await until(()=>{
    const movie=q('video[data-clip=briefing]')
    if(movie?.currentTime>.25)movie.click()
    return last?.tick-first?.tick>=steps
  })
  const {width,height}=q('main canvas')
  return {map:menu.value,first,last,size:width+'x'+height}
}

async function measure(run){
  const steps=[],updates=[]
  let hidden=document.hidden
  document.addEventListener('visibilitychange',()=>{hidden ||= document.hidden})
  document.addEventListener('simulation-step',({detail:d})=>steps.push(d))
  document.addEventListener('primary-update',({detail:{tick}})=>{
    if(updates.at(-1)?.tick!==tick)updates.push({tick,time:performance.now()})
  })
  const {map,first,last,size}=await run()
  if(hidden)throw Error('Campaign lost foreground visibility during measurement')
  return {map,first,last,size,steps,updates}
}

function stats(rows){
  const first=rows[0],last=rows.at(-1)
  const gaps=rows.slice(1).map((row,i)=>({
    tick:row.tick,ms:row.time-rows[i].time,steps:row.tick-rows[i].tick
  })).sort((a,b)=>a.ms-b.ms)
  const n=last.tick-first.tick
  const windows=rows.slice(30).map((row,i)=>row.time-rows[i].time)
  // Attribute overruns only to consecutive simulation ticks. Surface updates
  // can span several ticks, or omit the cumulative engine counters entirely.
  const wasm=n===gaps.length && first.wasmMs!==undefined
    ? rows.slice(1).map((row,i)=>row.wasmMs-rows[i].wasmMs).sort((a,b)=>a-b)
    : undefined
  return {from:first.tick,to:last.tick,tps:1000*n/(last.time-first.time),
    wasmMs:first.wasmMs===undefined?undefined:(last.wasmMs-first.wasmMs)/n,
    yieldMs:first.yieldMs===undefined?undefined:(last.yieldMs-first.yieldMs)/n,
    wasmOverBudget:wasm?.filter(ms=>ms>1000/30).length,
    wasmP95:wasm?.[Math.floor((n-1)*.95)],
    p95:gaps[Math.floor((gaps.length-1)*.95)].ms,over50:gaps.filter(g=>g.ms>50).length,
    worst:gaps.slice(-5).reverse(),unobserved:n-gaps.length,
    rolling30:n===gaps.length?{count:windows.length,overSecond:windows.filter(t=>t>1000).length,
      worstMs:Math.max(...windows)}:undefined}
}

const count=Number(process.env.STEPS??600)
assert(Number.isSafeInteger(count) && count>=600)
const games=process.argv.slice(2)
for(const game of games.length?games:['omega','ra2']){
  assert(['omega','ra2','yuri'].includes(game))
  const trial=game==='omega'
    ? '('+play+')("campaign","AWITHER",0,"1920x1080",'+count+',4)'
    : '('+soviet+')('+count+','+JSON.stringify(game)+')'
  const url='http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure'
  const data=await runChrome('('+measure+')(()=>'+trial+')',url,380000)
  const {first,last,steps,updates,map,size}=data
  assert.equal(size,'1920x1080')
  assert.equal(first.gameSpeed,2)
  assert.equal(last.gameSpeed,2)
  const rows=steps.filter(s=>s.tick>=first.tick && s.tick<=first.tick+count)
  assert.equal(rows.length,count+1,'incomplete step data')
  rows.forEach((s,i)=>assert.equal(s.tick,first.tick+i))
  const simulation=stats(rows)
  const changed=stats(updates.filter(s=>s.tick>=first.tick && s.tick<=last.tick))
  console.log(JSON.stringify({game,map,size,simulation,changed,
    opening:stats(rows.slice(0,301)),later:stats(rows.slice(300)),
    laterChanged:stats(updates.filter(s=>s.tick>=first.tick+300 && s.tick<=last.tick)),
    trace:process.env.TRACE?rows:undefined}))
  if(process.env.REQUIRE_30==='1' && simulation.rolling30.overSecond)process.exitCode=1
}
