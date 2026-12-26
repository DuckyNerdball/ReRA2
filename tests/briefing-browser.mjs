import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

async function check(resolution,game,mission){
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
  q('button.poster[data-game="'+game+'"]').click()
  q('section:not([hidden]) .campaign').click()
  await until(()=>q('.missions[open] .launch'))
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick>0 && detail.tick<100000){
      tick=detail.tick
      first??=[tick,performance.now()]
      last=performance.now()
    }
  })
  const list=q('.missions[open] select[name=mission]')
  list.value=mission
  if(list.value!==mission)throw Error('missing mission '+mission)
  q('.missions[open] .launch').click()
  const clips=[],seen=new Set()
  await until(()=>{
    const video=q('video[data-clip]')
    if(video && !seen.has(video) && video.currentTime>.35){
      seen.add(video)
      const kind=video.dataset.clip
      clips.push([kind,video.videoWidth,video.videoHeight,video.duration,tick])
      if(kind==='briefing')video.click()
      else radarAt??=tick
    }
    return tick>(radarAt===undefined?950:radarAt+(mission==='all01t.map'?625:100))
  })
  return {game,mission,resolution,clips,tick,rate:(tick-first[0])*1000/(last-first[1])}
}
const [resolution='800x600',port='8940',mission='all01t.map']=process.argv.slice(2)
const game=mission.endsWith('md.map')?'yuri':'ra2'
const result=await runChrome('('+check+')(...'+JSON.stringify([resolution,game,mission])+')',
  'http://127.0.0.1:'+port+'/#measure',155000)
console.log(JSON.stringify(result))
const full=game==='ra2'?[640,480]:[800,600]
const briefings=result.clips.filter(c=>c[0]==='briefing')
assert(briefings.length && briefings.every(c=>c[1]===full[0] && c[2]===full[1]))
if(game==='ra2' && !mission.startsWith('trn'))assert(briefings.length>=2,'missing mission movie after intro')
if(['all01t.map','all02s.map','all01umd.map','all02umd.map'].includes(mission)||process.env.EXPECT_RADAR==='1')
  assert(result.clips.some(c=>c[0]==='radar' && c[1]===140 && c[2]===110))
