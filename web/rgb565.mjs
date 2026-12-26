// Write RGBA through native 32-bit stores. Guest pixels are little endian.
const little=new Uint8Array(Uint16Array.of(1).buffer)[0]===1
const colors=new Uint32Array(65536)
for (let p=0;p<colors.length;p++) {
  const r=p>>11,g=p>>5&63,b=p&31
  const red=r<<3|r>>2,green=g<<2|g>>4,blue=b<<3|b>>2
  colors[p]=little ? 0xff000000|blue<<16|green<<8|red : red<<24|green<<16|blue<<8|255
}

export function expand565(bytes,w,h,pitch,out) {
  if (pitch<w*2 || bytes.byteLength<pitch*h || out.length!==w*h) throw RangeError('RGB565 size')
  if (little && !((bytes.byteOffset|pitch)&1)) {
    const src=new Uint16Array(bytes.buffer,bytes.byteOffset,pitch*h/2)
    for (let y=0,i=0;y<h;y++) {
      for (let j=y*pitch/2,end=j+w;j<end;j++) out[i++]=colors[src[j]]
    }
  } else {
    for (let y=0,i=0;y<h;y++) {
      for (let j=y*pitch,end=j+w*2;j<end;j+=2) out[i++]=colors[bytes[j]|bytes[j+1]<<8]
    }
  }
}

// Compare adjacent pixel pairs in guest order. Keep a private snapshot because
// the guest can write to the same surface immediately after Present returns.
export function surfaceUpdates(w,h,out) {
  const previous=new Uint32Array(w*h/2)
  let valid=false
  return (bytes,pitch,area)=>{
    if (!little || (bytes.byteOffset|pitch)&3 || w&1) {
      valid=false
      expand565(bytes,w,h,pitch,out)
      return [0,0,w,h]
    }
    if (pitch<w*2 || bytes.byteLength<pitch*h || out.length!==w*h)
      throw RangeError('RGB565 size')
    const current=new Uint32Array(bytes.buffer,bytes.byteOffset,pitch*h/4)
    const width=w/2
    const limited=valid && area
    const x0=limited?Math.max(0,Math.floor(area[0]/2)):0
    const x1=limited?Math.min(width,Math.ceil(area[2]/2)):width
    const y0=limited?Math.max(0,area[1]):0
    const y1=limited?Math.min(h,area[3]):h
    if (x0>=x1 || y0>=y1) return
    let left=width,top=h,right=0,bottom=0
    for (let y=y0;y<y1;y++) {
      const a=y*pitch/4,b=y*width
      let x=x0,end=x1
      if (valid) {
        // Most presents touch only small sprites. Skip eight unchanged
        // pixels per comparison before locating the exact dirty pair.
        while (x+4<=end &&
          ((current[a+x]^previous[b+x]) | (current[a+x+1]^previous[b+x+1]) |
           (current[a+x+2]^previous[b+x+2]) | (current[a+x+3]^previous[b+x+3]))===0) x+=4
        while (x<end && current[a+x]===previous[b+x]) x++
        if (x===end) continue
        while (end>=x+4 &&
          ((current[a+end-1]^previous[b+end-1]) | (current[a+end-2]^previous[b+end-2]) |
           (current[a+end-3]^previous[b+end-3]) | (current[a+end-4]^previous[b+end-4]))===0) end-=4
        while (end>x && current[a+end-1]===previous[b+end-1]) end--
      }
      top=Math.min(top,y)
      bottom=y+1
      left=Math.min(left,x)
      right=Math.max(right,end)
      for (;x<end;x++) {
        const word=current[a+x]
        if (valid && word===previous[b+x]) continue
        previous[b+x]=word
        out[(b+x)*2]=colors[word&65535]
        out[(b+x)*2+1]=colors[word>>>16]
      }
    }
    valid=true
    if (bottom) return [left*2,top,(right-left)*2,bottom-top]
  }
}

// Optional in-module display buffer. Surface ownership, size or alignment
// changes force a full refresh instead of sharing snapshots across guests.
export function simdSurface(x,w,h) {
  if(!little || !x?.rgbaBuffer || w&1 || w<=0 || h<=0 || w*h>1920*1080)return
  const ptr=x.rgbaBuffer(w*h)
  if(!ptr)return
  const data=new Uint8ClampedArray(x.memory.buffer,ptr,w*h*4)
  const out=new Uint32Array(data.buffer,ptr,w*h)
  let valid=false
  function update(bytes,pitch,area) {
    if(bytes.buffer!==data.buffer || (bytes.byteOffset|pitch)&3) {
      valid=false
      expand565(bytes,w,h,pitch,out)
      return [0,0,w,h]
    }
    if(pitch<w*2 || bytes.byteLength<pitch*h)throw RangeError('RGB565 size')
    const rect=valid && area
    const x0=rect?Math.max(0,Math.floor(area[0]/2)):0
    const x1=rect?Math.min(w/2,Math.ceil(area[2]/2)):w/2
    const y0=rect?Math.max(0,Math.floor(area[1])):0
    const y1=rect?Math.min(h,Math.ceil(area[3])):h
    if(!(x0<x1 && y0<y1))return
    const dirty=x.convertPairs(bytes.byteOffset,pitch/4,w/2,x0,y0,x1,y1,!valid)
    valid=true
    if(dirty)return Array.from(new Uint32Array(data.buffer,dirty,4))
  }
  return {data,update}
}
