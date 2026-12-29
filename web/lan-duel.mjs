import {createLink,selectedPath} from './data-channel.mjs'

// Public mappings are restricted to a second, same-egress WebRTC attempt.
export function lanPeer(stun=false) {
  return new RTCPeerConnection({iceServers:stun?[{urls:'stun:stun.cloudflare.com:3478'}]:[]})
}

export async function gatherLAN(pc,alive,mdnsOnly=false,stun=false) {
  await pc.setLocalDescription()
  // Don't wait for every interface to time out once a mapping is available.
  const end=performance.now()+5000
  while(pc.iceGatheringState!=='complete'&&performance.now()<end){
    if(!alive())throw Error('LAN connection closed')
    if(stun&&/ typ srflx\b/.test(pc.localDescription.sdp))break
    await new Promise(resolve=>setTimeout(resolve,50))
  }
  return localSDP(pc.localDescription.sdp,mdnsOnly,stun)
}

export function localSDP(sdp,mdnsOnly=false,stun=false) {
  let count=0
  const lines=sdp.split(/\r?\n/).filter(line=>{
    if(mdnsOnly && /^(?:c=|o=|a=remote-candidates:|a=rtcp:)/i.test(line))
      return line==='c=IN IP4 0.0.0.0'||/^o=- \d+ \d+ IN IP4 127\.0\.0\.1$/.test(line)
    if(!/^a=candidate:/i.test(line))return true
    const parts=line.split(/\s+/)
    const address=parts[4]||''
    if(mdnsOnly && (parts[2]?.toLowerCase()!=='udp' ||
       !/^[a-f\d]{8}(?:-[a-f\d]{4}){3}-[a-f\d]{12}\.local$/i.test(address) ||
       / (?:raddr|rport) /i.test(line)))return false
    if(stun&&!mdnsOnly&&/^a=candidate:\S+ 1 udp \d+ [a-f\d.:]+ \d+ typ srflx(?: |$)/i.test(line)){
      if(/ typ (relay|prflx)\b/i.test(line))return false
      count++
      return true
    }
    if(parts[6]!=='typ' || parts[7]!=='host')return false
    if(!/^(?:[a-z0-9-]+\.local|(?:10|127|192\.168|172\.(?:1[6-9]|2\d|3[01])|169\.254)\.[\d.]+|(?:f[cd][\da-f]{2}|fe[89ab][\da-f]):[\da-f:]+|::1)$/i.test(address))return false
    count++
    return true
  })
  if(!count)throw Error('No LAN candidate')
  return lines.join('\r\n')
}

// A guest may supply a trusted host IP if the OS cannot resolve .local.
// Apply it only to the received description. Never send the hint to discovery.
export function remoteLAN(sdp,mdnsOnly,stun,ip){
  const filtered=localSDP(sdp,mdnsOnly,stun)
  if(!ip)return filtered
  if(!/^(?:10\.|192\.168\.|172\.(?:1[6-9]|2\d|3[01])\.)/.test(ip)||
    ip.split('.').length!==4||ip.split('.').some(v=>!/^\d{1,3}$/.test(v)||Number(v)>255))
    throw Error('Private IPv4 required')
  return filtered.replace(/^(a=candidate:\S+ 1 udp \d+ )[a-z0-9-]+\.local /gmi,(_,prefix)=>prefix+ip+' ')
}

// MessagePorts are ordered but have no bufferedAmount. Bound the number of
// bytes in flight so a large map cannot flood a slow or background window.
function tabLink(port,seat,receive,state){
  let closed=false,waiting=false,buffered=0
  function close(){
    if(closed)return
    closed=true
    window.removeEventListener('pagehide',close)
    port.postMessage(null)
    port.close()
    state('closed')
  }
  window.addEventListener('pagehide',close)
  port.addEventListener('close',close)
  port.onmessageerror=close
  port.onmessage=({data})=>{
    if(closed)return
    if(Number.isInteger(data)&&data>0&&data<=buffered){
      buffered-=data
      if(waiting&&buffered<=64*1024){
        waiting=false
        state('open')
      }
    }else if(data instanceof Uint8Array && data.length && data.length<=256*1024){
      port.postMessage(data.length)
      receive(data,seat)
    }else close()
  }
  return {close,send(bytes){
    if(closed||waiting)return false
    if(!(bytes instanceof Uint8Array)||!bytes.length||bytes.length>256*1024)throw RangeError('invalid channel payload')
    // Map chunks can be views into the entire file.
    const payload=bytes.slice()
    port.postMessage(payload,[payload.buffer])
    buffered+=bytes.length
    if(buffered>=256*1024){
      waiting=true
      state('waiting')
    }
    return true
  }}
}

