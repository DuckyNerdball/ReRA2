import {runChrome} from './rtc-chrome.mjs'
import assert from 'node:assert/strict'

const game=process.argv[2]
const quit=process.argv[3]==='quit' && (process.argv[4] || 'campaign')
assert([undefined,'ra2','yuri'].includes(game) || (game==='mental-omega' && quit))
async function start(game,quit){
  const q=s=>document.querySelector(s)
  let tick=0
  const deadline=performance.now()+(quit?180000:90000)
  async function until(test){
    while(!test()){
      if(performance.now()>deadline)throw Error(JSON.stringify([tick,q('main div')?.dataset.event,q('[role=status]')?.textContent]))
      if(q('main p'))throw Error(q('main p').textContent)
      await new Promise(r=>setTimeout(r,25))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('button.poster[data-game="'+(game || 'ra2')+'"]').click()
  document.addEventListener('primary-update',({detail})=>{
    if(detail.tick<100000)tick=detail.tick
  })
  if(game && quit!=='skirmish'){
    q('section:not([hidden]) .campaign').click()
    const select=q('.missions[open] [name=mission]')
    select.value=game==='mental-omega'?'AREDDAWN':game==='ra2'?'all02s.map':'all02umd.map'
    if(!select.value)throw Error('missing mission')
    select.onchange()
    if(quit)q('.missions[open] [name=difficulty]').value='0'
    q('.missions[open] .launch').click()
    await until(()=>{
      const movie=q('video[data-clip=briefing]')
      if(movie?.currentTime>.35)movie.click()
      return tick>=100
    })
  }else{
    q('section:not([hidden]) .skirmish').click()
    if(quit){
      const credits=q('.rules [step="500"]')
      credits.value=8500
      credits.oninput()
      window.currentTick=()=>tick
      window.battleReady=()=>until(()=>tick>=35)
      const r=q('.battlefield .start-battle').getBoundingClientRect()
      return {x:r.left+r.width/2,y:r.top+r.height/2}
    }
    q('.battlefield .start-battle').click()
    await until(()=>tick>=20)
  }
  const canvas=q('main canvas'),r=canvas.getBoundingClientRect()
  const context=canvas.getContext('2d')
  window.currentTick=()=>tick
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

await runChrome('('+start+')('+JSON.stringify(game)+','+JSON.stringify(quit)+')',(process.env.SITE || 'http://127.0.0.1:'+(process.env.PORT||8940)+'/')+'#measure',quit?240000:120000,async(point,call)=>{
  const read=async expression=>(await call('Runtime.evaluate',{expression,returnByValue:true})).result.value
  const wait=async test=>{
    for(let i=0;i<(quit?240:60);i++){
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
  if(quit==='skirmish'){
    await click() // The only click before playing is Start Game.
    const ready=await call('Runtime.evaluate',{expression:'battleReady()',awaitPromise:true})
    assert(!ready.exceptionDetails,ready.exceptionDetails?.exception?.description)
    assert(await read("document.pointerLockElement===document.querySelector('main canvas')"))
    // Drag a box over the initial army without a preceding focus click.
    const green=()=>read(`(()=>{
      const c=document.querySelector('main canvas')
      const data=c.getContext('2d').getImageData(60,60,540,460).data
      let n=0
      for(let i=0;i<data.length;i+=4)
        if(data[i+1]>150 && data[i+1]-data[i]>85 && data[i+1]-data[i+2]>85)n++
      return n
    })()`)
    const move=(x,y,buttons=0)=>read(`(()=>{
      const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
      c.dispatchEvent(new MouseEvent('mousemove',{movementX:Math.round(${x}*r.width/c.width),
        movementY:Math.round(${y}*r.height/c.height),buttons:${buttons}}))
    })()`)
    const step=async()=>wait('currentTick()>'+(await read('currentTick()')+4))
    await move(-300,-200)
    await step()
    const before=await green()
    await call('Input.dispatchMouseEvent',{type:'mousePressed',...point,button:'left',clickCount:1,buttons:1})
    await step()
    await move(475,370,1)
    await step()
    await call('Input.dispatchMouseEvent',{type:'mouseReleased',...point,button:'left',clickCount:1,buttons:0})
    await step()
    const after=await green()
    assert(after>before+100,JSON.stringify({game,before,after}))
    console.log(game,'First drag selected units',{before,after})
  }else await click()
  const offsets=[]
  for(const args of game?[]:['0,1','0,-1','1,0','-1,0']){
    const {result}=await call('Runtime.evaluate',{expression:'pan('+args+')',awaitPromise:true})
    offsets.push(result.value)
  }
  if(!game)console.log('Terrain offsets relative to input',offsets)
  assert(offsets.every(d=>d<0))
  for(const key of ['Escape','F10']){
    if(key==='Escape' && game==='yuri')await read('document.exitPointerLock()')
    else for(const type of ['keyDown','keyUp'])await call('Input.dispatchKeyEvent',{type,key,code:key,windowsVirtualKeyCode:key==='Escape'?27:121})
    await wait('!document.pointerLockElement')
    if(key==='Escape'){
      await wait("getComputedStyle(document.querySelector('main canvas')).cursor==='default'")
      await wait("document.querySelector('main div').dataset.event==='dialog:181'")
      if(quit){
        const delay=ms=>new Promise(resolve=>setTimeout(resolve,ms))
        async function press(dialog,x,y){
          await wait("document.querySelector('main div')?.dataset.event==='dialog:"+dialog+"'")
          await delay(1000)
          const pos=await read(`(()=>{
            const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
            return {x:r.left+${x}*r.width/c.width,y:r.top+${y}*r.height/c.height}
          })()`)
          for(const type of ['mouseMoved','mousePressed','mouseReleased']){
            await call('Input.dispatchMouseEvent',{type,...pos,button:type==='mouseMoved'?'none':'left',clickCount:1,buttons:type==='mousePressed'?1:0})
            await delay(130)
          }
        }
        const campaign=quit==='campaign'
        const save=campaign && game!=='mental-omega'
        if(save){
          await press(181,715,289) // Save Game
          await press(692,715,239)
          const tick=await read('currentTick()')
          await press(206,549,433) // OK
          await wait('!!document.pointerLockElement && currentTick()>'+tick)
          await read('document.exitPointerLock()')
        }
        await press(181,715,339) // Abort Mission
        const paused=await read('currentTick()')
        await press(182,715,514) // Resume Mission cancels the exit
        await wait('!!document.pointerLockElement && currentTick()>'+paused)
        await read('document.exitPointerLock()')
        await press(181,715,339)
        await press(182,715,239) // Quit
        await wait("!document.querySelector('main canvas') && !document.pointerLockElement && !document.body.classList.contains('playing')")
        if(campaign){
          assert.equal(await read("document.querySelector('.missions[open] [name=mission]').value"),game==='mental-omega'?'AREDDAWN':game==='ra2'?'all02s.map':'all02umd.map')
          assert.equal(await read("document.querySelector('.missions[open] [name=difficulty]').value"),'0')
          if(save){
            await read("document.querySelector('.missions[open] .saved-games').click()")
            await wait("!!document.querySelector('.save-list [role=option]')")
          }
        }else assert.equal(await read(`document.querySelector('.match[open] .rules [step="500"]').value`),'8500')
        console.log(game,quit,'Cancel, resume and quit passed',{save})
        return
      }
      const resume=await read(`(()=>{
        const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
        return {x:r.right-85*r.width/c.width,y:r.bottom-87*r.height/c.height}
      })()`)
      const before=await read('currentTick()')
      await new Promise(resolve=>setTimeout(resolve,1100))
      assert.equal(await read('currentTick()'),before)
      for(const type of ['mouseMoved','mousePressed','mouseReleased']){
        await call('Input.dispatchMouseEvent',{type,...resume,button:type==='mouseMoved'?'none':'left',clickCount:1,buttons:type==='mousePressed'?1:0})
        await new Promise(resolve=>setTimeout(resolve,130))
      }
      const paused=await read('currentTick()')
      await wait('!!document.pointerLockElement')
      await wait('currentTick()>'+paused)
    }else await wait("document.querySelector('#settings').open")
  }
  console.log(game||'skirmish','Battle click, Esc, relock and F10 passed')
})
