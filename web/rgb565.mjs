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
