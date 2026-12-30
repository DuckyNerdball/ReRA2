const api=['Close@4','CopyToBuffer@28','DDSurfaceType@4','DoFrame@4','GetError@0','Goto@12',
  'NextFrame@4','Open@8','OpenDirectSound@4','Pause@8','SetSoundSystem@8','SetVolume@8','Wait@4']
export function bink({session,imports,handles,files,mem,arg,alloc,put,str,now,x}) {
  const names=new Set(Object.values(imports))
  for (const fn of api)
    if (!names.has('binkw32.dll!_Bink'+fn)) throw Error('missing Bink import '+fn)
  const clips=new Map()
  let error=0
  const reply=(value,n)=>x.reply(value,n)
  return async function invoke(fn) {
    const id=arg(0), clip=clips.get(id)
    if (!session.video && !id) {
      if (fn==='Wait@4') return reply(1,1)
      if (fn==='Close@4') return reply(0,1)
      if (fn==='Pause@8') return reply(0,2)
      if (fn==='Goto@12') return reply(0,3)
    }
    switch(fn) {
    case 'SetSoundSystem@8': return reply(Number(imports[id]==='binkw32.dll!_BinkOpenDirectSound@4'),2)
    case 'OpenDirectSound@4': return reply(id,1)
    case 'Open@8': {
      const file=arg(1)&0x800000 ? handles.get(id) : session.video ? await files.open(str(id)) : null
      const movie=session.video ? await session.decode(file) : file && await session.decodeMenu?.(file)
      if (!movie) {
        session.skipped=true
        return reply(0,2)
      }
      const p=alloc(256)
      const state={...movie,n:1,start:now(),volume:32768}
      clips.set(p,state)
      session.movies.add(state)
      ;[movie.w,movie.h,movie.frames,1,0,movie.rate,movie.divisor].forEach((v,i)=>put(p+4*i,v))
      return reply(p,2)
    }
    case 'GetError@0':
      if (!error) {
        error=alloc(32)
        mem.set(new TextEncoder().encode('Video disabled'),error)
      }
      return reply(error,0)
    case 'Close@4':
      session.movie?.(id,'stop')
      await clip.close()
      session.movies.delete(clip)
      clips.delete(id)
      return reply(0,1)
    case 'DDSurfaceType@4': return reply(10,1) // RGB565
    case 'SetVolume@8':
      // Menu transitions set volume immediately, even after a declined open.
      if (clip) {
        clip.volume=arg(1)
        session.movie?.(id,'volume',clip.volume)
      }
      return reply(0,2)
    case 'Pause@8':
      if (arg(1)) clip.paused??=now()
      else if (clip.paused!==undefined) {clip.start+=now()-clip.paused;delete clip.paused}
      session.movie?.(id,arg(1)?'pause':'resume')
      return reply(Number(clip.paused!==undefined),2)
    case 'Wait@4':
      return reply(Number(clip.paused!==undefined || now()-clip.start<(clip.n-1)*1000*clip.divisor/clip.rate),1)
    case 'Goto@12':
      session.movie?.(id,'stop')
      clip.n=Math.max(1,Math.min(arg(1),clip.frames))
      clip.start=now()-(clip.n-1)*1000*clip.divisor/clip.rate
      clip.data=null
      put(id+12,clip.n)
      return reply(0,3)
    case 'NextFrame@4':
      clip.n=clip.n%clip.frames+1
      clip.data=null
      if (clip.n===1) clip.start=now()
      put(id+12,clip.n)
      return reply(0,1)
    case 'DoFrame@4':
      clip.data??=await clip.frame(clip.n)
      put(id+16,clip.n)
      if (clip.audio.length) session.pcm?.(clip.audio.splice(0),clip.volume,id)
      return reply(0,1)
    case 'CopyToBuffer@28': {
      const dst=arg(1), pitch=arg(2)|0, height=arg(3), left=arg(4), top=arg(5)
      if (!clip.data || !dst || pitch<(left+clip.w)*2 || height<top+clip.h ||
          dst+(top+clip.h-1)*pitch+(left+clip.w)*2>mem.length) throw Error('invalid Bink destination '+[clip.w,clip.h,pitch,height,left,top,arg(6)])
      for (let y=0;y<clip.h;y++) mem.set(clip.data.subarray(y*clip.w*2,(y+1)*clip.w*2),
        dst+(top+y)*pitch+left*2)
      if (session.menu) session.menuCopies=(session.menuCopies??0)+1
      else session.copied=(session.copied??0)+1
      return reply(0,7)
    }
    default: throw Error('unresolved Bink '+fn)
    }
  }
}

// Private staging may supply a browser-decodable version of the one silent
// loop in langmd.mix. The guest still opens, positions and blits the frames.
export async function menuSource(path,signal) {
  const url=new URL(path,document.baseURI)
  if (url.origin!==location.origin) throw Error('Invalid menu video URL')
  const response=await fetch(url,{signal,redirect:'error'})
  if (!response.ok) throw Error('Menu video unavailable')
  const blob=new Blob([await response.arrayBuffer()],{type:'video/webm'})
  signal.throwIfAborted()
  const source=URL.createObjectURL(blob)
  signal.addEventListener('abort',()=>URL.revokeObjectURL(source),{once:true})
  return source
}

