import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

async function scrollBattle(game) {
  const q=s=>document.querySelector(s)
  async function until(test) {
    const end=performance.now()+110000
    while(!test()) {
      const error=q('main p')?.textContent
      if(error || performance.now()>end)throw Error(error||'Timeout at tick '+tick)
      await new Promise(r=>setTimeout(r,30))
    }
  }
  let tick=0
  await until(()=>q('#options')?.onclick)
  q('#options').click()
  q('form').resolution.value='1024x768'
  q('form').requestSubmit()
  await until(()=>!q('#settings').open)
  q('button.poster[data-game="'+game+'"]').click()
  q('section:not([hidden]) .skirmish').click()
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick<100000)tick=Math.max(tick,detail.tick)
  })
  q('.battlefield .start-battle').click()
  await until(()=>tick>=8)
  const canvas=q('main canvas'),ctx=canvas.getContext('2d')
  const r=canvas.getBoundingClientRect()
  function move(y) {
    canvas.dispatchEvent(new PointerEvent('pointermove',{pointerType:'mouse',button:-1,
      clientX:r.left+r.width/2,clientY:y,bubbles:true}))
  }
  const center=()=>move(r.top+r.height/2)
  center()
  await until(()=>tick>=30)
  // Track vertical translation of textured terrain, ignoring black shroud and HUD.
  const image=()=>new Uint32Array(ctx.getImageData(0,0,840,720).data.buffer)
  const offset=(a,b)=>{
    let best=0,dy=0
    for(let d=-180;d<=180;d++) {
      let matches=0
      for(let y=185;y<535;y+=6)for(let x=64;x<820;x+=7) {
        const i=y*840+x
        if((a[i]&0xffffff) && a[i]===b[i+d*840])matches++
      }
      if(matches>best){best=matches;dy=d}
    }
    return [dy,best]
  }
  async function measure(y) {
    // Wait for the previous camera movement to decelerate.
    const settled=tick+25
    await until(()=>tick>=settled)
    const before=image(),at=tick
    move(y)
    if(y!==r.top+r.height/2)canvas.parentElement.dispatchEvent(new PointerEvent('pointerleave',{
      pointerType:'mouse',clientX:r.left+r.width/2,clientY:y<r.top+10?-2:innerHeight+2}))
    await until(()=>tick>=at+8)
    center()
    return offset(before,image())
  }
  const down=await measure(r.bottom-6)
  const up=await measure(r.top+6)
  const rest=await measure(r.top+r.height/2)
  return {game,down,up,rest,width:r.width,height:r.height}
}
const result=await runChrome('('+scrollBattle+')('+JSON.stringify(process.argv[2]||'ra2')+')',
  (process.argv[3]||'http://127.0.0.1:8940/')+'#measure',160000)
console.log(result)
assert(result.down[0]<0 && result.up[0]>0 && result.rest[0]===0)
