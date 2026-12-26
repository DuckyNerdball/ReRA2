import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

async function check(resolution){
  const q=s=>document.querySelector(s),start=performance.now()
  let tick=0,first,last,radarAt
  async function until(test){
    while(!test()){
      const error=q('main p')?.textContent||q('[role=status]')?.textContent
      if(tick>1200 || error && !/Loading|正在加载/.test(error)||performance.now()-start>130000)
        throw Error([error,tick,q('main div')?.dataset.event,q('main video')?.dataset.clip].join(' '))
      await new Promise(r=>setTimeout(r,40))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('#options').click()
  q('form').resolution.value=resolution
  q('form').speed.value='4'
  q('form').requestSubmit()
  await until(()=>!q('#settings').open)
  q('button.poster[data-game="ra2"]').click()
  q('section:not([hidden]) .campaign').click()
  await until(()=>q('.missions[open] .launch'))
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick>0 && detail.tick<100000){
      tick=detail.tick
      first??=[tick,performance.now()]
      last=performance.now()
    }
  })
  q('.missions[open] select[name=mission]').value='all01t.map'
  q('.missions[open] .launch').click()
  const clips=[]
  for(const kind of ['briefing','briefing','radar']){
    const current=()=>q('video[data-clip="'+kind+'"]')
    await until(()=>current()?.currentTime>0.35)
    const video=current()
    clips.push([kind,video.videoWidth,video.videoHeight,video.duration,tick])
    if(kind==='briefing')video.click()
    else radarAt=tick
  }
  await until(()=>tick>radarAt+625)
  return {resolution,clips,tick,rate:(tick-first[0])*1000/(last-first[1])}
}
const result=await runChrome('('+check+')('+JSON.stringify(process.argv[2]||'800x600')+')',
  'http://127.0.0.1:'+(process.argv[3]||8940)+'/#measure',155000)
console.log(JSON.stringify(result))
assert.deepEqual(result.clips.map(c=>c.slice(1,3)),[[640,480],[640,480],[140,110]])
