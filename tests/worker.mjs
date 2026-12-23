import {Files,browserStore,preferences} from './files.mjs'
import {initialize} from './gpu.mjs'

import {primary,viewport} from './primary.mjs'

async function test(){
    const store = await browserStore()
    await preferences(store, {music:0})
    const files = new Files('yuri', [], store)
    await (await files.open('save/test.sav','w')).write(Uint8Array.of(42))
    const reopened = await browserStore()
    const fs = new Files('yuri', [], reopened)
    if ((await preferences(reopened)).music !== 0 ||
        (await fs.find('SAVE/*.SAV')).length !== 1 ||
        (await (await fs.open('save/test.sav')).read(1))[0] !== 42)
        throw Error('OPFS persistence')
    const width=3,height=2,device_handle=1
    const gpu=await initialize(new OffscreenCanvas(width,height),{record(){}})
    try {
        const v=viewport(640,360,800,600,true)
        if(v.left!==80||v.point(79,0)||v.point(320,180).join()!=='400,300')throw Error('viewport')
        const module=await WebAssembly.compile(await (await fetch('/surface.wasm')).arrayBuffer())
        const w=(await WebAssembly.instantiate(module,{wasi_snapshot_preview1:{proc_exit(){throw Error('exit')}},
            env:{emscripten_notify_memory_growth(){}}})).exports
        w._initialize?.()
        const present=primary(gpu,width,height)
        const {executor:e}=gpu, {device:d}=e
        for(const expected of [[0xf800,0x07e0,0x001f,0xffff,0,0xc3ab],
                               [0x07e0,0x07e0,0x001f,0x07e0,0x07e0,0xc3ab]]){
            const addr=w.fixture()
            if(!addr)throw Error('guest surface creation failed')
            const desc=new Uint32Array(w.memory.buffer,addr,27)
            const pixels=new Uint16Array(w.memory.buffer,desc[9],8)
            await present(new Uint8Array(pixels.buffer,pixels.byteOffset,pixels.byteLength),desc[4])
            const texture=e.ensureBackBufferTexture(width,height,e.devices.get(device_handle))
            const buffer=d.createBuffer({size:256*height,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ})
            const encoder=d.createCommandEncoder()
            encoder.copyTextureToBuffer({texture},{buffer,bytesPerRow:256},[width,height])
            d.queue.submit([encoder.finish()])
            await buffer.mapAsync(GPUMapMode.READ)
            const bytes=new Uint8Array(buffer.getMappedRange())
            for(let y=0;y<height;y++)for(let x=0;x<width;x++){
                const p=256*y+x*4
                const rgb=Array.from(bytes.slice(p,p+3))
                if(texture.format.startsWith('bgra'))rgb.reverse()
                const a=expected[y*width+x]
                if(pixels[y*4+x]!==a)throw Error('shadow mismatch')
                const r=a>>11,g=(a>>5)&63,b=a&31
                const ref=[r<<3|r>>2,g<<2|g>>4,b<<3|b>>2]
                if(rgb.join()!==ref.join())throw Error('pixel '+rgb+' expected '+ref)
            }
            buffer.unmap()
            buffer.destroy()
        }
        const result=await gpu.verify()
        if(result.errors.length||result.stats.presents!==2)throw Error(JSON.stringify(result))
        return {ok:true,presents:result.stats.presents,pixels:2*width*height}
    } finally {gpu.close()}
}
test().then(postMessage.bind(self),error=>postMessage({error:String(error),stack:error.stack?.slice(0,420)}))
