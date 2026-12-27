// PORT=8940 node tests/xarena-speed.mjs '/path/to/X-Arena TD [Update3].map'
// Requires a staged site with Yuri assets. The isolated Chrome profile is
// deleted on exit. No map, roster or speed settings are persisted.
import {readFile} from 'node:fs/promises'
import {basename} from 'node:path'
import {runChrome} from './rtc-chrome.mjs'

async function play(name,bytes,opts){
  const q=s=>document.querySelector(s)
  const deadline=performance.now()+300000
  let failure,last
  window.addEventListener('unhandledrejection',e=>{failure=String(e.reason)})
  window.addEventListener('error',e=>{failure=e.message})
  async function until(test){
    while(!test()){
      const error=q('main p')?.textContent||q('[role=status]')?.textContent||q('.map-console output')?.textContent||failure
      if(error||performance.now()>deadline)throw Error(error||String(test))
      await new Promise(resolve=>setTimeout(resolve,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('#options').click()
  const form=q('form')
  form.resolution.value=opts.resolution
  form.speed.value=6
  form.requestSubmit()
  await until(()=>!q('dialog[open]'))
  q('button.poster[data-game="yuri"]').click()
  q('#maps-yuri').click()
  await until(()=>!q('.map-area').inert)
  const drop=new DataTransfer()
  drop.items.add(new File([Uint8Array.from(atob(bytes),ch=>ch.charCodeAt(0))],name))
  q('.map-console').dispatchEvent(new DragEvent('drop',{dataTransfer:drop}))
  await until(()=>q('.play-map:enabled') && !q('.map-area').inert)
  const title=q('.map-files [aria-pressed=true] strong').textContent
  if(q('.map-preview select') || !q('.map-preview canvas'))throw Error('Unexpected preview')
  q('.play-map').click()
  await until(()=>q('.match[open]'))
  if(q('.match[open]').dataset.game!=='yuri')throw Error('Wrong engine')
  const selected=()=>q('.match[open] .map-list option:checked')
  if(!selected()?.text.endsWith(title))throw Error('Wrong map')
  const launch=q('.match[open] .start-battle')
  if(!launch || launch.disabled || !launch.getClientRects().length)throw Error('Start Game unavailable')
  const change=(node,value)=>{node.value=value;node.onchange?.();node.oninput?.()}
  const rows=[...document.querySelectorAll('.match[open] .player:not(.columns):not([hidden])')]
  if(rows.length!==5)throw Error('Expected X-Arena five-player map')
  for(const [i,row] of rows.entries()){
    if(i)change(row.firstChild,1)
    change(row.children[2],i===4?5:i)
    change(row.lastChild.previousSibling,i)
    change(row.lastChild,i===4?1:0)
  }
  const fields=q('.match[open] .rules').querySelectorAll('input[type=range]')
  change(fields[0],6)
  change(fields[2],0)
  if(launch.disabled)throw Error('Invalid X-Arena roster')
  const trace=[]
  let start,base
  document.addEventListener('primary-update',({detail:d})=>{
    if(d.tick<=0 || d.tick>=100000 || last?.tick===d.tick)return
    last=d
    const t=performance.now()
    // Update 3 spawns eight Conscripts near tick 3031. Measure from the
    // actual infantry count increase, excluding the empty countdown.
    if(d.tick>2800 && d.tick<3000)base=d.counts[0]
    if(!start && d.tick>=3000 && d.counts[0]>=base+8)start={t,tick:d.tick,base}
    if(!start && d.tick>3300)failure='Missing first wave'
    if(start)trace.push([d.tick,t,...d.counts,d.wasmMs,d.yieldMs,d.requestedMs,d.rgbMs,d.paintMs,d.presents])
  })
  launch.click()
  await until(()=>start && (opts.ms ? last.tick>start.tick && trace.at(-1)[1]>=start.t+opts.ms : last.tick>=6000))
  const {width,height}=q('main canvas')
  if(width+'x'+height!==opts.resolution || last.gameSpeed!==0 || last.aiCount!==4 ||
     last.players?.length!==5 || last.players.some((p,i)=>p.position!==i || p.team!==(i===4?1:0)))
    throw Error('Unexpected resolution, speed or teams '+JSON.stringify(last))
  if(!opts.ms && (start.tick!==3031 || last.counts[0]!==base+360))
    throw Error('Unexpected wave timing or infantry count')
  return {title,start,last,trace:opts.ms?trace:trace.filter(r=>r[0]<=6000),size:[width,height]}
}
const file=process.argv[2]
if(!file)throw Error('Provide the path to X-Arena TD [Update3].map')
const opts={resolution:process.env.RESOLUTION??'1920x1080',ms:Number(process.env.SAMPLE_MS??0)}
const args=[basename(file),await readFile(file,'base64'),opts]
const expression='('+play+')(...'+JSON.stringify(args)+')'
const result=await runChrome(expression,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',320000)
const {trace,...summary}=result
const round=x=>Math.round(x*10)/10
function rates(rows){
  if(rows.length<2)return
  const [first]=rows,last=rows.at(-1)
  const rate=(a,b)=>1000*(b[0]-a[0])/(b[1]-a[1])
  const windows=[]
  let prev=first
  for(const row of rows){
    if(row[1]-prev[1]<1000)continue
    windows.push(rate(prev,row))
    prev=row
  }
  windows.sort((a,b)=>a-b)
  return {from:first[0],to:last[0],average:round(rate(first,last)),windows:windows.length,
    atLeast60:windows.filter(x=>x>=60).length,min:round(windows[0]),p05:round(windows[Math.floor(windows.length*.05)])}
}
console.log(JSON.stringify({...summary,whole:rates(trace),first30s:rates(trace.filter(r=>r[1]-summary.start.t<=30000)),
  fullWave:rates(trace.filter(r=>r[0]>=4351 && r[0]<=6000)),
  congestion:rates(trace.filter(r=>r[0]>=5700 && r[0]<=6000)),trace:process.env.TRACE ? trace : undefined}))
