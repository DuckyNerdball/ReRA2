import {initialize} from './gpu.mjs'

async function test(){
    const width=3,height=2,device_handle=1
    const gpu=await initialize(new OffscreenCanvas(width,height),{record(){}})
    try {
        gpu.create({device_handle,width,height,hwnd:1,windowed:1,backbuffer_format:22})
        gpu.command('DDBlt',{device_handle,flags:16,fill_color:0xff0000,destination_rect:[0,0,width,height]})
        gpu.command('Present',{device_handle,width,height,hwnd:1})
        await gpu.takePending()
        const {executor:e}=gpu, {device:d}=e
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
            if(rgb.join()!=='255,0,0')throw Error('pixel '+rgb+' '+texture.format)
        }
        buffer.unmap()
        buffer.destroy()
        const result=await gpu.verify()
        if(result.errors.length||!result.stats.presents)throw Error(JSON.stringify(result))
        return {ok:true,format:texture.format,pixels:width*height}
    } finally {gpu.close()}
}
test().then(postMessage.bind(self),error=>postMessage({error:String(error),stack:error.stack?.slice(0,420)}))
