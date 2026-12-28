import {createLink} from './data-channel.mjs'

// Restrict both descriptions to private host addresses and browser mDNS.
export function localSDP(sdp,mdnsOnly=false) {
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
    if(parts[6]!=='typ' || parts[7]!=='host')return false
    if(!/^(?:[a-z0-9-]+\.local|(?:10|127|192\.168|172\.(?:1[6-9]|2\d|3[01])|169\.254)\.[\d.]+|(?:f[cd][\da-f]{2}|fe[89ab][\da-f]):[\da-f:]+|::1)$/i.test(address))return false
    count++
    return true
  })
  if(!count)throw Error('No LAN candidate')
  return lines.join('\r\n')
}

// One private offer/answer per host–guest link. Directory requests are
// serialized because the assisted discovery channel supports one pending RPC.
export function lanTransport(room,post) {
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
      const pc=new RTCPeerConnection({iceServers:[]})
      const link=createLink(pc,{session,seat:i,generation:0},receive,{
        onState(state) {
          if(state==='open')opened.add(i)
          if(opened.size===peers.size)clearTimeout(deadline)
          onState(state,i)
        }
      })
      peers.set(i,{pc,link})
    }
    if(!peers.size)clearTimeout(deadline)
    async function exchange(op,fields) {
      const response=await post(op,fields,{signal})
      const data=await response.json()
      if(!response.ok || data.room?.session!==session)throw Error('LAN session expired')
      return data.room
    }
    async function describe(pc) {
      await pc.setLocalDescription()
      while(pc.iceGatheringState!=='complete') {
        signal.throwIfAborted()
        await new Promise(resolve=>setTimeout(resolve,50))
      }
      return localSDP(pc.localDescription.sdp)
    }
    async function connect() {
      signal.throwIfAborted()
      onRoom({op:'start',scope:{mode:'lan',session,revision},seat,game,build,map,
        players:players.map(p=>({name:p.id,displayName:p.name}))})
      const pending=new Map(peers)
      let current=room
      async function publish(i,sdp){
        signal.throwIfAborted()
        current=await exchange('signal',{room:room.id,revision,session,player:players[i].id,sdp})
      }
      if(!seat){
        const offers=await Promise.all([...peers].map(async([i,{pc}])=>[i,await describe(pc)]))
        for(const [i,sdp] of offers)await publish(i,sdp)
      }
      while(pending.size){
        for(const [i,{pc}] of pending){
          const sdp=current.sdps?.[players[i].id]
          if(!sdp)continue
          await pc.setRemoteDescription({type:seat?'offer':'answer',sdp:localSDP(sdp)})
          if(seat)await publish(i,await describe(pc))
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
      send:(to,bytes)=>peers.get(to)?.link.send(bytes)??false,
      close(){clearTimeout(deadline);controller.abort();for(const {link} of peers.values())link.close()}
    }
  }
}
