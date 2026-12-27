// DirectSound loops are mutable. AudioBufferSourceNode snapshots its buffer
// at start, so keep the live PCM and the fractional cursor on the audio thread.
class PcmLoop extends AudioWorkletProcessor {
  constructor({processorOptions:{pcm,channels,bits,rate,pos,reportCursor}}) {
    super()
    this.pcm=pcm
    this.width=bits/8
    this.stride=channels*this.width
    this.frames=Math.floor(pcm.length/this.stride)
    this.cursor=Math.floor(pos/this.stride)%this.frames
    this.step=rate/sampleRate
    this.reportCursor=reportCursor
    this.epoch=0
    this.port.onmessage=({data})=>{
      if(data.stop)this.stopped=true
      else if(data.pcm)this.pcm.set(data.pcm,data.offset)
      else {
        if(data.rate!==undefined)this.step=data.rate/sampleRate
        else this.cursor=Math.floor(data.pos/this.stride)%this.frames
        this.epoch=data.epoch
        this.nextFrame=undefined
      }
    }
  }
  sample(offset){
    const p=this.pcm
    if(this.width===1)return p[offset]/128-1
    return ((p[offset]|p[offset+1]<<8)<<16)/2147483648
  }
  process(_,outputs){
    if(this.stopped)return false
    const out=outputs[0]
    // Anchor the guest to the first quantum actually rendered, including
    // after a seek, a rate change or a discontinuity in the audio clock.
    if(this.reportCursor){
      if(this.nextFrame!==currentFrame)
        this.port.postMessage({frame:currentFrame,cursor:this.cursor,epoch:this.epoch})
      this.nextFrame=currentFrame+out[0].length
    }
    let cursor=this.cursor
    for(let i=0;i<out[0].length;i++){
      const frame=Math.floor(cursor),fraction=cursor-frame
      let a=frame*this.stride,b=frame+1===this.frames?0:a+this.stride
      for(let c=0;c<out.length;c++,a+=this.width,b+=this.width){
        const first=this.sample(a)
        out[c][i]=first+(this.sample(b)-first)*fraction
      }
      cursor+=this.step
      if(cursor>=this.frames)cursor%=this.frames
    }
    this.cursor=cursor
    return true
  }
}
registerProcessor('pcm-loop',PcmLoop)
