// A pre-game exchange on the ordered duel channel. No filenames or map data
// are sent to the directory. Persist only verified maps, with local filenames.
import {extension,inspect,mapAction,customModes,importMaps,listMaps} from './maps.mjs'

const chunk=16384,request=1,ready=2

export function transferMap({game,seat,remote=seat?0:1,count=2,campaign,store,key,send,onDone,onError,onProgress}){
  const host=seat===0,id=game==='mental-omega'?'mo':game
  let phase='preparing',open=false,bytes,mode,offset=0,header,verified
  let closed=false
  const timer=setTimeout(fail,90000)
  function close(){
    closed=true
    clearTimeout(timer)
    bytes=null
  }
  function fail(){
    if(closed)return
    close()
    onError('map-transfer')
  }
  function finish(){
    if(closed)return
    Object.assign(campaign,verified)
    close()
    onDone()
  }
  function flush(){
    if(!open || closed)return
    try{
      if(phase==='offer'){
        if(send(remote,header))phase='answer'
      }else if(phase==='ask'){
        if(send(remote,Uint8Array.of(request))){
          phase='receiving'
          onProgress?.('receiving')
        }
      }else if(phase==='ack'){
        if(send(remote,Uint8Array.of(ready)))finish()
      }else if(phase==='sending'){
        while(open && offset<bytes.length){
          const part=bytes.subarray(offset,offset+chunk)
          if(!send(remote,part))return
          offset+=part.length
        }
        if(offset===bytes.length)phase='confirm'
      }
    }catch{fail()}
  }
  function snapshot(info,file){
    return {custom:{path:'duel'+extension(id),digest:info.digest},mode,
      mapFile:file,name:info.name||'Custom map'}
  }
  async function offer(){
    const info=await mapAction(store,id,campaign.custom)
    // OPFS files may become unreadable if edited after the lobby opened.
    const file=new Blob([await info.file.arrayBuffer()])
    if(closed)return
    mode=campaign.mode
    if(!customModes(game,info).includes(mode)||count<info.min||count>info.max||!await key(info.digest,mode))throw Error('Map changed')
    verified=snapshot(info,file)
    if(count===1)return finish()
    bytes=new Uint8Array(await file.arrayBuffer())
    if(closed)return
    header=new Uint8Array(5)
    header[0]=mode==='Standard'?0:mode
    new DataView(header.buffer).setUint32(1,bytes.length)
    phase='offer'
    flush()
  }
  async function verify(file,save=false){
    const info=await inspect(id,file,true)
    if(count<info.min||count>info.max || !customModes(game,info).includes(mode) || !await key(info.digest,mode))
      throw Error('Unexpected map')
    if(closed)return
    if(save){
      const name='shared_'+info.digest.slice(0,16)+extension(id)
      const [result]=await importMaps(store,id,[new File([file],name)])
      if(!result.path && !(await listMaps(store,id)).some(row=>row.digest===info.digest))
        throw Error('Could not store shared map')
      if(closed)return
      onProgress?.('saved')
    }
    verified=snapshot(info,file)
    phase='ack'
    flush()
  }
  async function accept(size){
    if(campaign.custom){
      try{
        const info=await mapAction(store,id,campaign.custom)
        if(info.file.size===size){
          await verify(new Blob([await info.file.arrayBuffer()]))
          return
        }
      }catch{ /* Deleted or replaced after joining. Request the host snapshot. */ }
    }
    if(closed)return
    bytes=new Uint8Array(size)
    phase='ask'
    flush()
  }
  function receive(packet,from){
    if(closed)return
    if(from!==remote || !(packet instanceof Uint8Array))return fail()
    if(phase==='header' && packet.length===5){
      const size=new DataView(packet.buffer,packet.byteOffset,5).getUint32(1)
      mode=packet[0]||'Standard'
      if(!size || size>8*1024*1024)return fail()
      phase='checking'
      accept(size).catch(fail)
    }else if(phase==='answer' && packet.length===1 && packet[0]===request){
      phase='sending'
      onProgress?.('sending')
      flush()
    }else if(phase==='receiving' && packet.length===Math.min(chunk,bytes.length-offset)){
      bytes.set(packet,offset)
      offset+=packet.length
      if(offset===bytes.length){
        phase='checking'
        verify(new Blob([bytes]),true).catch(fail)
      }
    }else if((phase==='answer'||phase==='confirm') && packet.length===1 && packet[0]===ready){
      finish()
    }else fail()
  }
  function state(next,from){
    if(closed || next==='signaling-lost')return
    if(from!==remote || !['open','waiting','connecting','checkpoint','paused'].includes(next))return fail()
    open=next==='open'
    flush()
  }
  if(host)offer().catch(fail)
  else phase='header'
  return {state,receive,close}
}
