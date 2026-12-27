// Run against a local stage with both private menu loops.
import {runChrome} from './rtc-chrome.mjs'

async function check(){
  const q=s=>document.querySelector(s)
  const wait=ms=>new Promise(r=>setTimeout(r,ms))
  async function until(fn){
    for(let i=0;i<150;i++){
      if(fn())return
      await wait(50)
    }
    throw Error('Menu did not reach expected state: '+fn)
  }
  await until(()=>q('button.poster[data-game=ra2]')?.onclick)
  const results={}
  for(const id of ['ra2','yuri']){
    q('button.poster[data-game='+id+']').click()
    const section=q('section[data-game='+id+']')
    await until(()=>section.querySelector('.radar video')?.readyState>=2)
    const v=section.querySelector('video')
    if(section.hidden || !v.muted || !v.loop || v.videoWidth!==632 || v.videoHeight!==570)
      throw Error('Unexpected menu video '+id)
    const canvas=document.createElement('canvas')
    canvas.width=80
    canvas.height=72
    const ctx=canvas.getContext('2d')
    const frames=new Set()
    for(let i=0;i<7;i++){
      ctx.drawImage(v,0,0,80,72)
      frames.add(canvas.toDataURL())
      await wait(135)
    }
    if(frames.size<3 && !matchMedia('(prefers-reduced-motion: reduce)').matches)
      throw Error('Static radar '+id)
    results[id]=frames.size
    q('#back').click()
    if(!v.paused || v.isConnected || q('.radar'))throw Error('Stale menu video '+id)
  }
  const paths=performance.getEntriesByType('resource').map(e=>new URL(e.name).pathname)
  for(const id of Object.keys(results))
    if(!paths.some(p=>p.endsWith('/menu-'+id+'.bin')))throw Error('Wrong menu clip '+id)
  return results
}

console.log(await runChrome('('+check+')()','http://127.0.0.1:'+(process.env.PORT??8940)+'/'))
