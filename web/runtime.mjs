import {translate} from './hotkeys.mjs'
import {mouseState,mouseMessage,mousePoint,relativePoint} from './input.mjs'
import {installCampaign,emblemMessage} from './campaign.mjs'
import {prepareEngine,keyMap} from './options.mjs'
import {surfaceUpdates,simdSurface} from './rgb565.mjs'
import {menuDecoder,campaignPlayer} from './bink.mjs'
import {bindMedia} from './media.mjs'
import {launcherWait,ra2FrameWait} from './threads.mjs'
import {startup} from './startup.mjs'
import {viewport} from './primary.mjs'

async function packageData(id,config,module,signal,engine,progress) {
  const base=new URL(config.wasm,document.baseURI)
  async function read(path,type='arrayBuffer') {
    const url=new URL(path,base)
    const response=engine && path.endsWith('.wasm') ? await engine(url,signal,progress) : await fetch(url,{signal})
    if (!response.ok) throw Error('无法读取 '+path)
    return response[type]()
  }
  async function program(prefix,launcher) {
    const [meta,code]=await Promise.all([
      read(prefix+'meta.json','json'),
      launcher?read(prefix+'debug.wasm').then(b=>WebAssembly.compile(b)):module
    ])
    if (meta.game!==id || !!meta.launcher!==launcher) throw Error('模块版本不匹配')
    if (!WebAssembly.Module.exports(code).some(e=>e.name==='initializeData'))
      throw Error('Missing static data initializer')
    return {meta,code}
  }
  const [parent,child]=await Promise.all([program('launcher/',true),program('',false)])
  return {parent,child}
}

// The splash and empty shell both paint non-black frames. Direct starts
// first request load[md].mix after the shell, then paint the actual map art.
// A few intermediate frames contain only a cursor or a short status line.
export function loadingArt(bytes,w,h,pitch) {
  let lit=0
  for(let y=8;y<h;y+=16){
    for(let x=8;x<w;x+=16){
      const offset=y*pitch+2*x
      if((bytes[offset] || bytes[offset+1]) && ++lit>=32)return true
    }
  }
  return false
}

function createCanvas(container,signal){
  const canvas=document.createElement('canvas')
  canvas.tabIndex=0
  canvas.style.cssText='display:block;margin:auto;touch-action:none;image-rendering:pixelated'
  container.append(canvas)
  signal.addEventListener('abort',()=>{
    if(document.pointerLockElement===canvas)document.exitPointerLock()
  },{once:true})
  return canvas
}

