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

import {surfaceUpdates} from '../web/rgb565.mjs'
for (const w of [5,6,24]) {
  const h=9,pitch=w*2+4
  const src=new Uint8Array(pitch*h)
  const expected=new Uint32Array(w*h),actual=new Uint32Array(w*h)
  const update=surfaceUpdates(w,h,actual)
  assert.deepEqual(update(src,pitch),[0,0,w,h])
  if (!(w&1)) assert.equal(update(src,pitch),undefined)
  for (let n=0;n<src.length;n++) {
    const before=actual.slice()
    src[n]^=n%255+1
    const dirty=update(src,pitch)
    expand565(src,w,h,pitch,expected)
    assert.deepEqual(actual,expected)
    if (!(w&1) && n%pitch>=w*2) assert.equal(dirty,undefined)
    for (let i=0;i<actual.length;i++) if(actual[i]!==before[i]) {
      const [x,y,dx,dy]=dirty
      assert(i%w>=x && i%w<x+dx && Math.floor(i/w)>=y && Math.floor(i/w)<y+dy)
    }
  }
}

// Sparse changes on the same row with an unchanged interior and padded stride.
{
  const w=70,h=3,pitch=144
  const bytes=new Uint8Array(pitch*h), words=new Uint16Array(bytes.buffer)
  const out=new Uint32Array(w*h), expected=new Uint32Array(w*h)
  const update=surfaceUpdates(w,h,out)
  bytes.fill(255)
  update(bytes,pitch)
  for(const [left,right] of [[1,68],[15,48],[17,49],[32,33],[0,69]]) {
    words[pitch/2+left]^=0x7fff
    words[pitch/2+right]^=0x8000
    const area=[left,1,right+1,2]
    assert.deepEqual(update(bytes,pitch,area),[left&~1,1,(right|1)+1-(left&~1),1])
    expand565(bytes,w,h,pitch,expected)
    assert.deepEqual(out,expected)
    assert.equal(update(bytes,pitch),undefined)
  }
}
