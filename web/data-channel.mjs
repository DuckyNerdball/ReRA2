// One dedicated peer connection per host/player pair. Signaling owns ICE
// policy and authenticates the remote seat before passing in any SDP/ICE.
export function createLink(peer,{session,seat,generation},receive,{
  high=256*1024,low=64*1024,onState=()=>{}
}={}) {
  if (typeof session!=='string' || !session || !Number.isSafeInteger(seat) || seat<0 ||
      !Number.isSafeInteger(generation) || generation<0 ||
      !Number.isSafeInteger(low) || !Number.isSafeInteger(high) || low<0 || low>=high)
    throw RangeError('invalid link parameters')

  const channel=peer.createDataChannel('match',{negotiated:true,id:0,ordered:true})
  channel.binaryType='arraybuffer'
  channel.bufferedAmountLowThreshold=low
  let state='connecting'
  function change(next) {
    if (state===next || state==='closed') return
    state=next
    onState(state)
  }
  function close() {
    if (state==='closed') return
    channel.onopen=channel.onmessage=channel.onbufferedamountlow=null
    channel.onclosing=channel.onclose=channel.onerror=null
    peer.removeEventListener('connectionstatechange',checkConnection)
    channel.close()
    peer.close()
    change('closed')
  }
  function checkConnection() {
    if (['closed','failed'].includes(peer.connectionState)) close()
    else if (peer.connectionState==='disconnected') change('disconnected')
    else if (channel.readyState==='open')
      change(channel.bufferedAmount>low && (state==='waiting' || channel.bufferedAmount>=high)
        ? 'waiting' : 'open')
  }
  peer.addEventListener('connectionstatechange',checkConnection)
  channel.onopen=channel.onbufferedamountlow=checkConnection
  channel.onclosing=channel.onclose=channel.onerror=close
  channel.onmessage=event=>{
    if (!(event.data instanceof ArrayBuffer)) return close()
    receive(new Uint8Array(event.data),seat)
  }

  // false leaves ownership with the producer. Retry the same bytes on open.
  // A successful write can cross high by at most one message.
  function send(bytes) {
    if (!(bytes instanceof Uint8Array) || !bytes.length || bytes.length>high)
      throw RangeError('invalid channel payload')
    if (state==='closed') throw Error('closed')
    if (state!=='open') return false
    channel.send(bytes)
    if (channel.bufferedAmount>=high) change('waiting')
    return true
  }
  function accepts(signal) {
    return state!=='closed' && signal.session===session && signal.seat===seat &&
      signal.generation===generation
  }
  return {send,close,accepts,get state(){return state}}
}

// Only expose path type, round-trip time and counters. Addresses stay private.
export async function selectedPath(peer){
  const stats=await peer.getStats()
  const transport=[...stats.values()].find(s=>s.type==='transport'&&s.selectedCandidatePairId)
  const pair=stats.get(transport?.selectedCandidatePairId)
  if(!pair)return
  return {localType:stats.get(pair.localCandidateId)?.candidateType,
    remoteType:stats.get(pair.remoteCandidateId)?.candidateType,
    rttMs:Number.isFinite(pair.currentRoundTripTime)?Math.round(pair.currentRoundTripTime*1000):undefined,
    sent:pair.bytesSent,received:pair.bytesReceived}
}
