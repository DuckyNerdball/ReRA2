import assert from 'node:assert/strict'
import {backgroundRun} from './rtc-background.mjs'

async function start(game,campaign){
  const q=s=>document.querySelector(s)
  async function until(test){
    const end=performance.now()+150000
    while(!test()){
      const error=q('main p')?.textContent
      if(error||performance.now()>end)throw Error(error||'Timeout starting '+game)
      await new Promise(resolve=>setTimeout(resolve,50))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('button.poster[data-game="'+game+'"]').click()
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick<100000)window.framesSeen[0]=detail.tick
  })
  if(campaign){
    q('section:not([hidden]) .campaign').click()
    const select=q('.missions[open] [name=mission]')
    select.value=game==='ra2'?'all02s.map':game==='yuri'?'all02umd.map':'AREDDAWN'
    if(!select.value)throw Error('Missing campaign mission')
    select.onchange()
    q('.missions[open] .launch').click()
  }else{
    q('section:not([hidden]) .skirmish').click()
    q('.battlefield .start-battle').click()
  }
  await until(()=>{
    const film=q('video[data-clip=briefing]')
    if(film?.currentTime>.35)film.click()
    return window.framesSeen[0]>=55
  })
  return true
}

const game=process.argv[2]??'ra2',campaign=process.argv.includes('--campaign')
const expression='('+start+')('+JSON.stringify(game)+','+campaign+')'
assert(await backgroundRun(expression,(process.env.SITE??'http://127.0.0.1:8943/')+'#measure',1))
console.log(game,campaign?'campaign':'skirmish','continued in background')
