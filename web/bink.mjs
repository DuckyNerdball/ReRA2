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
      if (!session.video) {
        session.skipped=true
        return reply(0,2)
      }
      const file=arg(1)&0x800000 ? handles.get(id) : await files.open(str(id))
      const movie=await session.decode(file)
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
