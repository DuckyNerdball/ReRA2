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

async function drag(){
  const c=document.querySelector('main canvas')
  if(document.pointerLockElement!==c)throw Error('Expected pointer lock')
  let start,first,last,dirty=false,moves=0,previous
  const frames=[],views=[]
  document.addEventListener('primary-update',({detail:d})=>{
    if(!Number.isFinite(start))return
    first??=d
    last=d
    if(d.width>=320 && d.height>=128)dirty=true
  })
  const move=(x,y,buttons)=>c.dispatchEvent(new MouseEvent('mousemove',{movementX:x,movementY:y,buttons}))
  const button=down=>c.dispatchEvent(new PointerEvent(down?'pointerdown':'pointerup',
    {pointerType:'mouse',pointerId:1,button:2,buttons:down?2:0}))
  const r=c.getBoundingClientRect()
  move(-3000,-3000,0)
  move(Math.round(r.width/2),Math.round(r.height/2),0)
  await new Promise(done=>setTimeout(done,120))
  start=performance.now()
  button(true)
  let px=0,py=0
  for(;;){
    await new Promise(requestAnimationFrame)
    const ms=performance.now()-start
    // Many guest updates can be submitted in one browser frame.
    // Count changes of camera position separately from other dirty regions.
    if(dirty)frames.push(ms)
    if(last?.camera){
      const [x,y]=last.camera
      if(previous && (previous[0]!==x || previous[1]!==y))views.push(ms)
      previous=last.camera
    }
    dirty=false
    if(ms>10000)break
    const phase=ms*Math.PI/345
    const x=Math.round(34*Math.sin(phase)),y=0
    move(x-px,y-py,2)
    px=x;py=y;moves++
  }
  button(false)
  const error=document.querySelector('main p')?.textContent||document.querySelector('[role=status]')?.textContent
  if(error || !first || !frames.length)throw Error(error||'No camera redraw')
  const elapsed=performance.now()-start
  if(views.length<10)throw Error('No sustained camera motion '+views.length)
  function stats(samples){
    const gaps=samples.slice(1).map((v,i)=>v-samples[i]).sort((a,b)=>a-b)
    return {perSecond:samples.length*1000/elapsed,p95:gaps[Math.floor(gaps.length*.95)],max:gaps.at(-1)}
  }
  return {moves,elapsed,first:first.tick,last:last.tick,tps:(last.tick-first.tick)*1000/elapsed,
    large:stats(frames),camera:stats(views)}
}
if(!['mo','yuri'].includes(process.argv[2]))throw Error('Expected mo or yuri')
const src=process.argv[2]==='yuri'?'('+yuri+')()':'('+play+')("skirmish","Standard",0,"1920x1080",300,6)'
const out=await runChrome(src,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',240000,async({map},call)=>{
  async function evaluate(fn){
    const r=await call('Runtime.evaluate',{expression:'('+fn+')()',awaitPromise:true,returnByValue:true})
    if(r.exceptionDetails)throw Error(r.exceptionDetails.exception.description)
    return r.result.value
  }
  const point=await evaluate(prepare)
  for(const type of ['mouseMoved','mousePressed','mouseReleased'])
    await call('Input.dispatchMouseEvent',{type,...point,button:'left',clickCount:1,buttons:type==='mousePressed'?1:0})
  await new Promise(r=>setTimeout(r,300))
  return {map,...await evaluate(drag)}
})
console.log(JSON.stringify(out))
