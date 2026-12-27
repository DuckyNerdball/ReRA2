// Start tools/serve-aot.py separately. The temporary browser never uses a personal profile.
import assert from 'node:assert/strict'
import {paintDiff} from './paint-diff.mjs'
import {mkdtemp,rm,readFile,writeFile} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {spawn,execFileSync} from 'node:child_process'
import {setTimeout as delay} from 'node:timers/promises'

const [profile='yuri',port='8921',resolution=profile==='ra2'?'1024x768':'800x600']=process.argv.slice(2)
assert(['ra2','yuri'].includes(profile) && /^\d+$/.test(port))
const mission=process.env.MISSION
const resume=process.env.OFFLINE_RESUME==='1'
const folder=process.env.DOWNLOAD_TEST_FOLDER
const foreground=process.env.FOREGROUND==='1'
const redraw=process.env.REDRAW==='1'
const url='http://127.0.0.1:'+port+'/'+(mission || process.env.SKIRMISH==='1'?(redraw?'#redraw':'#measure'):'')
const dir=process.env.OFFLINE_TEST_DIR ?? await mkdtemp(join(tmpdir(),'aot-'))
const bootOffline=process.env.OFFLINE_TEST_DIR && process.env.INSTALL_ONLY!=='1'
const browser=spawn(process.env.CHROME ?? '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
  [...(foreground?['--window-position=0,0']:['--headless=new']),'--no-first-run','--disable-background-networking','--remote-debugging-port=0',
   ...(folder?['--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1']:[]),
   foreground?'--window-size=1200,960':'--window-size=1200,1100','--user-data-dir='+dir,bootOffline?'about:blank':url],{stdio:'ignore'})
