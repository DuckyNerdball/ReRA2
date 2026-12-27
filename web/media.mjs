// Bind before creating the guest, from a user gesture. The AudioContext
// belongs to this session, so suspending it cannot pause another instance.
function pcmBuffer(context,{channels,bits,rate,pcm}) {
  const stride=channels*(bits/8)
  const frames=Math.floor(pcm.byteLength/stride)
  if (!frames) throw Error('empty audio buffer')
  const output=context.createBuffer(channels,frames,rate)
  const samples=new DataView(pcm.buffer,pcm.byteOffset,frames*stride)
  for (let channel=0;channel<channels;channel++) {
    const plane=output.getChannelData(channel)
    let offset=channel*(bits/8)
    for (let i=0;i<frames;i++,offset+=stride) {
      plane[i]=bits===16 ? samples.getInt16(offset,true)/32768 : samples.getUint8(offset)/128-1
    }
  }
  return output
}

export function bindMedia(session,context,page=window) {
  const voices=new Map(), movies=new Map()
  let canStream=false
  // Local HTTP on a LAN may not provide worklets. Keep the one-shot player
  // available there, and on hosts where an older offline cache lacks the module.
  session.audioReady=context.audioWorklet?.addModule(new URL('./pcm-loop.mjs',import.meta.url))
    .then(()=>{canStream=true},error=>console.warn('PCM worklet unavailable',error))
  const clock=session.now??(()=>performance.now())
  let paused, elapsed=0, wake, closed=false
  function focus() {
    const active=!page.document.hidden && page.document.hasFocus()
    if (active===(paused===undefined)) return
    if (!active) {
      paused=clock()
      session.keys?.clear()
      // A peer waiting on our input cannot follow a local focus pause.
      if(!session.sync)session.foreground=new Promise(resolve=>{wake=resolve})
      return context.suspend()
    }
    elapsed+=clock()-paused
    paused=undefined
    delete session.foreground
    wake?.()
    return context.resume()
  }
  let music=1,effects=1
  function setVolumes(settings) {
    music=settings.music/100
    effects=settings.effects/100
    for(const v of voices.values()) controls(v,v.state)
    for(const m of movies.values()) m.gain.gain.value=m.volume*effects
  }
  function resetCursor(v,s,change) {
    v.anchor=undefined
    v.played=s.pos
    v.src.port.postMessage({...change,epoch:++v.epoch})
  }
  function controls(v,s) {
    v.state=s
    v.gain.gain.value=s.volume<=-10000?0:(s.music?music:effects)*10**(Math.min(0,s.volume)/2000)
    v.pan.pan.value=Math.sign(s.pan)*(1-10**(-Math.abs(s.pan)/2000))
    if(v.stream){
      if(v.rate!==s.rate)resetCursor(v,s,{rate:s.rate})
      v.rate=s.rate
    }else v.src.playbackRate.value=s.rate/v.src.buffer.sampleRate
  }
  function audio(id,op,s,pcm) {
    const old=voices.get(id)
    if (op==='controls') {
      if (old) controls(old,s)
      return
    }
    if(old?.stream && op==='seek'){
      resetCursor(old,s,{pos:s.pos})
      return
    }
    if(old?.stream && op==='update'){
      // Unlock may wrap around the end of the ring. Copy only the written
      // ranges before guest memory can be reused, never transfer its backing store.
      for(let i=0;i<4;i+=2){
        const offset=s.lock[i]-s.data,length=s.lock[i+1]
        if(!length)continue
        const part=new Uint8Array(pcm.subarray(offset,offset+length))
        old.src.port.postMessage({offset,pcm:part},[part.buffer])
      }
      return
    }
    if (old) {
      voices.delete(id)
      if(old.stream){
        old.src.port.postMessage({stop:true})
        old.src.disconnect()
        old.src.port.close()
      }else old.src.stop()
    }
    if (op==='stop') return
    const stream=s.loop && canStream && pcm.length>=s.stride
    const src=stream?new AudioWorkletNode(context,'pcm-loop',{
      numberOfInputs:0,numberOfOutputs:1,outputChannelCount:[s.channels],
      processorOptions:{pcm:new Uint8Array(pcm),channels:s.channels,bits:s.bits,rate:s.rate,pos:s.pos,
        reportCursor:s.music}
    }):context.createBufferSource()
    const v={src,stream,rate:s.rate,gain:context.createGain(),pan:context.createStereoPanner(),epoch:0}
    if(stream && s.music){
      v.played=s.pos
      src.port.onmessage=({data})=>{
        if(data.epoch===v.epoch)v.anchor=data
      }
    }
    if(!stream){
      src.buffer=pcmBuffer(context,{...s,rate:s.originalRate,pcm})
      src.loop=s.loop
    }
    controls(v,s)
    src.connect(v.gain).connect(v.pan).connect(context.destination)
    voices.set(id,v)
    if(stream)return
    src.onended=()=>{if (voices.get(id)===v) voices.delete(id)}
    src.start(0,Math.floor(s.pos/s.stride)/s.originalRate)
  }
  function enqueue(m,buffer,offset=0) {
    if (m.pending) {
      m.pending.push({buffer,offset})
      return
    }
    const src=context.createBufferSource()
    src.buffer=buffer
    src.connect(m.gain)
    m.next=Math.max(m.next,context.currentTime)
    m.sources.set(src,{buffer,offset,start:m.next})
    src.onended=()=>m.sources.delete(src)
    src.start(m.next,offset)
    m.next+=buffer.duration-offset
  }
  function movie(id,op,value) {
    const m=movies.get(id)
    if (!m) return
    if (op==='volume') {m.volume=value/32768;m.gain.gain.value=m.volume*effects}
    else if (op==='pause') {
      if (m.pending) return
      m.pending=[]
      for (const [src,item] of m.sources) {
        const offset=item.offset+Math.max(0,context.currentTime-item.start)
        if (offset<item.buffer.duration) m.pending.push({buffer:item.buffer,offset})
        src.stop()
      }
      m.sources.clear()
      m.next=0
    } else if (op==='resume') {
      const queue=m.pending??[]
      delete m.pending
      for (const {buffer,offset} of queue) enqueue(m,buffer,offset)
    } else {
      movies.delete(id)
      for (const src of m.sources.keys()) src.stop()
      m.gain.disconnect()
    }
  }
  function pcm(chunks,volume,id) {
    if (!movies.has(id)) {
      const gain=context.createGain()
      gain.connect(context.destination)
      movies.set(id,{gain,next:0,sources:new Map(),carry:new Uint8Array()})
    }
    const m=movies.get(id)
    movie(id,'volume',volume)
    for (let part of chunks) {
      // A decoder pipe can split a stereo sample at any byte.
      if (m.carry.length) {
        const joined=new Uint8Array(m.carry.length+part.length)
        joined.set(m.carry)
        joined.set(part,m.carry.length)
        part=joined
      }
      const len=part.length-part.length%4
      m.carry=part.subarray(len)
      if (len) enqueue(m,pcmBuffer(context,{channels:2,rate:44100,bits:16,pcm:part.subarray(0,len)}))
    }
  }
  // Both frame counters use the audio render clock. Message delivery can
  // lag during loading, so advance from the anchor even between reports.
  session.musicPosition=id=>{
    const v=voices.get(id)
    if(!v?.anchor)return v?.played
    const {frame,cursor}=v.anchor, {bytes,stride}=v.state
    const elapsed=Math.max(0,Math.round(context.currentTime*context.sampleRate)-frame)
    const pos=Math.floor(cursor+elapsed*v.rate/context.sampleRate)
    return (pos%Math.floor(bytes/stride))*stride
  }
  Object.assign(session,{audio,movie,pcm,setVolumes,now:session.sync?clock:t=> (paused??clock(t))-elapsed})
  page.addEventListener('blur',focus)
  page.addEventListener('focus',focus)
  page.document.addEventListener('visibilitychange',focus)
  focus()
  if (paused===undefined) context.resume()
  return async function close() {
    if (closed) return
    closed=true
    page.removeEventListener('blur',focus)
    page.removeEventListener('focus',focus)
    page.document.removeEventListener('visibilitychange',focus)
    for (const id of voices.keys()) audio(id,'stop')
    for (const id of movies.keys()) movie(id,'stop')
    delete session.audio
    delete session.musicPosition
    delete session.movie
    delete session.pcm
    delete session.foreground
    session.now=clock
    wake?.()
    await context.close()
  }
}
