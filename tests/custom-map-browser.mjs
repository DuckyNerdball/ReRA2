// Pass a local multiplayer file and optionally the entry game and expected engine.
// The browser profile is isolated and removed on exit.
import {readFile} from 'node:fs/promises'
import {basename} from 'node:path'
import {runChrome} from './rtc-chrome.mjs'

// Pass --score after the engine for a fixture that ends on its own.
async function play(name,bytes,game,engine,score){
  const q=s=>document.querySelector(s)
  const deadline=performance.now()+180000
  let failure,first,last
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
  q('button.poster[data-game="'+game+'"]').click()
  q(game==='ra2'?'#maps':'#maps-'+game).click()
  await until(()=>!q('.map-area').inert)
  const drop=new DataTransfer()
  drop.items.add(new File([Uint8Array.from(atob(bytes),ch=>ch.charCodeAt(0))],name))
  q('.map-console').dispatchEvent(new DragEvent('drop',{dataTransfer:drop}))
  await until(()=>q('.play-map:enabled') && !q('.map-area').inert)
  const title=q('.map-files [aria-pressed=true] strong').textContent
  if(q('.map-preview select') || !q('.map-preview canvas'))throw Error('Unexpected preview')
  q('.play-map').click()
  await until(()=>q('.match[open]'))
  if(q('.match[open]').dataset.game!==engine)throw Error('Wrong engine')
  const selected=()=>q('.match[open] .map-list option:checked')
  if(!selected()?.text.endsWith(title))throw Error('Wrong map')
  const slots=document.querySelectorAll('.match[open] .player:not(.columns):not([hidden])').length
  const launch=q('.match[open] .start-battle')
  if(!launch || launch.disabled || !launch.getClientRects().length)throw Error('Start Game unavailable')
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick>0 && detail.tick<100000){
      first??=detail.tick
      last=detail
    }
  })
  launch.click()
  if(score){
    await until(()=>q('main [data-event="dialog:264"]'))
    await new Promise(resolve=>setTimeout(resolve,3900))
    const rect=q('main canvas').getBoundingClientRect()
    return {title,x:rect.left+rect.width*.9,y:rect.top+rect.height*.926}
  }
  await until(()=>last && last.tick>=first+60)
  return {title,game,engine,slots,first,tick:last.tick,counts:last.counts}
}
const file=process.argv[2]
const game=process.argv[3]??{mpr:'ra2',yrm:'yuri',map:'mental-omega'}[file.split('.').pop().toLowerCase()]
async function continueScore({title,x,y},call){
  for(const type of ['mouseMoved','mousePressed','mouseReleased']){
    await call('Input.dispatchMouseEvent',{type,x,y,button:'left',clickCount:1,buttons:type==='mousePressed'?1:0})
    await new Promise(resolve=>setTimeout(resolve,160))
  }
  for(let i=0;i<150;i++){
    const {result}=await call('Runtime.evaluate',{expression:"document.querySelector('.match[open] .plate span')?.textContent",returnByValue:true})
    if(result.value?.endsWith(title))return {title,restored:true}
    await new Promise(resolve=>setTimeout(resolve,100))
  }
  throw Error('Score did not return to web skirmish settings')
}
const score=process.argv[5]==='--score'
const args=[basename(file),await readFile(file,'base64'),game,process.argv[4]??game,score]
const expression='('+play+')(...'+JSON.stringify(args)+')'
console.log(await runChrome(expression,'http://127.0.0.1:'+(process.env.PORT??8940)+'/#measure',200000,
  score?continueScore:undefined))