function display(container,session,signal,settings) {
  session.waitForMap=!!container.dataset.loading
  const canvas=container.querySelector('canvas') ?? createCanvas(container,signal)
  const context=canvas.getContext('2d',{alpha:false})
  let frame,update,owner,accelerated,remap=keyMap(settings.keys)
  function resize() {
    const width=container.clientWidth,height=container.clientHeight || window.innerHeight
    if (!width || !height) return
    const fit=settings.scale==='stretch'?{width,height}:viewport(width,height,canvas.width,canvas.height,settings.scale==='integer')
    canvas.style.width=fit.width+'px'
    canvas.style.height=fit.height+'px'
    if(!arrow.hidden)syncCursor()
  }
  container.addEventListener('volume',e=>session.setVolumes(e.detail),{signal})
  container.addEventListener('settings',e=>{
    settings=e.detail
    remap=keyMap(settings.keys)
    session.setVolumes(settings)
    resize()
  },{signal})
  window.addEventListener('resize',resize,{signal})
  session.present=(bytes,{w,h,pitch,bits},area)=>{
    if (bits!==16 || pitch<w*2) throw Error('需要 RGB565 画面')
    const module=session.displayModule
    if (!frame || canvas.width!==w || canvas.height!==h || owner!==module || !frame.data.byteLength) {
      canvas.width=w
      canvas.height=h
      owner=module
      accelerated=simdSurface(module,w,h)
      frame=accelerated?new ImageData(accelerated.data,w,h):context.createImageData(w,h)
      update=accelerated?.update??surfaceUpdates(w,h,new Uint32Array(frame.data.buffer,frame.data.byteOffset,w*h))
      resize()
      canvas.focus()
    }
    if(session.waitForMap){
      // A duel's native load screen only knows the local player. Keep the
      // shared panel through the first lockstep barrier and battlefield paint.
      if(session.sync?.loading){
        if(session.mapArt && !session.nativeLoad && !session.inBattle?.() && loadingArt(bytes,w,h,pitch)){
          session.nativeLoad=true
          session.progress?.stage('map')
        }
        return
      }
      if(!session.inBattle?.() && (session.sync || !session.mapArt || !loadingArt(bytes,w,h,pitch)))return
      // Fill every pixel on the first visible present even for partial blits.
      session.waitForMap=false
      area=undefined
    }
    // A lock acquired on Start predates both the game window and its final
    // resolution. Seed the guest cursor once, after the battlefield appears.
    if(starting && session.inBattle?.()){
      starting=false
      position=[canvas.width>>1,canvas.height>>1]
      pointer({type:'pointermove',pointerType:'mouse',buttons:0})
    }
    const stats=session.timings
    const before=stats?performance.now():0
    const dirty=update(bytes,pitch,area)
    const converted=stats?performance.now():0
    if (dirty) {
      context.putImageData(frame,0,0,...dirty)
      if (container.dataset.loading) {
        session.progress?.stage('ready')
        delete container.dataset.loading
      }
    }
    if (stats) {
      if(accelerated)stats.simdPresents++
      stats.rgbMs+=converted-before
      stats.paintMs+=performance.now()-converted
      if (dirty && (dirty[2]>64 || dirty[3]>64)) stats.largeUpdates++
    }
    session.sample?.(dirty)
  }
  const ui=()=>session.desktops.get(2)
  function target() {
    const windows=[...ui().windows.values()]
    return windows.reverse().find(w=>w.visible && w.items) ??
      windows.find(w=>w.w===canvas.width && w.h===canvas.height)
  }
  let position,free=false,unsupported=false
  const locked=()=>document.pointerLockElement===canvas
  let starting=locked()
  // Native briefing and pause screens stop drawing the battlefield cursor.
  // Pointer lock also hides the OS cursor, so use the same hotspot as hit testing.
  const arrow=document.createElement('span')
  arrow.className='dialog-cursor'
  arrow.hidden=true
  arrow.setAttribute('aria-hidden','true')
  arrow.style.cssText='position:fixed;left:0;top:0;pointer-events:none;z-index:2;filter:drop-shadow(1px 1px 1px black)'
  arrow.innerHTML='<svg width="22" height="24" viewBox="0 0 22 24"><path fill="#a2d7de" stroke="#11242c" d="M1 1L20 10L12 12L19 20L15 23L8 15L5 21Z"/><path fill="white" d="M2 2L18 10L10 10L6 17Z"/></svg>'
  container.append(arrow)
  function syncCursor(box=ui() && target(),rect){
    arrow.hidden=free || ![268,181,182,183,184,206,240,288,289,692,693,3003].includes(box?.resourceId)
    if(arrow.hidden)return
    rect??=canvas.getBoundingClientRect()
    const x=rect.left+(session.mouseX??canvas.width/2)*rect.width/canvas.width
    const y=rect.top+(session.mouseY??canvas.height/2)*rect.height/canvas.height
    arrow.style.transform='translate('+x+'px,'+y+'px)'
  }
  // The native save dialog returns to Pause after the success message.
  // Wait for the storage commit and for both child dialogs to unwind.
  session.dialogChanged=()=>{
    const box=ui() && target()
    session.dialogOpen=!!box?.items
    syncCursor(box)
    if(session.saved && box?.resourceId===181){
      session.saved=false
      const resume=box.items.find(w=>w.id===1670)
      if(resume)ui().post(box.hwnd,0x111,resume.id,resume.hwnd)
    }
  }
  signal.addEventListener('abort',()=>arrow.remove(),{once:true})
  let intentionalUnlock=false
  function escapeBattle(){
    const box=ui() && target()
    if(!box || box.items || !session.inBattle?.() || document.hidden ||
       !document.hasFocus() || document.querySelector('dialog[open]'))return
    stopScroll()
    // The browser can consume Escape entirely when leaving pointer lock.
    // Deliver a complete press even if the keyup never reaches the canvas.
    ui().post(box.hwnd,0x100,27,0x001b0001)
    ui().post(box.hwnd,0x101,27,0xc01b0001)
  }
  function release(){
    intentionalUnlock=true
    if(locked())document.exitPointerLock()
    stopScroll()
  }
  function fallback(){
    unsupported=true
    free=false
    canvas.style.cursor=''
    syncCursor()
  }
  document.addEventListener('pointerlockerror',fallback,{signal})
  document.addEventListener('pointerlockchange',()=>{
    if(locked()){
      intentionalUnlock=false
      starting=!session.inBattle?.()
      if(!starting)position=[session.mouseX??canvas.width/2,session.mouseY??canvas.height/2]
      free=false
      canvas.style.cursor=''
    }else if(position || starting){
      starting=false
      position=null
      free=true
      canvas.style.cursor='default'
      mouseState(session.keys,{buttons:0})
      stopScroll()
      if(!intentionalUnlock)escapeBattle()
    }
    syncCursor()
  },{signal})
  function captureMouse(){
    canvas.focus()
    try { canvas.requestPointerLock()?.catch(fallback) } catch { fallback() }
  }
  function pointer(e) {
    if (starting || (session.sync && session.waitForMap) || !ui()) return
    const msg=mouseMessage(e)
    if (msg===undefined) return
    const box=target()
    if (!box) return
    const rect=canvas.getBoundingClientRect()
    if(!rect.width || !rect.height)return
    const [x,y]=locked() && position?position.map(Math.floor):mousePoint(e,rect,canvas.width,canvas.height,!box.items)
    let requestLock=false
    if(!locked() && !unsupported && !box.items && e.pointerType==='mouse' &&
       e.isTrusted && canvas.requestPointerLock && session.inBattle?.()){
      if(e.type==='pointerdown' && e.button===0){
        free=false
        requestLock=true
      }else if(free)return
    }
    const flags=mouseState(session.keys,e)
    session.mouseX=x
    session.mouseY=y
    if(box.items || !arrow.hidden)syncCursor(box,rect)
    const dx=x-box.x,dy=y-box.y
    const control=box.items?.find(w=>w.visible && !(w.style&0x8000000) &&
      dx>=w.x && dx<w.x+w.w && dy>=w.y && dy<w.y+w.h)
    if (e.type==='pointerdown') {
      canvas.focus()
      // Chrome can reject pointer capture as soon as a lock is requested,
      // before pointerLockElement changes. Preserve the initial button press.
      if(!locked())canvas.setPointerCapture(e.pointerId)
      if(requestLock)captureMouse()
    }
    // Resume Mission is a trusted gesture. Keep the click in dialog
    // coordinates before switching back to relative battlefield input.
    const resume=((box.resourceId===181 || box.resourceId===182) && control?.id===1670) ||
      (session.saved && box.resourceId===206 && control?.id===1454)
    if(free && resume &&
       e.type==='pointerup' && e.button===0 && e.pointerType==='mouse' && e.isTrusted)captureMouse()
    if (emblemMessage(box,control)) return ui().post(box.hwnd,msg,flags,y<<16|x)
    ui().post((control??box).hwnd,msg,flags,(dy-(control?.y??0))<<16|(dx-(control?.x??0))&65535)
  }
  for (const type of ['pointerdown','pointermove','pointerup']) canvas.addEventListener(type,e=>{
    if(locked() && e.type==='pointermove')return
    pointer(e)
  },{signal})
  canvas.addEventListener('mousemove',e=>{
    if(starting || !locked())return
    const rect=canvas.getBoundingClientRect()
    if(!rect.width || !rect.height)return
    position=relativePoint(position??[session.mouseX,session.mouseY],e,rect,canvas.width,canvas.height)
    pointer({type:'pointermove',pointerType:'mouse',buttons:e.buttons,
      ctrlKey:e.ctrlKey,shiftKey:e.shiftKey,clientX:e.clientX,clientY:e.clientY})
  },{signal})
  // Letterbox bars belong to this instance too. A fast movement can
  // cross the edge without delivering a move on the last canvas row.
  container.addEventListener('pointermove',e=>{
    if(!free && !locked() && e.target===container && !e.buttons && ui() && !target()?.items)pointer(e)
  },{signal})
  function stopScroll(){
    const box=ui() && target()
    if(!box || box.items)return
    if(session.mouseX===0 || session.mouseX===canvas.width-1 ||
       session.mouseY===0 || session.mouseY===canvas.height-1) {
      session.mouseX=canvas.width>>1
      session.mouseY=canvas.height>>1
      ui().post(box.hwnd,0x200,0,(session.mouseY-box.y)<<16|(session.mouseX-box.x)&65535)
    }
  }
  // A fast exit may skip the final pointermove. Preserve the edge while
  // the game has focus, but never feed another instance or a dialog.
  container.addEventListener('pointerleave',e=>{
    if(locked() || free)return
    if(e.pointerType!=='mouse' || e.buttons || session.sync || !document.hasFocus() ||
       document.querySelector('dialog[open]'))return stopScroll()
    const rect=container.getBoundingClientRect()
    if(e.clientX>rect.left && e.clientX<rect.right-1 &&
       e.clientY>rect.top && e.clientY<rect.bottom-1)return stopScroll()
    if(ui() && !target()?.items)pointer({type:'pointermove',pointerType:'mouse',
      clientX:e.clientX,clientY:e.clientY,buttons:0,ctrlKey:e.ctrlKey,shiftKey:e.shiftKey})
  },{signal})
  window.addEventListener('keydown',e=>{
    if(e.key==='F10')release()
    if(e.key!=='Escape')return
    if(locked() || (e.target===canvas && ui() && !target()?.items && session.inBattle?.())){
      e.preventDefault()
      e.stopImmediatePropagation()
      if(e.repeat)return
      escapeBattle()
      release()
    }else stopScroll()
  },{signal,capture:true})
  document.addEventListener('visibilitychange',()=>{if(document.hidden)stopScroll()},{signal})
  window.addEventListener('blur',release,{signal})
  canvas.addEventListener('blur',stopScroll,{signal})
  canvas.addEventListener('pointercancel',()=>mouseState(session.keys,{buttons:0}),{signal})
  canvas.addEventListener('contextmenu',e=>e.preventDefault(),{signal})
  const held=new Map()
  canvas.addEventListener('blur',()=>{held.clear();session.keys.clear()},{signal})
  for (const type of ['keydown','keyup']) canvas.addEventListener(type,e=>{
    if ((session.sync && session.waitForMap) || !ui() || e.metaKey || (e.key==='Escape' && type==='keyup' && !held.has(e.keyCode))) return
    const box=target()
    if (!box) return
    e.preventDefault()
    const down=type==='keydown'
    const code=held.get(e.keyCode) ?? (!box.items ? translate(remap,e) : undefined) ?? e.keyCode
    if(down) held.set(e.keyCode,code)
    else held.delete(e.keyCode)
    session.keys[down?'add':'delete'](code)
    ui().post(box.hwnd,down?0x100:0x101,code,down?1:0xc0000001)
  },{signal})
}