const exited=new Promise(resolve=>browser.once('close',resolve))
async function until(test,seconds=30) {
  for (let i=0;i<seconds*2;i++) {
    const result=await test()
    if (result) return result
    await delay(500)
  }
  throw Error('timeout '+test)
}
try {
  const endpoint=await until(async()=>{
    const info=await readFile(join(dir,'DevToolsActivePort'),'utf8').catch(()=>null)
    if (!info) return
    const list=await (await fetch('http://127.0.0.1:'+info.split('\n')[0]+'/json')).json()
    return list.find(p=>bootOffline && p.type==='page' || p.url===url.split('#')[0] || p.url===url || process.env.OFFLINE_TEST_DIR && p.type==='page' && p.url.startsWith(url.split('#')[0]+'offline/'))?.webSocketDebuggerUrl
  })
  const socket=new WebSocket(endpoint)
  await new Promise((resolve,reject)=>{socket.onopen=resolve;socket.onerror=reject})
  let id=0
  function call(method,params) {
    return new Promise((resolve,reject)=>{
      socket.onmessage=e=>{
        const data=JSON.parse(e.data)
        if (data.id!==id) return
        if (data.error) reject(Error(data.error.message))
        else resolve(data.result)
      }
      socket.onclose=()=>reject(Error('Chrome closed'))
      socket.send(JSON.stringify({id:++id,method,params}))
    })
  }
  async function evaluate(expression) {
    const value=await call('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true})
    if (value.exceptionDetails) throw Error(value.result.description)
    return value.result.value
  }
  async function click([x,y]) {
    for (const type of ['mouseMoved','mousePressed','mouseReleased'])
      await call('Input.dispatchMouseEvent',{type,x,y,button:'left',clickCount:1})
  }
  assert(['800x600','1024x768','1280x720','1920x1080'].includes(resolution))
  if(bootOffline) {
    const navigation=await call('Page.navigate',{url})
    if(navigation.errorText) throw Error(navigation.errorText)
  }
  // With COOP the initial tab can switch renderer after CDP has attached.
  // Retry only this read-only probe, never game actions.
  if(process.env.ARMY_ISOLATED==='1'){
    await until(async()=>{
      try { return await evaluate('location.origin==='+JSON.stringify(new URL(url).origin)+' && crossOriginIsolated') }
      catch(e){
        if(!/Cannot find default execution context|Execution context was destroyed/.test(e.message))throw e
        return false
      }
    })
  }
  if(process.env.OFFLINE_TEST_DIR) {
    await until(()=>evaluate("document.querySelector('#options')?.onclick!=null"),10).catch(async e=>{
      console.log(await evaluate("[location.href,document.body.innerText.slice(0,300),performance.getEntriesByType('resource').map(r=>[r.name.split('/').at(-1),r.responseStatus]).filter(r=>r[1]!==200)]"))
      throw e
    })
    if(process.env.INSTALL_ONLY==='1') {
      await evaluate(`document.querySelector('nav > button[data-game="${profile}"]').click()`)
      await evaluate(`(async()=>{
        const {offlineControl}=await import('./offline.mjs')
        const {browserStore}=await import('./files.mjs')
        const index=await (await fetch('./versions.json')).json()
        await offlineControl(document.querySelector('section:not([hidden]) .panel'),'${profile}',index['${profile}'],await browserStore(),'en')
      })()`)
      const old=await evaluate("document.querySelector('section:not([hidden]) .offline a')?.href")
      await evaluate("document.querySelector('section:not([hidden]) .offline button').click()")
      let previous
      await until(async()=>{
        const [ready,label]=await evaluate(`(()=>{
          const row=document.querySelector('section:not([hidden]) .offline')
          return [row?.querySelector('a')?.href,row?.querySelector('span').textContent]
        })()`)
        if(label && label!==previous) {
          if(process.env.BROKEN_UPDATE && label.startsWith('Checksum mismatch')) {
            assert(old && ready===old)
            return true
          }
          if(!/^(Preparing|[0-9]+%)/.test(label)) throw Error(label)
          if(parseInt(label)%10===0) console.log(label)
          previous=label
        }
        if(ready && old!==ready) {
          assert(!process.env.BROKEN_UPDATE)
          if(old) assert.equal(await evaluate("document.querySelector('section:not([hidden]) .offline a:nth-of-type(2)')?.href"),old)
          return true
        }
      },300)
      console.log(process.env.BROKEN_UPDATE?'Corrupt update rejected':'Offline installation complete')
      await call('Browser.close').catch(()=>{})
      await exited
    } else {
      assert(await evaluate("location.pathname.startsWith('/offline/"+profile+"/') && !!navigator.serviceWorker.controller"))
      console.log('Offline restart',await evaluate('location.pathname'))
      if(process.env.EXPECT_SNAPSHOT) {
        assert.equal(await evaluate('location.pathname'),'/offline/'+profile+'/'+process.env.EXPECT_SNAPSHOT+'/')
        const saves=await evaluate(`(async()=>{
          const {browserStore}=await import('./files.mjs')
          const {Saves}=await import('./saves.mjs')
          const version=(await (await fetch('./versions.json')).json())['${profile}']
          const library=new Saves(await browserStore(),'${profile}',version)
          return (await library.list()).filter(row=>!row.error).map(row=>row.name)
        })()`)
        if(process.env.EXPECT_EMPTY_SAVES==='1')assert.deepEqual(saves,[])
        else assert(saves.includes(mission.replace('.map','.sav')),JSON.stringify(saves))
        console.log('Verified guest save',saves)
      }
      if(process.env.TEST_SWITCH==='1') {
        for(const id of [profile==='ra2'?'yuri':'ra2',profile]) {
          await evaluate(`document.querySelector('nav > button[data-game="${id}"]').click()`)
          await until(async()=>{
            try {return await evaluate(`location.pathname.startsWith('/offline/${id}/') && !!document.querySelector('#options')?.onclick`)}
            catch{return false}
          })
        }
        await evaluate("location.hash='measure'")
        console.log('Offline switch OK')
      }
    }
  }
  if(process.env.INSTALL_ONLY!=='1') {
  if(process.env.LANGUAGE) {
    const language=process.env.LANGUAGE
    assert(['en','zh-CN'].includes(language))
    await until(()=>evaluate("document.querySelector('#options')?.onclick!=null"))
    await evaluate(`document.querySelector('#options').click()
      document.querySelector('[data-lang="${language}"]').click()
      document.querySelector('form').requestSubmit()`)
    await until(()=>evaluate(`!document.querySelector('dialog').open && document.documentElement.lang==='${language}'`))
    await evaluate('window.beforeReload=true')
    await call('Page.reload',{ignoreCache:true})
    await until(async()=>{
      try { return await evaluate(`!window.beforeReload && document.querySelector('#options')?.onclick && document.documentElement.lang==='${language}'`) }
      catch { return false }
    })
  }
  if (resolution!=='800x600' || process.env.SPEED) {
    const speed=Number(process.env.SPEED??4)
    assert(Number.isInteger(speed)&&speed>=0&&speed<=6)
    await until(()=>evaluate("document.querySelector('#options')?.onclick!=null"))
    await evaluate(`document.querySelector('#options').click()
      document.querySelector('form').resolution.value='${resolution}'
      if (${!!process.env.SPEED}) {
        const input=document.querySelector('form').speed
        input.value='${speed}'
        input.dispatchEvent(new Event('input'))
      }
      document.querySelector('form').requestSubmit()`)
    await until(()=>evaluate("!document.querySelector('dialog').open"))
  }
  async function verifyModules() {
    if(process.env.NO_CAMPAIGN_MEDIA==='1'){
      const csv=await readFile(new URL('../docs/plan/assets.csv',import.meta.url),'utf8')
      const inventory=csv.trim().split('\n').map(line=>line.trim().split(','))
        .filter(cols=>cols.at(-1)==='video').map(cols=>cols[3])
      assert.equal(inventory.length,3)
      const paths=await evaluate("performance.getEntriesByType('resource').map(e=>new URL(e.name).pathname)")
      assert(paths.some(path=>path.startsWith('/objects/sha256/')))
      assert.deepEqual(paths.filter(path=>path.startsWith('/campaign-media/') ||
        path.startsWith('/all01t-') || inventory.includes(path.split('/').at(-1))),[])
      console.log('NO_CAMPAIGN_MEDIA',profile,mission,paths.length)
    }
    if(process.env.CHECK_MODULES!=='1')return
    const requests=await evaluate("performance.getEntriesByType('resource').map(e=>new URL(e.name).pathname)")
    assert.deepEqual(requests.filter(path=>/\/(?:pe|server|omega\/data)\.bin$/i.test(path)),[])
    const modules=requests.filter(p=>p.endsWith('.wasm'))
    const paths=[...new Set(modules)].sort()
    const main=paths.find(path=>path.endsWith('/'+profile+'.wasm'))
    assert(main,'missing main Wasm: '+paths)
    assert.deepEqual(paths,[main,main.slice(0,main.lastIndexOf('/'))+'/launcher/debug.wasm'].sort())
    if(folder) {
      const unexpected=await evaluate(`performance.getEntriesByType('resource').map(e=>new URL(e.name))
        .filter(u=>u.protocol!=='blob:' && (u.origin!==location.origin || u.pathname.startsWith('/objects/') || u.pathname.startsWith('/online/'))).map(u=>u.href)`)
      assert.deepEqual(unexpected,[])
    }
    console.log('Verified modules',profile,'main and launcher')
  }
  async function openGame() {
    if(process.env.CHECK_MODULES==='1'||process.env.NO_CAMPAIGN_MEDIA==='1')await evaluate('performance.setResourceTimingBufferSize(10000)')
    const card='nav > button[data-game="'+profile+'"]'
    await click(await until(()=>evaluate(`(()=>{
      const r=document.querySelector('${card}')?.getBoundingClientRect()
      return r?.width && [r.left+r.width/2,r.top+r.height/2]
    })()`)))
    if(folder) {
      assert(await evaluate(`(()=>{
        const panel=document.querySelector('section:not([hidden])')
        return panel.querySelector('.skirmish').disabled && !!panel.querySelector('.pick') &&
          !!panel.querySelector('.multiplayer') && !panel.querySelector('.lan,.online,.offline,.missing')
      })()`))
      // Headless Chrome cannot approve a native directory picker. Exercise
      // the real FileList fallback, supplying a directory through CDP.
      await evaluate(`window.showDirectoryPicker=undefined
        HTMLInputElement.prototype.click=function(){
          if(!this.webkitdirectory) throw Error('expected folder')
          window.testFolder=this
        }
        document.querySelector('section:not([hidden]) .pick').click()`)
      const {result}=await call('Runtime.evaluate',{expression:'window.testFolder'})
      assert(result.objectId,'missing folder chooser')
      await call('DOM.setFileInputFiles',{objectId:result.objectId,files:[folder]})
      await until(()=>evaluate("document.querySelector('section:not([hidden]) .skirmish')?.disabled===false"),10)
      await evaluate('delete HTMLInputElement.prototype.click; delete window.testFolder')
    }
  }
  async function roundTrip() {
    await openGame()
    const start=Date.now()
    await evaluate(`import('./home.mjs').then(m=>{m.launchOriginal('${profile}')})`)
    for (const [dialog,x,y] of [[226,718,222],[256,718,305],[258,720,556],[256,720,556],[226]]) {
      await until(async()=>{
        const [event,error]=await evaluate(`[document.querySelector('main div')?.dataset.event,
          document.querySelector('main p')?.textContent || document.querySelector('[role=status]').textContent]`)
        if (error && !error.startsWith('正在加载') && !error.startsWith('Loading ')) throw Error(error)
        return event==='dialog:'+dialog
      },180)
      await delay(6500)
      const [w,h,colors,point]=await evaluate(`(()=>{
        const c=document.querySelector('canvas'),r=c.getBoundingClientRect()
        const pixels=c.getContext('2d').getImageData(0,0,c.width,c.height)
        return [c.width,c.height,new Set(new Uint32Array(pixels.data.buffer)).size,
          [r.left+(${x??0}+(c.width-800)/2)*r.width/c.width,r.top+(${y??0}+(c.height-600)/2)*r.height/c.height]]
      })()`)
      if(process.env.MENU_CAPTURE && dialog===226 && x) {
        const url=await evaluate("document.querySelector('canvas').toDataURL()")
        await writeFile(process.env.MENU_CAPTURE,Buffer.from(url.split(',')[1],'base64'))
      }
      console.log({profile,dialog,w,h,colors})
      assert(w+"x"+h===resolution && colors>1)
      if(x) await click(point)
    }
    console.log('roundTripMs',Date.now()-start)
  }
  async function campaign(load=resume) {
    await openGame()
    await evaluate("document.querySelector('section:not([hidden]) .campaign').click()")
    await until(()=>evaluate("!!document.querySelector('section label select')"))
    if (foreground) {
      await call('Page.bringToFront')
      if (process.platform==='darwin' && !await evaluate('document.hasFocus()')) {
        // Activate only the child test process, never the user's browser.
        execFileSync('osascript',['-l','JavaScript','-e',
          `ObjC.import("AppKit"); $.NSRunningApplication.runningApplicationWithProcessIdentifier(${browser.pid}).activateWithOptions(2)`])
      }
      await until(()=>evaluate('!document.hidden && document.hasFocus()'),10)
    }
    // An unattended Mac can suspend hidden tabs even in headless Chrome.
    // Never emulate focus for foreground display measurements.
    if (process.env.ARMY_SAVE && !foreground) {
      await call('Emulation.setFocusEmulationEnabled',{enabled:true})
      await until(()=>evaluate('!document.hidden'),10)
      console.log('ARMY headless simulation, focus emulated')
    }
    const duration=Number(process.env.SAMPLE_MS??0)
    assert(Number.isSafeInteger(duration) && duration>=0 && duration<=240000)
    const exact=Boolean(duration && process.env.PIXEL_RAF==='1')
    const profiling=duration && process.env.PROFILE==='1'
    if(profiling) await call('Profiler.enable')
    await evaluate(`window.framesSeen=[]
      window.paintSamples=[]
      window.focusLost=false
      for(const evt of ['blur','visibilitychange']) window.addEventListener(evt,()=>{
        if(framesSeen.length && (!document.hasFocus() || document.hidden)) window.focusLost=true
      })
      const diff=${exact} && (${paintDiff})()
      if(diff){
        const proto=CanvasRenderingContext2D.prototype,put=proto.putImageData
        proto.putImageData=function(...args){
          const result=put.apply(this,args)
          if(this.canvas.tabIndex===0 && this.canvas.isConnected && args.length===7){
            const [image,,,x,y,w,h]=args
            diff.update(image,x,y,w,h)
          }
          return result
        }
      }
      function observePaint(t) {
        if(framesSeen.length) paintSamples.push([framesSeen.length,t,diff && diff.sample()])
        requestAnimationFrame(observePaint)
      }
      if(${duration}) requestAnimationFrame(observePaint)
      document.addEventListener('primary-update',e=>{
        const {tick}=e.detail
        if(tick>0 && tick<100000) framesSeen.push([tick,performance.now(),e.detail])
      })`)
    const point=await until(()=>evaluate(`(()=>{
      const card=document.querySelectorAll('section')[${profile==='yuri'?1:0}]
      const select=card?.querySelector('label select')
      if(!select)return
      select.value=${JSON.stringify(mission)}
      if(!select.value)throw Error('unverified mission')
      const button=select.closest('.missions').querySelector('${load?'.launch + button':'.launch'}')
      button.scrollIntoView()
      const r=button.getBoundingClientRect()
      return [r.left+r.width/2,r.top+r.height/2]
    })()`))
    await evaluate(`window.loadTimes={}
      document.addEventListener('click',()=>loadTimes.click=performance.now(),{once:true,capture:true})
      const node=document.querySelector('main')
      const observer=new MutationObserver(records=>{
        for(const {target} of records) {
          const event=target.dataset?.event
          if(event && !(event in loadTimes)) loadTimes[event]=performance.now()
        }
      })
      observer.observe(node,{attributes:true,attributeFilter:['data-event'],subtree:true})
      document.addEventListener('primary-update',e=>{
        if(e.detail.tick>0 && e.detail.tick<100000 && !loadTimes.field) {
          loadTimes.field=performance.now()
          observer.disconnect()
        }
      })`)
    await click(point)
    if(load){
      await until(()=>evaluate("document.querySelector('.save-console[open] .rail-actions button')?.disabled===false"),10)
      await evaluate("document.querySelector('.save-console[open] .rail-actions button').click()")
    }
    if(load)await until(async()=>{
      const [playing,error]=await evaluate("[document.body.classList.contains('playing'),document.querySelector('.missions[open] [role=status]')?.textContent]")
      if(!playing && error)throw Error(error)
      return playing
    },10)
    if(!await evaluate("document.body.classList.contains('playing')")) {
      const hit=await evaluate('document.elementFromPoint('+point.join(',')+')?.outerHTML.slice(0,160)')
      throw Error('Campaign click missed '+point.join(',')+' '+hit)
    }
    if(process.env.ARMY_SAVE){
      const cpuOutput=process.env.ARMY_CPU_OUT
      let seen=0,sampling=false
      if(cpuOutput){
        await call('Profiler.enable')
        await call('Profiler.setSamplingInterval',{interval:2000})
      }
      const result=await until(async()=>{
        const [error,lines,done]=await evaluate(`[window.army?.error || document.querySelector('main p')?.textContent ||
          (!document.body.classList.contains('playing') && document.querySelector('[role=status]')?.textContent),
          window.army?.lines.slice(${seen})??[],window.army?.done]`)
        if(error && !error.startsWith('Loading '))throw Error(error)
        for(const line of lines){console.log(...line);seen++}
        if(cpuOutput && !sampling && lines.some(line=>line[0]==='DRAIN')){
          assert(!done,'movement finished before CPU sampling')
          await call('Profiler.start')
          sampling=true
        }
        if(done)return evaluate('({timings:army.timings,focusLost})')
      },1800)
      if(foreground)assert(!result.focusLost)
      if(cpuOutput){
        assert(sampling,'missing order drain during CPU sampling')
        const {profile:{nodes,startTime,endTime}}=await call('Profiler.stop')
        const hits=new Map()
        for(const {hitCount,callFrame:{url,functionName}} of nodes){
          if(!hitCount)continue
          const key=(url.startsWith('wasm:')||url.endsWith('.wasm')?'wasm ':'host ')+(functionName||'(anonymous)')
          hits.set(key,(hits.get(key)??0)+hitCount)
        }
        const counts=[...hits].sort((a,b)=>b[1]-a[1])
        await writeFile(cpuOutput,JSON.stringify({durationMs:(endTime-startTime)/1000,counts})+'\n',{flag:'wx'})
        console.log('CPU',JSON.stringify(counts.slice(0,12)))
        assert(counts.some(([name])=>name.startsWith('wasm ')),'no Wasm CPU samples')
      }
      if(process.env.ARMY_PROFILE_OUT)await writeFile(process.env.ARMY_PROFILE_OUT,await evaluate('JSON.stringify(army.phases)'),{flag:'wx'})
      console.log('ARMY',JSON.stringify(result))
      return
    }
    let previous,start,dragTick,positioned
    const frames=await until(async()=>{
      if(process.env.EXPECT_EMPTY_SAVES==='1')
        await evaluate("document.querySelector('video[data-clip=briefing]')?.click()")
      const [event,error,samples]=await evaluate(`[document.querySelector('main div')?.dataset.event,
        document.querySelector('main p')?.textContent || document.querySelector('[role=status]').textContent,framesSeen]`)
      if(error && !error.startsWith('正在加载') && !error.startsWith('Loading ')) throw Error(error)
      if(foreground && !await evaluate('!document.hidden && document.hasFocus()'))
        throw Error('Focus lost during foreground campaign benchmark')
      if(event!==previous) console.log(previous=event)
      if(!samples.length) return
      if(['1','save'].includes(process.env.SIDEBAR_CURSOR)) {
        const saveMenu=process.env.SIDEBAR_CURSOR==='save'
        // Fixture: MISSION=all02s.map SIDEBAR_CURSOR=1, RA2 1024x768.
        if(samples.at(-1)[0]<100)return
        const [x,y,w,h,W,H]=await evaluate(`(()=>{
          const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
          return [r.left,r.top,r.width,r.height,c.width,c.height]
        })()`)
        const state=()=>evaluate(`(()=>{
          const a=document.querySelector('.dialog-cursor'),r=a.getBoundingClientRect()
          return [!!document.pointerLockElement,r.width>0,r.left,r.top]
        })()`)
        async function click(px,py) {
          for(const [type,buttons] of [['mouseMoved',0],['mousePressed',1],['mouseReleased',0]]){
            await call('Input.dispatchMouseEvent',{type,x:px,y:py,button:buttons || type==='mouseReleased'?'left':'none',buttons,clickCount:1})
            await delay(130)
          }
        }
        const bx=x+w-(saveMenu?48:100)*w/W,by=y+29*h/H
        // Headless Chrome rejects pointer lock. Emulate only the browser lock
        // transition, leaving the native menu and all input handlers intact.
        await evaluate(`(()=>{
          const c=document.querySelector('main canvas')
          c.requestPointerLock=()=>{
            Object.defineProperty(document,'pointerLockElement',{configurable:true,value:c})
            document.dispatchEvent(new Event('pointerlockchange'))
          }
          document.exitPointerLock=()=>{
            delete document.pointerLockElement
            document.dispatchEvent(new Event('pointerlockchange'))
          }
        })()`)
        await click(bx,by)
        await delay(800)
        if(!(await state())[1])await click(bx,by)
        await until(async()=>(await state())[1],6)
        const [lock,visible,cx,cy]=await state()
        assert(lock && visible)
        assert(Math.abs(cx-bx)<4 && Math.abs(cy-by)<4)
        const rx=x+w-85*w/W,ry=y+h-54*h/H
        if(saveMenu){
          const event=()=>evaluate("document.querySelector('main div').dataset.event")
          assert.equal(await event(),'dialog:181')
          await click(rx,y+277*h/H)
          await until(async()=>await event()==='dialog:692',6)
          await delay(800)
          assert((await state())[1])
          await click(rx,ry) // Back, then Resume in the reactivated parent.
          await delay(800)
          assert((await state())[1])
        }
        await call('Input.dispatchMouseEvent',{type:'mouseMoved',x:rx,y:ry,button:'none',buttons:0})
        await delay(150)
        const [,,mx,my]=await state()
        assert(Math.abs(mx-rx)<4 && Math.abs(my-ry)<4)
        await click(rx,ry)
        await delay(800)
        await until(async()=>(await state())[1]===false,5)
        assert((await state())[0])
        const tick=await evaluate('framesSeen.at(-1)[0]')
        await until(()=>evaluate('framesSeen.at(-1)[0]>'+tick),5)
        console.log(saveMenu?'Save Game, Back and Resume OK':'Briefing cursor and Resume OK')
        return samples
      }
      if(process.env.RIGHT_DRAG==='1') {
        const [tick,,stats]=samples.at(-1)
        if(!positioned) {
          positioned=true
          await call('Input.dispatchMouseEvent',{type:'mouseMoved',x:550,y:500,button:'none',buttons:0})
        }
        if(tick<540)return
        if(tick>2200)throw Error("Right-drag scenario timed out")
        if(dragTick===undefined) {
          const [x,y,w,h,cursor]=await evaluate(`(()=>{
            const c=document.querySelector('main canvas'),r=c.getBoundingClientRect()
            return [r.x,r.y,r.width,r.height,getComputedStyle(c).cursor]
          })()`)
          assert.equal(cursor,'none')
          async function mouse(type,button,buttons,dx,dy) {
            await call('Input.dispatchMouseEvent',{type,x:x+w*dx,y:y+h*dy,button,buttons,clickCount:1})
            await delay(95)
          }
          await mouse('mouseMoved','none',0,.08,.12)
          await mouse('mousePressed','left',1,.08,.12)
          await mouse('mouseMoved','left',1,.75,.84)
          await mouse('mouseReleased','left',0,.75,.84)
          if(process.env.SHOT) {
            const png=await evaluate("document.querySelector('main canvas').toDataURL()")
            await writeFile(process.env.SHOT,Buffer.from(png.split(',')[1],'base64'))
          }
          await mouse('mouseMoved','none',0,.4,.5)
          await mouse('mousePressed','right',2,.4,.5)
          await mouse('mouseMoved','right',2,.401,.501)
          await mouse('mouseMoved','right',2,.49,.57)
          await mouse('mouseReleased','right',0,.49,.57)
          dragTick=await evaluate('framesSeen.at(-1)[0]')
          return
        }
        if(tick<dragTick+60)return
        assert(stats.dragMetrics>0,'guest did not query drag metrics')
        console.log('RIGHT_DRAG',dragTick,tick,stats.dragMetrics)
      }
      if(process.env.BOX_SELECT==='1' && start===undefined) {
        const tick=samples.at(-1)[0]
        if (tick<950) return
        if (dragTick===undefined) {
          const [x,y,w,h]=await evaluate(`(()=>{
            const canvas=document.querySelector('canvas')
            canvas.scrollIntoView({block:'center'})
            const r=canvas.getBoundingClientRect()
            return [r.left,r.top,r.width,r.height]
          })()`)
          async function mouse(type,dx,dy,buttons){
            await call('Input.dispatchMouseEvent',{type,x:x+dx*w,y:y+dy*h,button:'left',buttons,clickCount:1})
          }
          if (process.env.SHOT) {
            const png=await evaluate("document.querySelector('canvas').toDataURL()")
            await writeFile(process.env.SHOT,Buffer.from(png.split(',')[1],'base64'))
          }
          await mouse('mouseMoved',.06,.73,0)
          await mouse('mousePressed',.06,.73,1)
          for(let i=1;i<=6;i++) {
            await mouse('mouseMoved',.06+.09*i/6,.73+.13*i/6,1)
            await delay(40)
          }
          await mouse('mouseReleased',.15,.86,0)
          await delay(350)
          await mouse('mouseMoved',.04,.14,0)
          await mouse('mousePressed',.04,.14,1)
          for(let i=1;i<=10;i++) {
            await mouse('mouseMoved',.04+.82*i/10,.14+.75*i/10,1)
            await delay(40)
          }
          await mouse('mouseReleased',.86,.89,0)
          dragTick=await evaluate('framesSeen.at(-1)[0]')
          return
        }
        if (tick<dragTick+60) return
        console.log('BOX_SELECT',dragTick,tick)
      }
      if(duration && start===undefined) {
        if(process.env.EDGE_PAN==='1'){
          assert(exact,'EDGE_PAN requires PIXEL_RAF=1')
          await evaluate(`(()=>{
            const canvas=document.querySelector('main canvas')
            let bottom=true
            function move(){
              const r=canvas.getBoundingClientRect()
              canvas.dispatchEvent(new PointerEvent('pointermove',{pointerType:'mouse',
                clientX:r.left+r.width/2,clientY:bottom?r.bottom-.1:r.top+.1}))
              bottom=!bottom
            }
            move()
            window.panTimer=setInterval(move,800)
          })()`)
        }
        if(process.env.FIELD_PROFILE==='1') await evaluate('window.fieldProfile={slices:{},imports:{}}')
        if(profiling) await call('Profiler.start')
        start=samples.length
      }
      if(duration && (!samples[start] || samples.at(-1)[1]-samples[start][1]<duration)) return
      if(samples.at(-1)[0]>=samples[0][0]+10) return samples.slice(start)
    },360)
    if (redraw) {
      if(process.env.BLOCKS==='1'){
        const counts=await evaluate('[...window.drawSamples].sort((a,b)=>b[1]-a[1])')
        console.log('DRAW_SAMPLES',JSON.stringify({total:counts.reduce((s,c)=>s+c[1],0),
          top:counts.slice(0,32).map(([pc,count])=>[pc.toString(16),count])}))
      }
      const stats=await evaluate('window.redrawStats')
      console.log('REDRAW',JSON.stringify(stats))
      if(stats.large!==undefined)assert.equal(stats.returns,stats.large+stats.smallOnly+stats.unchanged)
      if(process.env.AUDIT==='1'){
        assert.equal(stats.audited,stats.returns)
        assert.deepEqual(stats.mutations,{nextObject:0,random:0,objects:0})
      }
      assert(stats.returns>0 && stats.calls-stats.returns<=1 && stats.tickChanges===0)
    }
    await verifyModules()
    if(process.env.EXPECT_MODULE){
      const modules=await evaluate("performance.getEntriesByType('resource').map(e=>new URL(e.name).pathname.split('/').at(-1))")
      assert(modules.includes(process.env.EXPECT_MODULE),'expected campaign module was not requested')
    }
    if(process.env.LOAD_PROFILE==='1')console.log('STARTUP',JSON.stringify(await evaluate(`(()=>{
      const top=o=>Object.entries(o).sort((a,b)=>b[1]-a[1]).slice(0,12)
      const {slices,imports}=window.loadProfile
      return {first:framesSeen[0][2],slices:top(slices),imports:top(imports),
        total:Object.values(slices).reduce((a,b)=>a+b,0)}
    })()`)))
    if(process.env.FIELD_PROFILE==='1') console.log('FIELD',JSON.stringify(await evaluate(`(()=>{
      const {slices,imports}=window.fieldProfile
      const top=o=>Object.entries(o).sort((a,b)=>b[1]-a[1]).slice(0,24)
      return {slices:top(slices),imports:top(imports),total:Object.values(slices).reduce((a,b)=>a+b,0)}
    })()`)))
    const times=await evaluate('loadTimes')
    const field=times.field
    const chosen=Object.entries(times).find(([key])=>key.startsWith('battle:'))?.[1]
    if(!load) assert(!times['dialog:226'] && !times['dialog:256'] && !times['dialog:148'])
    console.log('LOAD',JSON.stringify({profile,mission,clickToField:field-times.click,
      apiToField:chosen?field-chosen:undefined}))
    if(profiling) {
      const {profile:{nodes}}=await call('Profiler.stop')
      const costs=new Map()
      for(const {hitCount,callFrame:{url,functionName}} of nodes) {
        const label=url.startsWith('wasm:')?'Wasm':(url.split('/').pop()||'')+' '+functionName
        costs.set(label,(costs.get(label)??0)+hitCount)
      }
      console.log('Samples',JSON.stringify([...costs].sort((a,b)=>b[1]-a[1]).slice(0,12)))
      console.log('Wasm samples', JSON.stringify(nodes.filter(n=>n.callFrame.url.startsWith('wasm:')).sort((a,b)=>b.hitCount-a.hitCount).slice(0,10).map(n=>[n.callFrame.functionName,n.hitCount])))
    }
    const elapsed=frames.at(-1)[1]-frames[0][1]
    if(duration) {
      const gaps=frames.slice(1).map(([,t],i)=>t-frames[i][1]).sort((a,b)=>a-b)
      const paints=await evaluate('paintSamples')
      const visible=await evaluate('[!document.hidden && document.hasFocus() && !window.focusLost,screen.width,screen.height,devicePixelRatio]')
      if(foreground) assert(visible[0],'lost foreground focus, discard timing')
      const sampled=paints.filter(([i,t])=>i>start && t>=frames[0][1] && t<=frames.at(-1)[1])
      if(exact){
        const counts=sampled.slice(1).map(row=>row[2])
        assert(counts.some(n=>n>0),'No distinct primary pixels at rAF')
        if(process.env.EDGE_PAN==='1'){
          const pixels=await evaluate(`(()=>{
            clearInterval(window.panTimer)
            const c=document.querySelector('main canvas')
            return c.width*c.height
          })()`)
          const large=counts.filter(n=>n>pixels/4).length
          console.log('EDGE_PAN',JSON.stringify({pixels,large,largePerSecond:large*1000/elapsed}))
          assert(large>1,'No sustained large changes during edge pan')
        }
        const distinct=counts.filter(n=>n>0).length
        const reverted=sampled.slice(1).filter(([i,,n],j)=>i!==sampled[j][0] && n===0).length
        console.log('PIXEL_RAF',JSON.stringify({distinct,reverted,elapsed,
          distinctPerSecond:distinct*1000/elapsed,over4096PerSecond:counts.filter(n=>n>4096).length*1000/elapsed}))
      }
      const changes=new Set(sampled.map(([i])=>i))
      const intervals=sampled.slice(1).map(([,t],i)=>t-sampled[i][1]).sort((a,b)=>a-b)
      const median=intervals[Math.floor(intervals.length/2)]
      const rafHz=median?1000/median:null
      const delta=key=>frames.at(-1)[2][key]-frames[0][2][key]
      const ticks=frames.at(-1)[0]-frames[0][0]
      if(frames[0][2].counts){
        const counts=frames.map(f=>f[2].counts)
        console.log('OBJECTS',JSON.stringify({first:counts[0],last:counts.at(-1),
          peakTotal:Math.max(...counts.map(c=>c.reduce((a,b)=>a+b,0)))}))
      }
      const largeAtRaf=new Set(sampled.map(([i])=>frames[i-start-1]?.[2].largeUpdates).filter(n=>n!==undefined))
      if(process.env.EXPECT_SIMD==='1')assert(delta('simdPresents')>0,'SIMD display not active')
      console.log('COST',JSON.stringify({elapsed,simdPresents:delta('simdPresents'),wasmMs:delta('wasmMs'),rgbMs:delta('rgbMs'),
        paintMs:delta('paintMs'),yieldMs:delta('yieldMs'),largeUpdates:delta('largeUpdates'),
        largeChangesAtRafPerSecond:Math.max(0,largeAtRaf.size-1)*1000/elapsed}))
      if (elapsed>=10000) {
        const windows=[]
        let origin=frames[0]
        for (const frame of frames) {
          const ms=frame[1]-origin[1]
          if (ms<5000) continue
          windows.push([origin[0],frame[0],Number(((frame[0]-origin[0])*1000/ms).toFixed(2))])
          origin=frame
        }
        console.log('SIMULATION [first,last,steps/s]',JSON.stringify(windows))
      }
      console.log('TIMING',JSON.stringify({profile,mission,elapsed,changes:frames.length,foreground,visible,rafHz,rafCount:sampled.length,
        ticks,ticksPerSecond:1000*ticks/elapsed,presents:delta('presents'),
        pacerSleeps:delta('sleeps'),requestedMs:delta('requestedMs'),
        tinyUpdates:frames.slice(1).filter(([, ,d])=>d.width<=64 && d.height<=64).length,
        changedAtRafPerSecond:1000*changes.size/elapsed,
        updatesPerSecond:1000*gaps.length/elapsed,p95:gaps[Math.ceil(gaps.length*.95)-1],
        worst:gaps.at(-1),late:gaps.filter(x=>x>1000/120).length,distinctAtRaf:changes.size}))
    }
    console.log({profile,mission,first:frames[0][0],last:frames.at(-1)[0],updates:frames.length,
      elapsed,updatesPerSecond:1000*(frames.length-1)/elapsed})
  }
  if(process.env.FIRST_PAINT)await evaluate(`(()=>{
    const proto=CanvasRenderingContext2D.prototype,put=proto.putImageData
    proto.putImageData=function(...args){
      const result=put.apply(this,args)
      if(this.canvas.closest('main [data-loading]')){
        window.firstBattlePaint=this.canvas.toDataURL()
        proto.putImageData=put
      }
      return result
    }
  })()`)
  if (process.env.SKIRMISH==='1') {
    await openGame()
    await click(await evaluate(`(()=>{
      const r=document.querySelector('section:not([hidden]) .skirmish').getBoundingClientRect()
      return [r.left+r.width/2,r.top+r.height/2]
    })()`))
    await evaluate(`window.tickSeen=0
      document.addEventListener('primary-update',e=>{
        if(e.detail.tick<100000) window.tickSeen=Math.max(window.tickSeen,e.detail.tick)
      })
      const [type,map]=document.querySelectorAll('.battlefield select')
      if(type.options.length<7)throw Error('missing game types')
      if(!map.selectedOptions[0].text.includes('Urban Rush'))throw Error('map')
      if(${process.env.RANDOM_BATTLE==='1'}) {
        document.querySelector('.match .customize').click()
        document.querySelector('.random-map').click()
        const players=document.querySelector('.generator label:last-of-type select')
        players.value='8'
        players.onchange()
        document.querySelector('.generator .start-battle').click()
        if(map.value!=='-1' || !document.querySelector('.battlefield canvas'))throw Error('random map')
        for(let i=1;i<=7;i++){
          const ai=document.querySelector('.match [aria-label="AI '+i+'"]')
          ai.value='1'
          ai.onchange()
        }
        document.querySelectorAll('.match [aria-label^="Team "]').forEach((team,i)=>{
          team.value=i<4?'0':'1'
          team.onchange()
        })
        if(document.querySelectorAll('.roster .player:not(.columns):not([hidden])').length!==8)throw Error('roster')
      }
      document.querySelector('.battlefield .start-battle').click()`)
    await until(async()=>{
      const [tick,state,error]=await evaluate("[window.tickSeen,document.querySelector('main div')?.dataset.event,document.querySelector('main p')?.textContent || (!document.body.classList.contains('playing') && document.querySelector('[role=status]').textContent)]")
      if(error) throw Error(error)
      assert(!['dialog:226','dialog:256','dialog:258'].includes(state))
      return tick>=30
    },150)
    await verifyModules()
    console.log('Direct skirmish OK',await evaluate('window.tickSeen'))
  } else if (mission) await campaign()
  else await roundTrip()
  assert(await evaluate("!document.querySelector('main [data-loading]')"))
  if(process.env.FIRST_PAINT){
    const png=await evaluate('window.firstBattlePaint')
    assert(png,'No loading frame captured')
    await writeFile(process.env.FIRST_PAINT,Buffer.from(png.split(',')[1],'base64'))
  }
  const fit=await evaluate(`(()=>{
    const c=document.querySelector('canvas'),r=c.getBoundingClientRect()
    return [c.width,c.height,r.x,r.y,r.width,r.height,innerWidth,innerHeight]
  })()`)
  const [w,h,x,y,dw,dh,vw,vh]=fit
  const scale=Math.min(vw/w,vh/h)
  assert(Math.abs(dw-w*scale)<=1 && Math.abs(dh-h*scale)<=1 &&
    Math.abs(x-(vw-dw)/2)<=1 && Math.abs(y-(vh-dh)/2)<=1,JSON.stringify(fit))
  console.log('Viewport',fit.join(' '))
  if (['1','resume'].includes(process.env.REVISIT)) {
    await evaluate("window.firstVisit=true")
    await call('Page.reload',{ignoreCache:true})
    await until(async()=>{
      try { return await evaluate("!window.firstVisit && document.readyState==='complete'") }
      catch { return false }
    })
    console.log('Revisit')
    if (mission) await campaign(resume || process.env.REVISIT==='resume')
    else await roundTrip()
  }
  const openOptions=async()=>{
    for (const type of ['keyDown','keyUp']) await call('Input.dispatchKeyEvent',{type,key:'F10',code:'F10',windowsVirtualKeyCode:121})
    await until(()=>evaluate("document.querySelector('dialog').open"))
  }
  for(const enabled of (process.env.ARMY_SAVE?[]:[true,false])) {
    await openOptions()
    assert(await evaluate(`(()=>{
      const f=document.querySelector('form')
      if(+f.music.value!==${enabled?70:0}) return false
      f.music.value=${enabled?0:70}
      f.music.dispatchEvent(new Event('input'))
      f.fullscreen.checked=${enabled}
      return true
    })()`))
    await click(await evaluate(`(()=>{
      const button=document.querySelector('footer button:last-child')
      button.scrollIntoView()
      const r=button.getBoundingClientRect()
      return [r.left+r.width/2,r.top+r.height/2]
    })()`))
    await until(()=>evaluate(`!document.querySelector('dialog').open && (!!document.fullscreenElement || document.documentElement.classList.contains('window-fill'))===${enabled}`))
    if(enabled) console.log(await evaluate("document.fullscreenElement?'native fullscreen':'window fallback'"))
  }
  if(!process.env.ARMY_SAVE) console.log('F10, music preference and display mode OK')
  }
  socket.close()
} finally {
  browser.kill()
  await exited
  if(!process.env.OFFLINE_TEST_DIR) await rm(dir,{recursive:true,force:true,maxRetries:3})
}
