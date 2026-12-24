// Decode only the selected BIK range. Compressed bytes and frames stay local.
import {spawn} from 'node:child_process'
import {Readable} from 'node:stream'
import {pipeline} from 'node:stream/promises'

export async function decode(file) {
  const offset=file.tell()
  const header=await file.read(44)
  file.seek(offset)
  if (header.length!==44 || new TextDecoder().decode(header.slice(0,3))!=='BIK')
    throw Error('invalid BIK header')
  const u=new DataView(header.buffer,header.byteOffset,44)
  const [size,frames,,,w,h,rate,divisor,,tracks]=Array.from({length:10},(_,i)=>u.getUint32(4+i*4,true))
  if (offset+size+8>await file.size() || !w||!h||w*h>4096*2160||!frames||!rate||!divisor)
    throw Error('invalid BIK bounds')
  const bytes=w*h*2
  let proc, reader, feed, pending=Buffer.alloc(0), index=0, error=''
  const audio=[]
  async function* compressed() {
    let remaining=size+8
    while (remaining) {
      const part=await file.read(Math.min(remaining,256*1024))
      if (!part.length) throw Error('truncated BIK')
      remaining-=part.length
      yield part
    }
  }
  function start() {
    file.seek(offset)
    const args=['-nostdin','-loglevel','error','-i','pipe:0','-map','0:v:0','-pix_fmt','rgb565le','-f','rawvideo','pipe:1']
    if (tracks) args.push('-map','0:a:0','-ac','2','-ar','44100','-f','s16le','pipe:3')
    proc=spawn('ffmpeg',args,{stdio:['pipe','pipe','pipe','pipe']})
    proc.on('error',e=>{error=e.message})
    proc.stderr.on('data',d=>{error=(error+d).slice(-1024)})
    proc.stdio[3].on('data',d=>audio.push(d))
    feed=pipeline(Readable.from(compressed()),proc.stdin).catch(e=>{if(e.code!=='EPIPE')error=e.message})
    reader=proc.stdout[Symbol.asyncIterator]()
    index=0
    pending=Buffer.alloc(0)
  }
  async function close() {
    if (!proc) return
    const child=proc
    proc=null
    child.kill('SIGKILL')
    await feed
    audio.length=0
  }
  async function frame(n) {
    if (n<=index) await close()
    if (!proc) start()
    const out=Buffer.allocUnsafe(bytes)
    while (index<n) {
      let written=0
      while(written<bytes) {
        if (!pending.length) {
          const chunk=await reader.next()
          if (chunk.done) throw Error('BIK decoder stopped: '+error)
          pending=chunk.value
        }
        const len=Math.min(bytes-written,pending.length)
        pending.copy(out,written,0,len)
        pending=pending.subarray(len)
        written+=len
      }
      index++
    }
    return out
  }
  return {w,h,frames,rate,divisor,frame,close,audio}
}