// Hidden documents can coalesce short main-thread timers into one-second
// intervals. Keep a single clock per match and leave foreground pacing alone.
function matchDelay(signal){
  let worker,serial=0,disabled=false
  const waits=new Map()
  function close(){
    disabled=true
    worker?.terminate()
    for(const resolve of waits.values())resolve()
    waits.clear()
  }
  signal.addEventListener('abort',close,{once:true})
  return ms=>new Promise(resolve=>{
    if(document.hidden&&!disabled){
      try{
        if(!worker){
          worker=new Worker(new URL('./match-clock.mjs',import.meta.url))
          worker.onmessage=({data:id})=>{
            waits.get(id)?.()
            waits.delete(id)
          }
          worker.onerror=close
        }
        worker.postMessage({id:++serial,ms})
        waits.set(serial,resolve)
        return
      }catch{close()}
    }
    setTimeout(resolve,ms)
  })
}

// The translated launcher owns the inherited mappings. Keep its scheduler
// alive while the main program signals the startup events.
async function execute({parent,child},session,files,signal) {
  // Allow the launcher to handle the signal before resuming the child.
  // A task boundary is sufficient even when timers are throttled.
  const yieldTask=globalThis.scheduler?.yield
    ? ()=>globalThis.scheduler.yield()
    : ()=>new Promise(resolve=>setTimeout(resolve,0))
  let parentThreads,wake,game,waiting,finished=false
  const done=Symbol()
  function finishChild(){
    finished=true
    wake?.(false)
  }
  session.idle=async (threads,deadline)=>{
    if (threads!==parentThreads) return false
    if (!finished) {
      waiting=launcherWait(threads,deadline)
      const resumed=new Promise(resolve=>{wake=resolve})
      // One completion listener per game, even after millions of signals.
      if (!game) {
        game=processGuest(child)
        game.then(finishChild,finishChild)
      }
      if (await resumed) return true
    }
    await game
    throw done
  }
  async function processGuest({meta,code}) {
    if(!meta.launcher)session.progress?.stage('game')
    const invoke=(i,...args)=>x.__indirect_function_table.get(i)(...args)
    const env={invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
      _emscripten_throw_longjmp(){throw Error('longjmp unsupported')}}
    const x=(await WebAssembly.instantiate(code,{env,wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}})).exports
    x._initialize?.()
    if(x.rgbaBuffer)session.displayModule=x
    const host=startup(x,meta,null,meta.launcher && session.omega?session.omega.launcher:files,session)
    if(session.omega && !meta.launcher){
      const {attachOmega}=await import('./omega-runtime.mjs')
      await attachOmega(x,host,meta,session.omega,session.now)
    }
    if(!meta.launcher)session.progress?.stage('world')
    session.desktops.set(meta.launcher?1:2,host.ui)
    const address=meta.game==='ra2'?0xa40d2c:0xa8ed84
    if(!meta.launcher)session.inBattle=()=>{
      const tick=host.get(address)
      return tick>0 && tick<100000000
    }
    if (!meta.launcher && session.report) {
      session.timings={simdPresents:0,rgbMs:0,paintMs:0,wasmMs:0,yieldMs:0,largeUpdates:0}
      // Attribute only waits from the single-player frame pacer. Other
      // threads also call Sleep, and requested delay is not elapsed time.
      const returns=meta.game==='ra2'?[0x540b32,0x540b39]:[0x55e332,0x55e339]
      let presents=0,sleeps=0,requestedMs=0
      if (location.hash==='#redraw') {
        if (!x.redraw) throw Error('需要 --render-probe 构建')
        const [entry,self]=meta.game==='ra2'?[0x4e0b30,0x8324e0]:[0x4f4480,0x87f7e8]
        const probe=window.redrawStats={calls:0,returns:0,changed:0,tiny:0,tickChanges:0,duration:0,unchanged:0,smallOnly:0,large:0,overBudget:0}
        const audit=session.drawAudit
        const force=session.drawRequest
        probe.pending=[0,0,0,0]
        probe.mutations={nextObject:0,random:0,objects:0}
        probe.audited=0
        let next=0,sp=0,start,tick,damage,before
        if(session.sampleDrawBlocks){
          const counts=new Map()
          window.drawSamples=counts
          session.drawSlice=()=>{
            if(!sp)return
            const pc=x.last()
            counts.set(pc,(counts.get(pc)??0)+1)
          }
        }
        session.redraw=()=>{
          if (!returns.includes(host.get(x.stack()))) return false
          // The sentinel restores the original Sleep. Let it run exactly once.
          if (sp===x.stack()) {
            probe.returns++
            const elapsed=performance.now()-start
            probe.duration+=elapsed
            if(elapsed>1000/120)probe.overBudget++
            probe[damage]++
            if (tick!==host.get(address)) probe.tickChanges++
            if (audit) {
              const after=audit(meta.game,host.get)
              for(const k of Object.keys(probe.mutations))
                if(before[k]!==after[k])probe.mutations[k]++
              probe.audited++
            }
            sp=0
            return false
          }
          const t=performance.now(),slot=x.stack()
          if (sp || t<next || !host.get(address) || !x.redraw(entry,self)) return false
          // Both translated draw routines consume and clear this request.
          // Preserve any stronger request already made by the simulation.
          const pending=host.get(self+12)
          probe.pending[Math.min(3,pending)]++
          if(force && pending<force)host.put(self+12,force)
          if(audit)before=audit(meta.game,host.get)
          tick=host.get(address)
          sp=slot
          start=performance.now()
          damage='unchanged'
          next=t+1000/120
          probe.calls++
          return true
        }
        session.observeRedraw=dirty=>{
          if (!sp || !dirty) return
          probe.changed++
          if (dirty[2]<=64 && dirty[3]<=64) {
            probe.tiny++
            if(damage==='unchanged')damage='smallOnly'
          } else damage='large'
        }
      }
      session.waitSample=()=>{
        if (returns.includes(host.get(x.stack()))) {
          sleeps++
          requestedMs+=host.arg(0)
        }
      }
      // DynamicVector live counts, matching the read-only observer in tools/observe.mjs.
      const vectors=meta.game==='ra2'?[0xa35e48,0x866198,0xa40af8]:[0xa83de8,0x8b4108,0xa8eb40]
      session.sample=dirty=>{
        presents++
        session.observeRedraw?.(dirty)
        if (!dirty)return
        // Edge scrolling changes the camera without a pressed mouse button.
        const camera=meta.game==='yuri' && session.inBattle() && host.get(0x887324)
        const rules=meta.game==='ra2'?0xa3d298:0xa8b238
        session.report({...session.timings,tick:host.get(address),presents,sleeps,requestedMs,
          ahead:session.sync?.ahead,networkWait:session.sync?.waitMs,paceMs:session.sync?.interval,
          ...(session.match&&session.sync?{matchOptions:{speed:6-host.get(rules+48),
            credits:host.get(rules+36),units:host.get(rules+56),
            shortGame:!!host.mem[rules+42],redeploy:!!host.mem[rules+(meta.game==='ra2'?168:232)],
            crates:!!host.mem[rules+41],superWeapons:!!host.mem[rules+43]}}:{}),
          ...(camera?{camera:[host.get(camera+176)|0,host.get(camera+180)|0]}:{}),
          gameSpeed:host.get(meta.game==='ra2'?0xa40b18:0xa8eb60),
          ...(session.match && meta.game==='yuri'?{aiCount:host.get(0xa8b238+60),players:session.match.players}:{}),
          counts:vectors.map(v=>host.get(v+16)),width:dirty[2],height:dirty[3]})
      }
    }
    // Give input and painting an opportunity within a 120 Hz refresh period.
    // This budget only affects host task boundaries, never guest time or steps.
    const sync=!meta.launcher && session.sync
    const fastImports=!meta.launcher && !sync && (meta.game==='yuri' || meta.game==='ra2')
    if(sync)x.enablePeerFeedback?.()
    const [inc,dec,enter,leave,badRead,setRect]=meta.game==='ra2'
      ? [0x79a1bc,0x79a1c0,0x79a1dc,0x79a1e0,0x79a158,0x79a4a8]
      : [0x7e11c8,0x7e11cc,0x7e11e8,0x7e11ec,0x7e115c,0x7e14b4]
    const batch=fastImports && x.runBatch && x.batchCount && host.runBatch &&
      meta.imports[0x21160]==='DDS!24' && meta.imports[inc]==='kernel32.dll!InterlockedIncrement' &&
      meta.imports[dec]==='kernel32.dll!InterlockedDecrement' &&
      meta.imports[enter]==='kernel32.dll!EnterCriticalSection' && meta.imports[leave]==='kernel32.dll!LeaveCriticalSection' &&
      meta.imports[badRead]==='kernel32.dll!IsBadReadPtr' && meta.imports[setRect]==='user32.dll!SetRect'
    const stats=!meta.launcher && session.timings
    // A busy battlefield can run for seconds without sleeping. Boosted
    // scheduler.yield() continuations then starve paint and input even when
    // no mouse button is held. Keep the faster launch path until gameplay.
    const resumeNormal=globalThis.scheduler?.postTask
      ? ()=>globalThis.scheduler.postTask(()=>{})
      : yieldTask
    const frameWait=fastImports && meta.game==='ra2' && !session.match && !session.drawRequest &&
      host.dd.isPrimary && ra2FrameWait(host,x,session)
    let measuredTick=0
    const budgetMs=4
    let deadline=performance.now()+budgetMs
    for (;;) {
      signal.throwIfAborted()
      let begin=performance.now()
      if (begin>=deadline) {
        if(!meta.launcher && document.hidden)await session.delay(0)
        else if(!meta.launcher && (session.dialogOpen || session.keys.has(2) || session.inBattle?.()))await resumeNormal()
        else await yieldTask()
        signal.throwIfAborted()
        const resumed=performance.now()
        if (stats) stats.yieldMs+=resumed-begin
        begin=resumed
        deadline=begin+budgetMs
      }
      const now=session.now(begin)
      const pc=batch?host.runBatch(now):x.run(now), name=meta.imports[pc]
      if (session.waitForMap && !session.mapArt && !meta.launcher &&
          (name==='kernel32.dll!CreateFileA' || name==='kernel32.dll!FindFirstFileA')){
        session.mapArt=/(?:^|[\\/])load(?:md)?\.mix$/i.test(host.str(host.arg(0)))
        if(session.mapArt && !sync)session.progress?.stage('map')
      }
      if (stats) {
        const time=performance.now()
        stats.wasmMs+=time-begin
        // The game can advance several steps without changing a single
        // primary pixel. Record both clocks independently in diagnostics.
        const tick=host.get(address)
        if(tick!==measuredTick && tick>0 && tick<100000000){
          measuredTick=tick
          session.step?.({tick,time,wasmMs:stats.wasmMs,yieldMs:stats.yieldMs})
        }
      }
      const until=frameWait && frameWait(name)
      if(until){
        await host.pool.hold(until)
        continue
      }
      if(pc===0x20504 && stats)session.drawSlice?.()
      if(sync) {
        const step=sync.poll(host,x,name,session.delay)
        if(step===true)continue
        if(step)await step
      }
      if (!meta.launcher && name==='user32.dll!PeekMessageA') session.campaignPoll?.()
      if (!meta.launcher && name==='kernel32.dll!Sleep') {
        if (session.redraw?.()) continue
        session.waitSample?.()
      }
      if (!name) throw Error('缺少 AOT 代码 0x'+x.last().toString(16)+' → 0x'+pc.toString(16))
      // Resolve before invoke pops the arguments and rotates guest threads.
      const notify=!meta.launcher && wake && (name.endsWith('SetEvent') || name.endsWith('ReleaseMutex')) &&
        (!waiting || waiting.has(host.pool.lookup(host.arg(0))))
      if (meta.launcher && name==='kernel32.dll!CreateProcessA') {
        if (host.str(host.arg(1)).toLowerCase()!==child.meta.executable.toLowerCase()) throw Error('启动目标不匹配')
        if (host.arg(4)) session.inherited=[...host.mappings].filter(([,m])=>m.inherit)
        parentThreads=host.pool.threads
        const handle=host.alloc(16),thread=host.alloc(16),process={slot:0,id:2}
        host.pool.handles.set(handle,process)
        host.pool.handles.set(thread,process)
        const info=host.arg(9)
        ;[handle,thread,2,2].forEach((v,i)=>host.put(info+4*i,v))
        x.reply(1,10)
      } else if (meta.launcher && parentThreads && name==='kernel32.dll!GetExitCodeProcess') {
        host.put(host.arg(1),259)
        x.reply(1,2)
      } else if (name==='kernel32.dll!ExitProcess') {
        if (meta.launcher && parentThreads) return game??processGuest(child)
        return
      } else if (fastImports) {
        const pending=host.invokeFast(name)
        if(pending)await pending
      } else await host.invoke(name)
      if (notify) {
        wake(true)
        wake=null
        await yieldTask()
      }
    }
  }
  try {await processGuest(parent)} catch(e) {if (e!==done) throw e}
}