// One private offer/answer per network link. Directory requests are
// serialized because the assisted discovery channel supports one pending RPC.
export function lanTransport(room,post,takePort,hostIP) {
  return ({game,build,map,onRoom,onState,onEnd,receive})=>{
    const {session,revision}=room
    const players=room.players.slice().sort((a,b)=>Number(b.host)-Number(a.host))
    const seat=players.findIndex(p=>p.me)
    if(room.build!==build || players.length>8 || seat<0 || !players[0].host ||
       players.slice(1).some(p=>p.host) || new Set(players.map(p=>p.id)).size!==players.length)
      throw Error('Invalid LAN roster')
    const controller=new AbortController()
    const {signal}=controller
    const peers=new Map(),opened=new Set()
    const deadline=setTimeout(()=>onEnd('timeout'),30000)
    for(let i=0;i<players.length;i++){
      if(i===seat || (seat && i))continue
      const state=next=>{
        if(next==='open')opened.add(i)
        if(opened.size===peers.size)clearTimeout(deadline)
        onState(next,i)
      }
      const port=takePort?.(session,players[i].id)
      if(port)peers.set(i,{link:tabLink(port,i,receive,state),state})
      else {
        const stun=!!takePort&&room.stunPeers?.includes(players[i].id)===true
        const pc=lanPeer(stun)
        const link=createLink(pc,{session,seat:i,generation:0},receive,{onState:state})
        peers.set(i,{pc,link,stun,ip:room.creator===players[i].id?hostIP:null})
      }
    }
    if(!peers.size)clearTimeout(deadline)
    async function exchange(op,fields) {
      const response=await post(op,fields,{signal})
      const data=await response.json()
      if(!response.ok || data.room?.session!==session)throw Error('LAN session expired')
      return data.room
    }
    const describe=({pc,stun})=>gatherLAN(pc,()=>!signal.aborted,false,stun)
    async function connect() {
      signal.throwIfAborted()
      onRoom({op:'start',scope:{mode:'lan',session,revision},seat,game,build,map,options:room.options,
        players:players.map(p=>({name:p.id,displayName:p.name}))})
      const pending=new Map()
      for(const [i,peer] of peers){
        if(peer.pc)pending.set(i,peer)
        else peer.state('open')
      }
      let current=room
      async function publish(i,sdp){
        signal.throwIfAborted()
        current=await exchange('signal',{room:room.id,revision,session,player:players[i].id,sdp})
      }
      if(!seat){
        const offers=await Promise.all([...pending].map(async([i,peer])=>[i,await describe(peer)]))
        for(const [i,sdp] of offers)await publish(i,sdp)
      }
      while(pending.size){
        for(const [i,peer] of pending){
          const {pc,stun,ip}=peer
          const sdp=current.sdps?.[players[i].id]
          if(!sdp)continue
          await pc.setRemoteDescription({type:seat?'offer':'answer',sdp:remoteLAN(sdp,false,stun,ip)})
          if(seat)await publish(i,await describe(peer))
          pending.delete(i)
        }
        if(!pending.size)break
        await new Promise(resolve=>setTimeout(resolve,400))
        signal.throwIfAborted()
        current=await exchange('list',{})
      }
    }
    queueMicrotask(()=>connect().catch(()=>{if(!signal.aborted)onEnd('connection')}))
    return {
      stats:()=>Promise.all([...peers.values()].map(({pc})=>pc?selectedPath(pc):{localType:'tab',remoteType:'tab'})),
      send:(to,bytes)=>peers.get(to)?.link.send(bytes)??false,
      close(){clearTimeout(deadline);controller.abort();for(const {link} of peers.values())link.close()}
    }
  }
}
