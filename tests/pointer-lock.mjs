import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

async function start(){
  const q=s=>document.querySelector(s)
  let tick=0
  async function until(test){
    while(!test()){
      if(q('main p'))throw Error(q('main p').textContent)
      await new Promise(r=>setTimeout(r,25))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('button.poster[data-game="ra2"]').click()
  q('section:not([hidden]) .skirmish').click()
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick<100000)tick=detail.tick
  })
  q('.battlefield .start-battle').click()
  await until(()=>tick>=20)
  const canvas=q('main canvas'),r=canvas.getBoundingClientRect()
  const context=canvas.getContext('2d')
  window.pan=async(dx,dy)=>{
    const move=(movementX,movementY)=>canvas.dispatchEvent(new MouseEvent('mousemove',{movementX,movementY}))
    const settle=tick+24
    await until(()=>tick>=settle)
    const image=()=>new Uint32Array(context.getImageData(0,0,620,550).data.buffer)
    const before=image(),at=tick
    move(dx*2000,dy*2000)
    await until(()=>tick>=at+9)
    const after=image()
    move(-dx*r.width/2,-dy*r.height/2)
    let best=0,offset=0
    for(let d=-160;d<=160;d++){
      let score=0
      for(let y=165;y<385;y+=4)for(let x=165;x<455;x+=4){
        const i=y*620+x
        if((before[i]&0xffffff) && before[i]===after[i+d*(dx||dy*620)])score++
      }
      if(score>best){best=score;offset=d}
    }
    return offset
  }
  return {x:Math.floor(r.left+r.width/2),y:Math.floor(r.top+r.height/2)}
}

await runChrome('('+start+')()','http://127.0.0.1:8940/#measure',120000,async(point,call)=>{
  const read=async expression=>(await call('Runtime.evaluate',{expression})).result.value
  const wait=async test=>{
    for(let i=0;i<60;i++){
      if(await read(test))return
      await new Promise(r=>setTimeout(r,50))
    }
    assert.fail(test)
  }
  const click=async()=>{
    for(const type of ['mouseMoved','mousePressed','mouseReleased'])
      await call('Input.dispatchMouseEvent',{type,...point,button:'left',clickCount:1,buttons:type==='mousePressed'?1:0})
    await wait("document.pointerLockElement===document.querySelector('main canvas')")
  }
  await click()
  const offsets=[]
  for(const args of ['0,1','0,-1','1,0','-1,0']){
    const {result}=await call('Runtime.evaluate',{expression:'pan('+args+')',awaitPromise:true})
    offsets.push(result.value)
  }
  console.log('Terrain offsets relative to input',offsets)
  assert(offsets.every(d=>d<0))
  for(const key of ['Escape','F10']){
    for(const type of ['keyDown','keyUp'])await call('Input.dispatchKeyEvent',{type,key,code:key})
    await wait('!document.pointerLockElement')
    if(key==='Escape'){
      await wait("getComputedStyle(document.querySelector('main canvas')).cursor==='default'")
      await click()
    }else await wait("document.querySelector('#settings').open")
  }
  console.log('Battle click, Esc, relock and F10 passed')
})
