import {runChrome} from './rtc-chrome.mjs'
import {play} from './omega-browser.mjs'

async function yuri(){
  const q=s=>document.querySelector(s)
  let tick=0
  const end=performance.now()+205000
  async function wait(fn){
    while(!fn()){
      const error=q('main p')?.textContent||q('[role=status]')?.textContent
      if(error||performance.now()>end)throw Error(error||'Yuri timeout '+tick)
      await new Promise(r=>setTimeout(r,50))
    }
  }
  await wait(()=>q('#options')?.onclick)
  q('#options').click()
  q('form').resolution.value='1920x1080'
  q('form').speed.value=6
  q('form').requestSubmit()
  await wait(()=>!q('dialog[open]'))
  document.addEventListener('primary-update',({detail})=>{
    if(!tick && detail.tick>0){
      // Otherwise the unattended pointer scrolls to the unexplored corner
      // as soon as the mission's intro releases the camera.
      const canvas=q('main canvas'),r=canvas.getBoundingClientRect()
      canvas.dispatchEvent(new PointerEvent('pointermove',{pointerType:'mouse',
        clientX:r.left+r.width/2,clientY:r.top+r.height/2}))
    }
    if(detail.tick<100000)tick=detail.tick
  })
  q('button.poster[data-game="yuri"]').click()
  q('section:not([hidden]) .campaign').click()
  const menu=q('.missions[open] [name=mission]')
  const item=[...menu.options].find(o=>/^sov04/i.test(o.value))
  if(!item)throw Error([...menu.options].map(o=>o.value).join(','))
  menu.value=item.value
  menu.onchange()
  q('.missions[open] .launch').click()
  await wait(()=>{
    const movie=q('video[data-clip=briefing]')
    if(movie?.currentTime>.25)movie.click()
    return tick>2350
  })
  return {map:item.value}
}
function prepare(){
  const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
  if(c.width!==1920||c.height!==1080)throw Error('Wrong resolution')
  return {x:Math.round(r.left+r.width/2),y:Math.round(r.top+r.height/2)}
}

// Runs in the page. Report full seconds separately so a high mean can't
// hide a stall. Leave any partial final second in the overall rate.
function stats(samples,elapsed){
  const gaps=samples.slice(1).map((t,i)=>t-samples[i]).sort((a,b)=>a-b)
  const windows=Array(Math.floor(elapsed/1000)).fill(0)
  for(const t of samples){
    const i=Math.floor(t/1000)
    if(i>=0 && i<windows.length)windows[i]++
  }
  return {perSecond:samples.length*1000/elapsed,windows,p95:gaps[Math.floor(gaps.length*.95)],max:gaps.at(-1)}
}

async function orders(edge,stats){
  const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
  const move=(x,y,buttons=0)=>c.dispatchEvent(new MouseEvent('mousemove',{movementX:x,movementY:y,buttons}))
  const button=down=>c.dispatchEvent(new PointerEvent(down?'pointerdown':'pointerup',
    {pointerType:'mouse',pointerId:1,button:0,buttons:down?1:0}))
  const wait=ms=>new Promise(r=>setTimeout(r,ms))
  const to=(x,y,buttons=0)=>move(Math.round(x*r.width/c.width),Math.round(y*r.height/c.height),buttons)
  const frames=[],changes=[],steps=[]
  let dirty=false,first,last,done=false
  function update({detail:d}){
    if(d.tick!==last?.tick)steps.push(performance.now()-start)
    first??=d
    last=d
    if(d.width>=320 && d.height>=128)dirty=true
  }
  function frame(){
    if(done)return
    const time=performance.now()-start
    frames.push(time)
    if(dirty)changes.push(time)
    dirty=false
    requestAnimationFrame(frame)
  }
  // The intro tours two islands before returning to the infantry at HQ.
  // Box-select the formation, then order a move east across the courtyard.
  const green=()=>{
    const data=c.getContext('2d').getImageData(900,420,235,160).data
    let n=0
    for(let i=0;i<data.length;i+=4)
      if(data[i+1]>150 && data[i+1]-data[i]>85 && data[i+1]-data[i+2]>85)n++
    return n
  }
  const before=green()
  move(-3000,-3000)
  to(555,365)
  await wait(200)
  button(true)
  await wait(150)
  to(340,230,1)
  await wait(250)
  button(false)
  await wait(220)
  to(175,-100)
  await wait(180)
  const start=performance.now()
  document.addEventListener('primary-update',update)
  frame()
  button(true)
  await wait(120)
  button(false)
  await wait(7880)
  done=true
  document.removeEventListener('primary-update',update)
  const elapsed=performance.now()-start
  if(green()-before<100)throw Error('Selected troops did not reach the destination')
  if(steps.length<2 || !changes.length)throw Error('No movement updates')
  return {frames:stats(frames,elapsed),changes:stats(changes,elapsed),steps:stats(steps,elapsed),
    first:first.tick,last:last.tick,tps:(last.tick-first.tick)*1000/elapsed}
}