export async function run({id,config,audioContext,module,engine,files,container,signal,settings,campaign,sync,progress}) {
  const programs=await packageData(id,config,module,signal,engine,progress)
  signal.throwIfAborted()
  const session={sync,progress,volume:config.volume,video:false,movies:new Set(),
    named:new Map(),desktops:new Map(),keys:new Set(),storage:()=>navigator.storage.estimate(),
    now:(t=performance.now())=>Math.floor(t),
    event(name) {container.dataset.event=name}}
  // The skip-intro path probes for movie archives even on a data-only installation.
  for (const name of id==="ra2"?["movies01.mix","movies02.mix"]:["movmd03.mix"]) {
    if (!files.base.has(name)) files.base.set(name,new Blob([new Uint8Array(10)]))
  }
  if (['#measure','#redraw'].includes(location.hash)) {
    session.step=detail=>container.dispatchEvent(new CustomEvent('simulation-step',{detail,bubbles:true}))
    session.report=detail=>container.dispatchEvent(new CustomEvent('primary-update',{detail,bubbles:true}))
  }
  if(location.hash==='#redraw' && config.drawProbe && !sync){
    session.drawRequest=config.drawProbe.dirty
    session.sampleDrawBlocks=config.drawProbe.sample
    if(config.drawProbe.audit)session.drawAudit=(await import('./draw-state.mjs')).drawState
  }
  if (id==='yuri' && config.menuClip && !files.modPaths?.has('langmd.mix')) {
    session.decodeMenu=menuDecoder(config.menuClip,signal)
  }
  if(campaign && !sync){
    files.onSaveCommitted=()=>{
      const windows=session.desktops.get(2)?.windows
      session.saved=windows && [...windows.values()].some(w=>w.resourceId===692)
    }
  }
  if(campaign){
    // Startup and loading a save also visit these menus. Wait for a confirmed
    // quit or the skirmish results dialog, then leave only on the menu transition.
    let quit=false,scored=false
    session.onCommand=(box,id,notification)=>{
      if(sync || box.resourceId!==182 || notification!==0)return
      quit=id===1737
      // MO skirmish opens an indirect dialog instead of the retail menu.
      // Leave on the confirmed Quit click, never on focus or Resume.
      if(quit && session.match?.omega)container.dispatchEvent(new Event('gameexit'))
    }
    session.onDialog=box=>{
      if(box.resourceId===264)scored=true
      if((quit || scored) && [226,256,258].includes(box.resourceId)){
        quit=scored=false
        container.dispatchEvent(new Event('gameexit'))
      }
    }
  }
  if(config.omega){
    session.omega=config.omega
    if(campaign.kind==='new')session.battle={slot:'ALL1',difficulty:campaign.difficulty}
    else session.match={...session.omega.campaign,game:'yuri',omega:true,mode:1}
  }else if(campaign)await installCampaign(files,session,campaign)
  await prepareEngine(files,settings,signal)
  signal.throwIfAborted()
  display(container,session,signal,settings)
  if(config.briefingMedia)session.decodeMenu=campaignPlayer(config.briefingMedia,container,signal,settings)
  session.delay=matchDelay(signal)
  const stopAudio=bindMedia(session,audioContext.take())
  const close=()=>{
    for (const clip of session.movies) clip.close()
    return stopAudio()
  }
  session.setVolumes(settings)
  signal.addEventListener('abort',close,{once:true})
  await session.audioReady
  signal.throwIfAborted()
  execute(programs,session,files,signal).finally(close).then(()=>{
    if (!signal.aborted) container.dispatchEvent(new Event('gameexit'))
  }).catch(e=>{
    if (signal.aborted) return
    if(document.pointerLockElement?.parentElement===container)document.exitPointerLock()
    container.querySelector('.deployment')?.remove()
    delete container.dataset.loading
    console.error(e)
    if(sync){
      // A failed engine cannot submit another frame. Close its link now
      // so the remaining seats don't report a misleading input timeout.
      container.dispatchEvent(new CustomEvent('gameexit',{detail:{error:e.message}}))
      return
    }
    const message=document.createElement('p')
    message.textContent=e.message
    container.prepend(message)
  })
}

// Keep the same lock target across asynchronous engine and map loading.
// If denied, the first battlefield click can still capture and issue orders.
run.preparePointer=(container,signal)=>{
  const canvas=createCanvas(container,signal)
  try { canvas.requestPointerLock?.()?.catch(()=>{}) } catch {}
}

// Unlock audio while the Start click still has transient activation.
run.prepareAudio=signal=>{
  const context=new AudioContext()
  const cancel=()=>context.close()
  signal.addEventListener('abort',cancel,{once:true})
  return {take(){
    signal.removeEventListener('abort',cancel)
    return context
  }}
}
