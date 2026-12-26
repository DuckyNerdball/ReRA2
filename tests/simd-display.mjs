// Compare the actual linked game module with the browser's JS fallback.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {surfaceUpdates,simdSurface} from '../web/rgb565.mjs'

const code=new WebAssembly.Module(readFileSync(process.argv[2]))
const imports={}
for(const {module,name,kind} of WebAssembly.Module.imports(code)){
  assert.equal(kind,'function')
  ;(imports[module]??={})[name]=()=>{throw Error(name)}
}
const x=new WebAssembly.Instance(code,imports).exports
x._initialize?.()
assert(x.convertPairs && x.rgbaBuffer)
assert.equal(simdSurface(x,641,480),undefined)
assert.equal(simdSurface(x,2560,1440),undefined)
assert.equal(simdSurface({},640,480),undefined)
const start=x.initGuest(0,320)+0x4000000
for(const [w,h,padding] of [[256,256,0],[18,7,4],[2,1,0],[1920,1080,0]]){
  const pitch=2*w+padding
  const bytes=new Uint8Array(x.memory.buffer,start,pitch*h)
  const src=new Uint16Array(bytes.buffer,start,bytes.length/2)
  for(let i=0;i<src.length;i++)src[i]=i
  const expected=new Uint32Array(w*h),reference=surfaceUpdates(w,h,expected)
  const {data,update}=simdSurface(x,w,h)
  const actual=new Uint32Array(data.buffer,data.byteOffset,w*h)
  function compare(area){
    assert.deepEqual(update(bytes,pitch,area),reference(bytes,pitch,area))
    assert.deepEqual(actual,expected)
  }
  compare([1,0,2,1])
  compare()
  for(let k=0;k<8;k++){
    const col=(k*43+1)%w,row=k*131%h
    src[row*pitch/2+col]^=0xffff
    compare([col,row,col+1,row+1])
    compare([w,h,w+1,h+1])
  }
  // Force each subset of changed pixel pairs in an unaligned SIMD group.
  if(w>=12)for(let mask=0;mask<16;mask++){
    for(let pair=0;pair<4;pair++)if(mask>>pair&1)src[2+2*pair]^=0xffff
    compare([2,0,10,1])
  }
  // All pairs differ, including padded rows and scalar tails.
  for(let i=0;i<src.length;i++)src[i]^=0xffff
  compare()
  compare()
  src[0]^=1
  src[(h-1)*pitch/2+w-1]^=2
  compare()
  assert.throws(()=>update(bytes.subarray(4),pitch),RangeError)
  const other=bytes.slice()
  other[0]^=1
  assert.deepEqual(update(other,pitch),[0,0,w,h])
  assert.notEqual(actual[0],expected[0])
  assert.deepEqual(update(bytes,pitch),[0,0,w,h])
  assert.deepEqual(actual,expected)
}
console.log('SIMD display: all RGB565 values, partial updates, stride, size and buffer changes OK')
