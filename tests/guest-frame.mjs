import {initialize} from './gpu.mjs'
import {primary} from './primary.mjs'

async function verify() {
  const frame=new Uint8Array(await (await fetch('/guest.rgb565')).arrayBuffer())
  const [w,h]=frame.length===1024*768*2?[1024,768]:[800,600]
  const pitch=w*2,row=Math.ceil(w*4/256)*256
  const gpu=await initialize(new OffscreenCanvas(w,h),{record(){}})
  try {
    await primary(gpu,w,h)(frame,pitch)
    const e=gpu.executor, d=e.device
    const texture=e.ensureBackBufferTexture(w,h,e.devices.get(1))
    const buffer=d.createBuffer({size:row*h,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ})
    const encoder=d.createCommandEncoder()
    encoder.copyTextureToBuffer({texture},{buffer,bytesPerRow:row},[w,h])
    d.queue.submit([encoder.finish()])
    await buffer.mapAsync(GPUMapMode.READ)
    const bytes=new Uint8Array(buffer.getMappedRange()), bgra=texture.format.startsWith('bgra')
    const pixels=new Uint16Array(frame.buffer)
    for(let y=0;y<h;y++) for(let x=0;x<w;x++) {
      const p=y*row+x*4, color=pixels[y*w+x]
      const r=color>>11,g=color>>5&63,b=color&31
      if(bytes[p+(bgra?2:0)]!==(r<<3|r>>2) || bytes[p+1]!==(g<<2|g>>4) ||
         bytes[p+(bgra?0:2)]!==(b<<3|b>>2)) throw Error('Mismatch at '+x+','+y)
    }
    buffer.unmap()
    buffer.destroy()
    const {stats,errors}=await gpu.verify()
    return {ok:!errors.length&&stats.presents===1,pixels:w*h,errors}
  } finally {gpu.close()}
}
verify().then(postMessage.bind(self),error=>postMessage({error:String(error)}))