export function menuDecoder(path,signal) {
  let source,failed=false
  return async file=>{
    if (failed || file.tell()!==75361138 || await file.size()!==84643142) return
    const video=document.createElement('video')
    const w=632,h=570
    video.muted=video.loop=video.playsInline=true
    let timer
    function close() {
      signal.removeEventListener('abort',close)
      video.pause()
      video.removeAttribute('src')
      video.load()
    }
    try {
      if (!source) {
        source=await menuSource(path,signal)
      }
      signal.throwIfAborted()
      signal.addEventListener('abort',close,{once:true})
      video.src=source
      await Promise.race([video.play(),new Promise((_,reject)=>{
        timer=setTimeout(()=>reject(Error('Menu video timeout')),4000)
      })])
      if (video.videoWidth!==w || video.videoHeight!==h) throw Error('Invalid menu video dimensions')
      const canvas=document.createElement('canvas')
      canvas.width=w
      canvas.height=h
      const context=canvas.getContext('2d',{alpha:false,willReadFrequently:true})
      const bytes=new Uint8Array(w*h*2)
      function frame() {
        if (video.readyState<2) return bytes
        context.drawImage(video,0,0)
        const {data}=context.getImageData(0,0,w,h)
        for (let i=0,j=0;i<data.length;i+=4) {
          const pixel=(data[i]&248)<<8 | (data[i+1]&252)<<3 | data[i+2]>>3
          bytes[j++]=pixel
          bytes[j++]=pixel>>8
        }
        return bytes
      }
      return {w,h,rate:15,divisor:1,frames:431,audio:[],frame,close}
    } catch (e) {
      close()
      signal.throwIfAborted()
      failed=true
      console.warn('Menu animation skipped',e)
    } finally {
      clearTimeout(timer)
    }
  }
}

// Play local conversions at the guest's BinkOpen, without entering its
// uncompiled video drawing routines. Only full-screen clips block execution.
export function campaignPlayer({size,clips,radar=[]},container,signal,settings) {
  const overlays=new Set(radar)
  const canvas=container.querySelector('canvas')
  let active
  return async file=>{
    // Offsets are archive-relative. The two RA2 discs have distinct sizes.
    const bytes=await file.size(), offset=file.tell()
    const key=bytes+':'+offset
    const path=clips[key] ?? (bytes===size ? clips[offset] : undefined)
    if(!path)return
    const url=new URL(path,document.baseURI)
    if(url.origin!==location.origin)return
    signal.throwIfAborted()
    active?.()
    // New campaign indexes classify radar clips from the Bink header.
    // Legacy indexes must still wait for metadata to identify a briefing.
    const overlay=overlays.has(key)
    const playback=play(url,overlay)
    if(!overlay)return playback
    playback.catch(e=>{if(!signal.aborted)console.warn('Campaign video skipped',e)})
  }
  async function play(url,overlay){
    const video=document.createElement('video')
    video.playsInline=true
    video.volume=settings.effects/100
    const events=new AbortController()
    const opts={signal:events.signal}
    let resolve
    const done=new Promise(r=>{resolve=r})
    const observer=new ResizeObserver(place)
    const close=active=()=>{
      if(events.signal.aborted)return
      events.abort()
      observer.disconnect()
      video.pause()
      video.remove()
      video.removeAttribute('src')
      video.load()
      active=null
      resolve()
    }
    function place(){
      const r=canvas.getBoundingClientRect()
      Object.assign(video.style,{width:140*r.width/canvas.width+'px',height:110*r.height/canvas.height+'px',
        left:r.right-150*r.width/canvas.width+'px',top:r.top+26*r.height/canvas.height+'px'})
    }
    signal.addEventListener('abort',close,opts)
    document.addEventListener('visibilitychange',()=>{
      // Keep in-game clips playing when switching apps. Resume on return
      // if the browser itself suspended playback.
      if(!document.hidden && video.isConnected && video.paused && !video.ended)video.play().catch(close)
    },opts)
    video.addEventListener('ended',close,opts)
    video.addEventListener('error',close,opts)
    container.addEventListener('settings',e=>{video.volume=e.detail.effects/100},opts)
    try {
      const response=await fetch(url,{signal:events.signal})
      if(!response.ok)throw Error('Missing campaign clip')
      const data=await response.arrayBuffer()
      if(events.signal.aborted)return
      const src=URL.createObjectURL(new Blob([data],{type:'video/mp4'}))
      events.signal.addEventListener('abort',()=>URL.revokeObjectURL(src),{once:true})
      video.src=src
      const timer=setTimeout(close,10000)
      events.signal.addEventListener('abort',()=>clearTimeout(timer),{once:true})
      const ready=new Promise(r=>video.addEventListener('loadedmetadata',r,opts))
      await Promise.race([ready,done])
      clearTimeout(timer)
      if(events.signal.aborted)return
      const radar=video.videoWidth===140 && video.videoHeight===110
      if(overlay && !radar)throw Error('Unexpected radar clip size')
      video.dataset.clip=radar?'radar':'briefing'
      video.style.cssText='position:fixed;z-index:4;background:black;inset:0;width:100%;height:100%;object-fit:contain'
      if(radar){
        video.style.pointerEvents='none'
        observer.observe(canvas)
        place()
      }else{
        video.addEventListener('click',close,opts)
        window.addEventListener('keydown',e=>{
          if(['Escape','Enter','Space'].includes(e.code)){
            e.preventDefault()
            e.stopImmediatePropagation()
            close()
          }
        },{...opts,capture:true})
      }
      container.append(video)
      try {await video.play()} catch(e) {
        if(e.name!=='NotAllowedError')throw e
        video.muted=true
        await video.play()
        window.addEventListener('pointerdown',()=>{video.muted=false},{...opts,once:true})
      }
      if(!radar)await done
    }catch(e){
      if(!events.signal.aborted)close()
      signal.throwIfAborted()
      if(e.name!=='AbortError')console.warn('Campaign video skipped',e)
    }
  }
}
