// Guest rows may be padded, D9WG takes a byte pitch.
export function primary(gpu,width,height){
    const device_handle=1,resource_handle=2
    const rect=[0,0,width,height]
    gpu.create({device_handle,width,height,hwnd:1,windowed:1,backbuffer_format:22})
    gpu.command('CreateTexture2D',{device_handle,resource_handle,width,height,
        level_count:1,usage:0,format:23,pool:0})
    return async function present(blob,row_pitch){
        if(row_pitch<width*2||blob.byteLength!==height*row_pitch)throw RangeError('RGB565 rows')
        gpu.command('UpdateTexture',{resource_handle,width,height,depth:1,row_pitch,
            slice_pitch:blob.length,data_bytes:blob.length},{blob})
        gpu.command('DDBlt',{device_handle,source_handle:resource_handle,source_rect:rect,destination_rect:rect})
        gpu.command('Present',{device_handle,width,height,hwnd:1})
        await gpu.takePending()
    }
}

export function viewport(w,h,width,height,integer=false){
    if(Math.min(w,h,width,height)<=0)throw RangeError('empty viewport')
    const fit=Math.min(w/width,h/height)
    const scale=integer&&fit>=1?Math.floor(fit):fit
    const dw=Math.round(width*scale),dh=Math.round(height*scale)
    const left=Math.floor((w-dw)/2),top=Math.floor((h-dh)/2)
    return {left,top,width:dw,height:dh,point(x,y){
        if(x<left||x>=left+dw||y<top||y>=top+dh)return null
        return [Math.floor((x-left)*width/dw),Math.floor((y-top)*height/dh)]
    }}
}
