import {createLink} from './data-channel.mjs'

// Restrict both descriptions to private host addresses and browser mDNS.
export function localSDP(sdp) {
  let count=0
  const lines=sdp.split(/\r?\n/).filter(line=>{
    if(!/^a=candidate:/i.test(line))return true
    const parts=line.split(/\s+/)
    const address=parts[4]||''
    if(parts[6]!=='typ' || parts[7]!=='host')return false
    if(!/^(?:[a-z0-9-]+\.local|(?:10|127|192\.168|172\.(?:1[6-9]|2\d|3[01])|169\.254)\.[\d.]+|(?:f[cd][\da-f]{2}|fe[89ab][\da-f]):[\da-f:]+|::1)$/i.test(address))return false
    count++
    return true
  })
  if(!count)throw Error('No LAN candidate')
  return lines.join('\r\n')
}

// One offer and one answer, with all candidates gathered locally.
// No STUN, TURN, cloud fallback or directory traffic during play.
export function lanTransport(room,post) {
  return ({game,build,map,onRoom,onState,onEnd,receive})=>{
    const {session,revision}=room
    const players=room.players.slice().sort((a,b)=>Number(b.host)-Number(a.host))
    const seat=players.findIndex(p=>p.me),remote=1-seat
    if(room.build!==build || players.length!==2 || seat<0 || !players[0].host || players[1].host)
      throw Error('Invalid LAN roster')
    const peer=new RTCPeerConnection({iceServers:[]})
    const controller=new AbortController()
    const {signal}=controller
    const deadline=setTimeout(()=>onEnd('timeout'),30000)
    const link=createLink(peer,{session,seat:remote,generation:0},receive,{
      onState(state) {
        if(state==='open')clearTimeout(deadline)
        onState(state,remote)
      }
    })
    async function exchange(op,fields) {
      const response=await post(op,fields,{signal})
      const data=await response.json()
      if(!response.ok || data.room?.session!==session)throw Error('LAN session expired')
      return data.room
    }
    async function publish() {
      await peer.setLocalDescription()
      while(peer.iceGatheringState!=='complete') {
        signal.throwIfAborted()
        await new Promise(resolve=>setTimeout(resolve,50))
      }
      await exchange('signal',{room:room.id,revision,session,sdp:localSDP(peer.localDescription.sdp)})
    }
    async function connect() {
      onRoom({op:'start',scope:{mode:'lan',session,revision},seat,game,build,map,
        players:players.map(p=>({name:p.id}))})
      if(!seat)await publish()
      let current=room
      while(!current.sdp) {
        await new Promise(resolve=>setTimeout(resolve,400))
        current=await exchange('list',{})
      }
      await peer.setRemoteDescription({type:seat?'offer':'answer',sdp:localSDP(current.sdp)})
      if(seat)await publish()
    }
    queueMicrotask(()=>connect().catch(()=>{if(!signal.aborted)onEnd('connection')}))
    return {
      send:(to,bytes)=>to===remote && link.send(bytes),
      close(){clearTimeout(deadline);controller.abort();link.close()}
    }
  }
}
