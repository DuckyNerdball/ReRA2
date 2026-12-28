import {encode,protocolVersion} from './protocol.mjs'
import {createLink} from './data-channel.mjs'

// One pair per started room. Only the host requests replacement credentials.
// The caller owns membership, signaling availability and the frame checkpoint.
export function onlineLink({scope,local,seat,signal,eligible,receive,checkpoint,pairing,onState=()=>{},
  timeout=12000,grace=5000,openPeer=config=>new RTCPeerConnection(config)}) {
  const {mode,session,revision}=scope
  if (mode!=='online' || ![local,seat].every(i=>Number.isInteger(i)&&i>=0&&i<8) ||
      (local===0)===(seat===0) || !session || !Number.isSafeInteger(revision) ||
      !(timeout>0 && grace>0)) throw Error('invalid online pair')
  const host=local===0
  const proofScope=['internet',session,revision,host?seat:local]
  const stun={iceTransportPolicy:'all',iceServers:[{urls:'stun:stun.cloudflare.com:3478'}]}
  let current,closed=false,state='connecting',queue=Promise.resolve()
  function notify(next) {
    if(state===next)return
    state=next
    onState(next,seat)
  }
  function stop(p) {
    clearTimeout(p.timer)
    clearTimeout(p.renew)
    clearTimeout(p.probe)
    p.peer.onicecandidate=p.peer.oniceconnectionstatechange=null
    p.link.close()
  }
  function close(reason='closed') {
    if(closed)return
    closed=true
    if(current)stop(current)
    notify(reason)
  }
  const live=p=>!closed && p===current
  function transmit(p,op,extra) {
    if(!live(p))return
    if(!eligible())return close('signaling-lost')
    signal({op,revision,to:seat,generation:p.generation,...extra})
  }
  function fallback(p,reason) {
    if(!live(p)||p.pending)return
    if(p.localOnly&&!p.opened&&host&&p.described)return startStun(p)
    if(p.relay && reason!=='renew')return close('relay-failed')
    if(!eligible())return close('signaling-lost')
    if(!p.described && host)return close('description-failed')
    p.pending=true
    clearTimeout(p.probe)
    clearTimeout(p.timer)
    p.timer=setTimeout(()=>{if(live(p))close('relay-timeout')},timeout*2)
    // A renewal reuses the live ordered channel. Do not discard in-flight frames.
    p.renewing=reason==='renew'
    if(!p.renewing)notify('paused')
    if(host) {
      try { transmit(p,'relay',{reason}) } catch { close('signaling-lost') }
    }
  }
  function transition(p,next) {
    if(!live(p)||p.pending)return
    if(next==='open'||next==='waiting') {
      clearTimeout(p.probe)
      p.opened??=performance.now()
      clearTimeout(p.timer)
      if(!p.checkpoint)return notify(next)
      if(!p.expected) {
        notify('checkpoint')
        try {
          const body=checkpoint()
          const digest=seat=>encode({v:protocolVersion,scope,seat,type:'digest',body})
          p.expected=digest(seat)
          if(!p.link.send(digest(local)))return close('checkpoint-failed')
        } catch { return close('checkpoint-failed') }
      }
      p.timer=setTimeout(()=>{if(live(p))close('checkpoint-timeout')},timeout)
    } else if(next==='disconnected') {
      clearTimeout(p.timer)
      p.timer=setTimeout(()=>fallback(p,'timeout'),grace)
      notify('paused')
    } else if(next==='closed') {
      if((p.localOnly&&!p.opened) || p.failed || p.peer.iceConnectionState==='failed')fallback(p,'failed')
      else if(!host && eligible()) {
        // A replacement may close SCTP before its offer reaches this peer.
        clearTimeout(p.timer)
        notify('paused')
        p.timer=setTimeout(()=>{if(live(p))close('closed')},grace)
      } else close('closed')
    }
  }
  // ICE restart preserves the SCTP association and its reliable stream.
  function restart(p,config,generation){
    clearTimeout(p.probe)
    p.peer.setConfiguration(config)
    p.localOnly=false
    p.generation=generation
    p.described=false
    p.buffer=[]
  }
  function startStun(p){
    if(!live(p)||!p.localOnly||p.opened||p.pending)return
    queue=queue.then(async()=>{
      if(!live(p)||!p.localOnly||p.opened||p.pending)return
      if(p.failed||p.link.state==='closed'||p.remoteSet===undefined)return begin(p.generation+1)
      restart(p,stun,p.generation+1)
      await describe(p,true)
    }).catch(()=>close('description-failed'))
  }
  async function describe(p,restarting=false) {
    await p.peer.setLocalDescription(restarting?await p.peer.createOffer({iceRestart:true}):undefined)
    // Include host ports in the signed offer. Late candidates still trickle.
    if(host&&p.localOnly){
      const until=performance.now()+600
      while(live(p)&&p.peer.iceGatheringState!=='complete'&&performance.now()<until)
        await new Promise(resolve=>setTimeout(resolve,25))
    }
    if(!live(p)||p.pending)return
    const {type,sdp}=p.peer.localDescription
    const value=host&&p.localOnly?await pairing.signHost(proofScope,sdp):sdp
    if(!live(p)||p.pending)return
    p.described=true
    transmit(p,type,{value})
    for(const value of p.buffer)transmit(p,'ice',{value})
    p.buffer=[]
  }
  async function begin(generation,servers,ttl) {
    const old=current
    const relay=!!servers
    const localOnly=!!pairing&&!relay&&generation===0
    const config=relay?{iceTransportPolicy:'relay',iceServers:servers}:localOnly?{iceServers:[]}:stun
    if(relay&&old?.relay&&old.opened){
      restart(old,config,generation)
      old.pending=old.renewing=false
      clearTimeout(old.timer)
      if(host){
        old.renew=setTimeout(()=>fallback(old,'renew'),(ttl-60)*1000)
        await describe(old,true)
        old.timer=setTimeout(()=>close('relay-timeout'),timeout)
      }
      return
    }
    const peer=openPeer(config)
    const p={peer,generation,relay,localOnly,buffer:[],start:performance.now(),checkpoint:relay}
    current=p
    if(old)stop(old)
    p.link=createLink(peer,{session,seat,generation},(bytes,from)=>{
      if(!live(p)||(p.pending&&!p.renewing))return
      if(!p.checkpoint)return receive(bytes,from)
      if(bytes.length!==p.expected?.length||bytes.some((v,i)=>p.expected[i]!==v))
        return close('checkpoint-mismatch')
      clearTimeout(p.timer)
      p.checkpoint=false
      notify(p.link.state)
    },{onState:next=>transition(p,next)})
    p.timer=setTimeout(()=>fallback(p,'timeout'),timeout)
    if(relay && host)p.renew=setTimeout(()=>fallback(p,'renew'),(ttl-60)*1000)
    peer.oniceconnectionstatechange=()=>{
      if(peer.iceConnectionState==='failed') {
        p.failed=true
        fallback(p,'failed')
      }
    }
    peer.onicecandidate=({candidate:c})=>{
      if(!c||!live(p)||p.pending)return
      const {candidate,sdpMid,sdpMLineIndex}=c
      const value={candidate,sdpMid,sdpMLineIndex}
      if(!p.described)p.buffer.push(value)
      else try { transmit(p,'ice',{value}) } catch { close('signaling-lost') }
    }
    notify('connecting')
    if(host)await describe(p)
  }
  async function accept(m) {
    const p=current
    if(closed || m.session!==session || m.revision!==revision || m.seat!==seat)return false
    if(m.op==='relay' || m.op==='relay-error') {
      if(m.generation!==p.generation+1 || (host&&!p.pending))return false
      if(m.op==='relay-error'|| !eligible())return close(m.reason==='budget'?'relay-budget':'relay-denied')
      if(!Number.isInteger(m.ttl)||m.ttl<120||m.ttl>86400||
        !Array.isArray(m.iceServers)||!m.iceServers.length||
        !m.iceServers.every(s=>s.username&&s.credential&&[s.urls].flat().length &&
          [s.urls].flat().every(u=>/^turns?:turn\.cloudflare\.com:\d+(\?transport=(udp|tcp))?$/.test(u))))
        return close('invalid-relay')
      await begin(m.generation,m.iceServers,m.ttl)
      return true
    }
    if(!host&&p.localOnly&&m.op==='offer'&&m.generation===p.generation+1){
      if(p.pending||p.failed||p.link.state==='closed'||p.remoteSet===undefined){
        await begin(m.generation)
        return accept(m)
      }
      restart(p,stun,m.generation)
    }
    if(p.pending)return false
    if(m.generation!==p.generation)return false
    if(m.op==='ice'&&p.remoteSet===p.generation)await p.peer.addIceCandidate(m.value)
    else if(m.op===(host?'answer':'offer')&&p.remoteSet!==p.generation) {
      await p.peer.setRemoteDescription({type:m.op,sdp:m.value})
      p.remoteSet=p.generation
      if(!host)await describe(p)
      if(p.relay&&p.opened)clearTimeout(p.timer)
      if(p.localOnly&&!p.opened){
        if(host)p.probe=setTimeout(()=>startStun(p),2400)
        else {
          const ip=await pairing.pairedIP(proofScope,m.value)
          if(ip&&live(p)&&!p.opened)p.probe=setTimeout(()=>pairing.tryPaired(p.peer,m.value,ip,
            ()=>live(p)&&!p.opened&&p.localOnly&&!p.pending),800)
        }
      }
    } else return false
    return true
  }
  queue=begin(0).catch(()=>close('description-failed'))
  return {
    handle(m) {
      queue=queue.then(()=>accept(m)).catch(()=>{close('signaling-error');return false})
      return queue
    },
    send(bytes){return state==='open'&&current.link.send(bytes)},
    async stats() {
      const p=current
      if(closed)return
      const stats=await p.peer.getStats()
      if(!live(p))return
      const transport=[...stats.values()].find(s=>s.type==='transport'&&s.selectedCandidatePairId)
      const pair=stats.get(transport?.selectedCandidatePairId)
      if(!pair)return
      const localType=stats.get(pair.localCandidateId)?.candidateType
      const remoteType=stats.get(pair.remoteCandidateId)?.candidateType
      return {seat,generation:p.generation,localType,remoteType,
        setupMs:p.opened===undefined?undefined:p.opened-p.start,sent:pair.bytesSent,received:pair.bytesReceived,elapsed:performance.now()-p.start}
    },
    close:()=>close(),get state(){return state},get generation(){return current?.generation}
  }
}
