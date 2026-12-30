// IDirectDraw v1 and IDirectDrawSurface v1. Slots use guest stdcall words.
export function directDraw({x,mem,get,put,arg,alloc,imports,session,resize}) {
  const devices=new Map(), surfaces=new Map()
  const invalid=0x80070057, unsupported=0x80004001
  const reply=(hr,n)=>x.reply(hr,n)
  let primary=0, mode={w:1024,h:768,bits:16}
  function table(label,slots,start) {
    const p=alloc(slots*4)
    for(let i=0;i<slots;i++) {
      imports[start+i*4]=label+'!'+i
      put(p+i*4,start+i*4)
    }
    return p
  }
  const deviceTable=table('DD',23,0x21000), surfaceTable=table('DDS',36,0x21100)
  const clipTable=table('DDC',9,0x21200), clippers=new Map()
  function clipper(slot) {
    const h=arg(0), obj=clippers.get(h)
    if (!obj) throw Error('invalid clipper')
    switch(slot) {
    case 1: return reply(++obj.refs,1)
    case 2: if (!--obj.refs) clippers.delete(h);return reply(obj.refs,1)
    case 7: {
      const p=arg(1)
      if (p && (get(p)!==32 || get(p+4)!==1 || get(p+8)!==1)) return reply(unsupported,3)
      obj.rect=p?rect(p+32):null
      return reply(0,3)
    }
    case 8: obj.hwnd=arg(2);return reply(0,3)
    default: throw Error('unresolved DDC!'+slot)
    }
  }
  function describe(p,s) {
    if (get(p)!==108) return invalid
    mem.fill(0,p+4,p+108)
    put(p+4,0x100f)
    put(p+8,s.h); put(p+12,s.w); put(p+16,s.pitch)
    put(p+72,32); put(p+76,s.bits===16?64:96); put(p+84,s.bits)
    if (s.bits===16) {put(p+88,0xf800);put(p+92,0x7e0);put(p+96,31)}
    put(p+104,s.caps??0)
    return 0
  }
  function rect(p,s) {
    return p?[get(p)|0,get(p+4)|0,get(p+8)|0,get(p+12)|0]:[0,0,s.w,s.h]
  }
  function create() {
    if (!arg(1)||arg(2)) return reply(invalid,3)
    const id=alloc(4)
    put(id,deviceTable);put(arg(1),id)
    devices.set(id,{refs:1})
    session.event?.('ddraw')
    return reply(0,3)
  }
  function device(slot) {
    const id=arg(0), d=devices.get(id)
    if (!d) throw Error('invalid IDirectDraw')
    switch(slot) {
    case 0: {
      const iid=get(arg(1))
      const match=(iid===0||iid===0x6c14db80)
      if (match) d.refs++
      put(arg(2),match?id:0)
      return reply(match?0:0x80004002,3)
    }
    case 1: return reply(++d.refs,1)
    case 2: if (!--d.refs) devices.delete(id);return reply(d.refs,1)
    case 4: {
      const id=alloc(4)
      put(id,clipTable)
      clippers.set(id,{refs:1})
      put(arg(2),id)
      return reply(0,4)
    }
    case 6: {
      const p=arg(1), flags=get(p+4), caps=get(p+104)
      const w=flags&4?get(p+12):mode.w, h=flags&2?get(p+8):mode.h
      const bits=flags&0x1000?get(p+84):mode.bits
      if (get(p)!==108 || ![8,16].includes(bits) || arg(3)) return reply(unsupported,4)
      if (session.trace) console.log('Surface',w,h,bits,flags.toString(16),caps.toString(16))
      const handle=x.ddCreate(surfaceTable,w,h,bits)
      if (!handle) return reply(0x8007000e,4)
      const pitch=(w*(bits/8)+3)&~3
      surfaces.set(handle,{w,h,bits,caps,pitch})
      if(caps&512) {
        primary=handle
        session.event?.('primary')
      }
      put(arg(2),handle)
      return reply(0,4)
    }
    case 12: return reply(describe(arg(1),{...mode,pitch:(mode.w*2+3)&~3}),2)
    case 16: put(arg(1),60);return reply(0,2)
    case 19: mode={w:1024,h:768,bits:16};return reply(0,1)
    case 20: d.hwnd=arg(1);d.cooperative=arg(2);return reply(0,3)
    case 21:
      if (arg(3)!==16) return reply(unsupported,4)
      mode={w:arg(1),h:arg(2),bits:arg(3)}
      if (d.cooperative&0x10) resize(d.hwnd,mode)
      return reply(0,4)
    case 11: {
      let used=0
      for (const s of surfaces.values()) used+=s.pitch*s.h
      for (const p of [arg(1),arg(2)]) if (p) {
        const size=get(p)
        if (![172,316,364,380].includes(size)) return reply(invalid,3)
        mem.fill(0,p+4,p+size)
        put(p+4,0x40|0x400|0x4000000) // blt, color fill, source color key
        put(p+16,0x200)
        put(p+60,64<<20)
        put(p+64,(64<<20)-used)
      }
      return reply(0,3)
    }
    default: throw Error('unresolved DD!'+slot)
    }
  }
  function copy(id,dst,x0,y0,source,src,area,key) {
    const [l,t,r,b]=area
    // Unkeyed rows are memmoves. Keep clipping, format checks, small spans
    // and locked surfaces on the original guest blitter path.
    const width=r-l, rows=b-t
    if (key===-1 && !dst.locked && !src.locked && dst.bits===src.bits &&
        width>=32 && rows>0 && l>=0 && r<=src.w && t>=0 && b<=src.h &&
        x0>=0 && x0+width<=dst.w && y0>=0 && y0+rows<=dst.h) {
      const bytes=src.bits/8, size=width*bytes
      const start=x.ddPixels(source)+t*src.pitch+l*bytes
      const out=x.ddPixels(id)+y0*dst.pitch+x0*bytes
      if (size===src.pitch && size===dst.pitch) mem.copyWithin(out,start,start+rows*size)
      else {
        const reverse=id===source && y0>t
        for (let i=0;i<rows;i++) {
          const y=reverse?rows-1-i:i, offset=start+y*src.pitch
          mem.copyWithin(out+y*dst.pitch,offset,offset+size)
        }
      }
      return 0
    }
    return x.ddCopy(id,x0,y0,source,...area,key)
  }
  // Both paths use the same guest Lock/Unlock checks and surface flags.
  // Unlocking the primary still goes through presentation and pacing.
  function lock(s,slot,n) {
    const hr=x.ddInvoke(slot,x.stack()+4,n)
    if (!hr) {
      s.locked=slot===25
      if(s.locked)s.exposed=true
    }
    return hr
  }
  function offscreenLock(slot) {
    const id=arg(0)
    if(id===primary)return false
    const s=surfaces.get(id)
    if(!s)throw Error('invalid IDirectDrawSurface')
    const n=slot===25?5:2
    reply(lock(s,slot,n),n)
    return true
  }
  let lastPresented
  async function surface(slot) {
    const id=arg(0), s=surfaces.get(id)
    if (!s) throw Error('invalid IDirectDrawSurface')
    let hr=0,n=1,damage
    switch(slot) {
    case 25: case 32:
      n=slot===25?5:2
      hr=lock(s,slot,n)
      break
    case 0: case 1: case 2:
      n=slot===0?3:1
      hr=x.ddInvoke(slot,x.stack()+4,n)
      if (slot===2 && !hr) {
        surfaces.delete(id)
        if (primary===id) primary=0
      }
      break
    case 5: {
      n=6
      damage=rect(arg(1),s)
      const [l,t,r,b]=damage
      if (arg(4)&0x400) hr=x.ddFill(id,l,t,r,b,get(arg(5)+80))
      else {
        const src=surfaces.get(arg(2))
        if (!src) return reply(invalid,n)
        const a=rect(arg(3),src)
        const key=arg(4)&0x8000?src.key??-1:-1
        if (a[2]-a[0]===r-l && a[3]-a[1]===b-t) hr=copy(id,s,l,t,arg(2),src,a,key)
        else {
          // Nearest-neighbour RGB565 scaling for the skirmish preview.
          if (src.bits!==16 || s.bits!==16 || a[0]<0 || a[1]<0 || a[2]>src.w || a[3]>src.h ||
              a[2]<=a[0] || a[3]<=a[1] || r<=l || b<=t) return reply(unsupported,n)
          const pixels=(i,d)=>new Uint16Array(mem.buffer,mem.byteOffset+x.ddPixels(i),d.pitch*d.h/2)
          const dst=pixels(id,s), source=id===arg(2)?dst.slice():pixels(arg(2),src)
          for (let y=Math.max(t,0);y<Math.min(b,s.h);y++) {
            const row=(a[1]+Math.floor((y-t)*(a[3]-a[1])/(b-t)))*src.pitch/2
            for (let x=Math.max(l,0);x<Math.min(r,s.w);x++) {
              const v=source[row+a[0]+Math.floor((x-l)*(a[2]-a[0])/(r-l))]
              if (v!==key) dst[y*s.pitch/2+x]=v
            }
          }
        }
      }
      break
    }
    case 7: {
      n=6
      const src=surfaces.get(arg(3))
      if (!src) return reply(invalid,n)
      const a=rect(arg(4),src), left=arg(1)|0, top=arg(2)|0
      damage=[left,top,left+a[2]-a[0],top+a[3]-a[1]]
      hr=copy(id,s,left,top,arg(3),src,a,arg(5)&1?src.key??-1:-1)
      break
    }
    case 13: case 18: return reply(0,2)
    case 14: put(arg(1),s.caps);return reply(0,2)
    case 22: return reply(describe(arg(1),s),2)
    case 24: case 27: return reply(0,1)
    case 28:
      if (arg(1)&&!clippers.has(arg(1))) return reply(invalid,2)
      if (s.clipper) s.clipper.refs--
      s.clipper=clippers.get(arg(1))
      if (s.clipper) s.clipper.refs++
      return reply(0,2)
    case 29: s.key=arg(2)?get(arg(2)):-1;return reply(0,3)
    default: throw Error('unresolved DDS!'+slot)
    }
    if (!hr && id===primary && [5,7,32].includes(slot) && session.present) {
      const p=x.ddPixels(id)
      // A successful Lock exposes writable memory. From that point forward
      // the blit rectangle alone cannot prove that other pixels are unchanged.
      const area=s===lastPresented && !s.exposed ? damage : undefined
      await session.present(mem.subarray(p,p+s.pitch*s.h),s,area)
      lastPresented=s
    }
    return reply(hr,n)
  }
  return {create,device,surface,surfaces,offscreenLock,clipper,isPrimary:id=>primary!==0 && id===primary}
}
