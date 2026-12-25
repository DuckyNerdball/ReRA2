import assert from 'node:assert/strict'
import {expand565} from '../web/rgb565.mjs'

// Original Canvas path, also the baseline for the AOT timing test.
export function scalar(bytes,w,h,pitch,data) {
  for (let y=0,i=0;y<h;y++) for (let p=y*pitch,end=p+w*2;p<end;p+=2) {
    const pixel=bytes[p]|bytes[p+1]<<8
    const r=pixel>>11,g=pixel>>5&63,b=pixel&31
    data[i++]=r<<3|r>>2
    data[i++]=g<<2|g>>4
    data[i++]=b<<3|b>>2
    data[i++]=255
  }
}

for (const [offset,pitch] of [[0,512],[4,520],[1,512],[2,513]]) {
  const bytes=new Uint8Array(offset+pitch*256).subarray(offset)
  const view=new DataView(bytes.buffer,offset)
  for (let p=0;p<65536;p++) view.setUint16((p>>8)*pitch+2*(p&255),p,true)
  const out=new Uint32Array(65536),expected=new Uint8ClampedArray(65536*4)
  scalar(bytes,256,256,pitch,expected)
  expand565(bytes,256,256,pitch,out)
  assert.deepEqual(new Uint8ClampedArray(out.buffer),expected)
}
