// DirectSound v1. Guest lock ranges stay in shared linear memory.
export function sound({x,mem,put,get,arg,alloc,imports,now,session}) {
  const devices=new Map(), buffers=new Map()
  const reply=(v,n)=>x.reply(v,n)
  const invalid=0x80070057
  function table(name,start,count) {
    const p=alloc(count*4)
    for (let i=0;i<count;i++) {
      put(p+4*i,start+4*i)
      imports[start+4*i]=name+'!'+i
    }
    return p
  }
  let deviceTable, bufferTable
  const word=p=>mem[p]+256*mem[p+1]
  function format(p) {
    if (!p) return {channels:2,rate:22050,bits:16,stride:4}
    const channels=word(p+2), rate=get(p+4), bits=word(p+14), stride=word(p+12)
    if (word(p)!==1 || ![1,2].includes(channels)||![8,16].includes(bits)||stride!==channels*bits/8 || !rate)
      throw Error('unsupported PCM format')
    return {channels,rate,bits,stride}
  }
  function create() {
    deviceTable??=table('DS',0x22000,11)
    bufferTable??=table('DSB',0x22100,21)
    const id=alloc(4)
    put(id,deviceTable)
    devices.set(id,{refs:1})
    put(arg(1),id)
    return reply(0,3)
  }
  function device(slot) {
    const id=arg(0), d=devices.get(id)
    switch(slot) {
    case 1: return reply(++d.refs,1)
    case 2: if (!--d.refs) devices.delete(id);return reply(d.refs,1)
    case 3: {
      const p=arg(1), flags=get(p+4), bytes=get(p+8)||(flags&1?65536:0)
      if (!bytes||arg(3)) return reply(invalid,4)
      // In a 32-bit DSBUFFERDESC, +12 is dwReserved and +16 is lpwfxFormat.
      const f=format(get(p+16)), handle=alloc(4), data=alloc(bytes)
      if (!data) return reply(0x8007000e,4)
      put(handle,bufferTable)
      buffers.set(handle,{...f,originalRate:f.rate,refs:1,flags,bytes,data,pos:0,playing:false,volume:0,pan:0})
      put(arg(2),handle)
      return reply(0,4)
    }
    case 4: {
      const p=arg(1)
      if (get(p)!==96) return reply(invalid,2)
      mem.fill(0,p+4,p+96)
      put(p+4,0xf00|0x20|0x1f)
      put(p+8,100);put(p+12,100000);put(p+16,1)
      return reply(0,2)
    }
    case 6: d.hwnd=arg(1);d.level=arg(2);return reply(0,3)
    default: throw Error('unresolved DS!'+slot)
    }
  }
  function update(id,s) {
    if (!s.playing) return
    // The game refills music sectors as the play cursor leaves them.
    // Wall time can run ahead of the audio thread, especially across blur.
    if (s.music && s.loop) {
      const pos=session.musicPosition?.(id)
      if (pos!==undefined) {
        s.pos=pos
        s.start=now()
        return
      }
    }
    const frames=Math.floor((now()-s.start)*s.rate/1000)
    if (!frames) return
    const advance=frames*s.stride
    if (!s.loop && s.pos+advance>=s.bytes) {s.playing=false;s.pos=0}
    else s.pos=(s.pos+advance)%s.bytes
    s.start+=frames*1000/s.rate
  }
  function buffer(slot,thread) {
    const id=arg(0), s=buffers.get(id)
    update(id,s)
    switch(slot) {
    case 1: return reply(++s.refs,1)
    case 2:
      if (!--s.refs) {
        session.audio?.(id,'stop',s)
        buffers.delete(id)
      }
      return reply(s.refs,1)
    case 4:
      if (arg(1)) put(arg(1),s.pos)
      if (arg(2)) put(arg(2),(s.pos+Math.floor(s.rate/100)*s.stride)%s.bytes)
      return reply(0,3)
    case 9: put(arg(1),s.playing?(s.loop?5:1):0);return reply(0,2)
    case 11: {
      const offset=arg(7)&1?(s.pos+Math.floor(s.rate/100)*s.stride)%s.bytes:arg(1)
      const size=arg(7)&2?s.bytes:arg(2)
      if (offset>=s.bytes||size>s.bytes||s.lock) return reply(invalid,8)
      const first=Math.min(s.bytes-offset,size)
      if (size>first && (!arg(5)||!arg(6))) return reply(invalid,8)
      put(arg(3),s.data+offset);put(arg(4),first)
      if (arg(5)) put(arg(5),first<size?s.data:0)
      if (arg(6)) put(arg(6),size-first)
      s.lock=[s.data+offset,first,first<size?s.data:0,size-first]
      return reply(0,8)
    }
    case 12:
      s.music=!!thread?.themePending
      if(thread) thread.themePending=false
      s.loop=!!(arg(3)&1);s.playing=true;s.start=now()
      session.audio?.(id,'play',s,mem.subarray(s.data,s.data+s.bytes))
      return reply(0,4)
    case 13:
      if (arg(1)>=s.bytes) return reply(invalid,2)
      s.pos=arg(1);s.start=now()
      if (s.playing) session.audio?.(id,'seek',s,mem.subarray(s.data,s.data+s.bytes))
      return reply(0,2)
    case 14: Object.assign(s,format(arg(1)));s.originalRate=s.rate;return reply(0,2)
    case 15: s.volume=arg(1)|0;break
    case 16: s.pan=arg(1)|0;break
    case 17: s.rate=arg(1)||s.originalRate;break
    case 18: s.playing=false;session.audio?.(id,'stop',s);return reply(0,1)
    case 19:
      if (!s.lock||s.lock.some((v,i)=>arg(i+1)!==v)) return reply(invalid,5)
      if (s.playing) session.audio?.(id,'update',s,mem.subarray(s.data,s.data+s.bytes))
      s.lock=null
      return reply(0,5)
    case 20: return reply(0,1)
    default: throw Error('unresolved DSB!'+slot)
    }
    if (s.playing) session.audio?.(id,'controls',s)
    return reply(0,2)
  }
  return {create,device,buffer}
}