async function drag(edge,stats){
  const c=document.querySelector('main canvas')
  if(document.pointerLockElement!==c)throw Error('Expected pointer lock')
  let start,first,last,dirty=false,moves=0,previous
  const frames=[],views=[],steps=[],pauses=[]
  function update({detail:d}){
    if(!Number.isFinite(start))return
    if(d.tick!==last?.tick)steps.push(performance.now()-start)
    first??=d
    last=d
    if(d.width>=320 && d.height>=128)dirty=true
  }
  document.addEventListener('primary-update',update)
  const move=(x,y,buttons)=>c.dispatchEvent(new MouseEvent('mousemove',{movementX:x,movementY:y,buttons}))
  const button=down=>c.dispatchEvent(new PointerEvent(down?'pointerdown':'pointerup',
    {pointerType:'mouse',pointerId:1,button:2,buttons:down?2:0}))
  const r=c.getBoundingClientRect()
  move(-3000,-3000,0)
  move(Math.round(r.width/2),Math.round(r.height/2),0)
  await new Promise(done=>setTimeout(done,120))
  start=performance.now()
  if(!edge)button(true)
  let px=0,py=0
  for(;;){
    await new Promise(requestAnimationFrame)
    const ms=performance.now()-start
    // Many guest updates can be submitted in one browser frame.
    // Count changes of camera position separately from other dirty regions.
    if(dirty)frames.push(ms)
    if(last?.camera){
      const [x,y]=last.camera
      if(previous && (previous[0]!==x || previous[1]!==y)){
        const gap=ms-(views.at(-1)??0)
        if(gap>150)pauses.push({at:Math.round(ms-gap),ms:Math.round(gap),from:previous,to:[x,y]})
        views.push(ms)
      }
      previous=last.camera
    }
    dirty=false
    if(ms>10000)break
    if(edge){
      // Keep the cursor at an edge without holding a button. Reverse
      // once per second, retaining any time spent at the map boundary.
      const direction=Math.floor(ms/1000)%2?1:-1
      if(direction!==px){
        move(direction*3000,0,0)
        px=direction
        moves++
      }
      continue
    }
    const phase=ms*Math.PI/345
    const x=Math.round(34*Math.sin(phase)),y=0
    move(x-px,y-py,2)
    px=x;py=y;moves++
  }
  document.removeEventListener('primary-update',update)
  if(edge)move(-px*Math.round(r.width/2),0,0)
  else button(false)
  const error=document.querySelector('main p')?.textContent||document.querySelector('[role=status]')?.textContent
  if(error || !first || !frames.length)throw Error(error||'No camera redraw')
  const elapsed=performance.now()-start
  if(views.length<10)throw Error('No sustained camera motion '+views.length)
  return {moves,elapsed,first:first.tick,last:last.tick,tps:(last.tick-first.tick)*1000/elapsed,
    large:stats(frames,elapsed),camera:stats(views,elapsed),steps:stats(steps,elapsed),pauses}
}
const sunlight=process.argv[2]==='sunlight'
if(!['mo','yuri','sunlight'].includes(process.argv[2]))throw Error('Expected mo, yuri or sunlight')
const src=process.argv[2]==='yuri'?'('+yuri+')()'
  :sunlight?'('+play+')("campaign","ASUNLIGHT",0,"1920x1080",1020,4)'
  :'('+play+')("skirmish","Standard",0,"1920x1080",300,6)'
const out=await runChrome(src,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',240000,async({map},call)=>{
  async function evaluate(fn,edge=false){
    const r=await call('Runtime.evaluate',{expression:'('+fn+')('+edge+','+stats+')',awaitPromise:true,returnByValue:true})
    if(r.exceptionDetails)throw Error(r.exceptionDetails.exception.description)
    return r.result.value
  }
  const point=await evaluate(prepare)
  for(const type of ['mouseMoved','mousePressed','mouseReleased'])
    await call('Input.dispatchMouseEvent',{type,...point,button:'left',clickCount:1,buttons:type==='mousePressed'?1:0})
  await new Promise(r=>setTimeout(r,300))
  let units
  if(sunlight){
    for(const type of ['keyDown','keyUp'])await call('Input.dispatchKeyEvent',{type,key:'h',code:'KeyH',windowsVirtualKeyCode:72})
    await new Promise(r=>setTimeout(r,600))
    units=await evaluate(orders)
  }
  return {map,units,...await evaluate(drag),edge:sunlight?await evaluate(drag,true):undefined}
})
console.log(JSON.stringify(out))
