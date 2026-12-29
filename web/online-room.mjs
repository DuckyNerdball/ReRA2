import * as pairing from './paired-host.mjs'
import {onlineLink} from './online-link.mjs'

function endpoint(game,build,action,origin=location.origin) {
  const url=new URL(origin)
  if(url.origin!==origin || (url.protocol!=='https:' && !(url.protocol==='http:' && url.hostname==='127.0.0.1')))
    throw Error('invalid lobby origin')
  if(!['ra2','yuri','mental-omega'].includes(game)||!/^[a-f0-9]{64}$/.test(build)||
    !/^(create|list|[a-f0-9]{64})$/.test(action))throw Error('invalid directory')
  return new URL('/online/v1/'+game+'/'+build+'/'+action,origin)
}

export async function listRooms(game,build,signal,onlineOrigin) {
  const response=await fetch(endpoint(game,build,'list',onlineOrigin),{signal,credentials:'omit',cache:'no-store',redirect:'error'})
  if(!response.ok)throw Error('directory unavailable')
  return (await response.json()).rooms
}

// Topology only. A started room must still agree on its full protocol configuration.
export function onlineRoom({onlineOrigin,game,build,name,map,session,receive,checkpoint,onRoom,onState,onEnd,
  openPeer,capacity=8,eligible=()=>true}) {
  if(!Number.isInteger(capacity)||capacity<2||capacity>8||!/^[A-Za-z0-9_-]{1,64}$/.test(name)||(!session&&!/^[a-f0-9]{64}$/.test(map))||
     (session!==undefined&&!/^[a-f0-9]{64}$/.test(session)))throw Error('invalid room')
  const url=endpoint(game,build,session??'create',onlineOrigin)
  url.protocol=url.protocol==='https:'?'wss:':'ws:'
  const socket=new WebSocket(url)
  const links=new Map()
  let room,ended=false,heartbeat,started=false
  function send(message) {
    if(ended||socket.readyState!==WebSocket.OPEN)throw Error('signaling unavailable')
    socket.send(JSON.stringify(message))
  }
  function close(reason='left') {
    if(ended)return
    ended=true
    clearInterval(heartbeat)
    for(const link of links.values())link.close()
    links.clear()
    socket.close()
    onEnd(reason)
  }
  socket.onopen=()=>{
    if(ended)return
    send(session?{op:'join',name}:{op:'create',name,map,...(capacity===8?{}:{capacity})})
    heartbeat=setInterval(()=>{if(socket.readyState===WebSocket.OPEN)send({op:'ping'})},20000)
  }
  socket.onclose=socket.onerror=()=>{
    clearInterval(heartbeat)
    // Existing channels may continue, but no new relay or signaling is possible.
    if(!started || [...links.values()].some(l=>!['open','waiting'].includes(l.state)))
      close('signaling-lost')
    else if(!ended)onState('signaling-lost')
  }
  socket.onmessage=({data})=>{
    if(ended)return
    try {
      const m=JSON.parse(data)
      if(m.op==='error')return close('room-rejected')
      if(m.op!=='room'&&m.op!=='start') {
        if(started)links.get(m.seat)?.handle(m)
        return
      }
      if(started||m.scope.mode!=='online'||m.build!==build||m.game!==game||
         m.players[m.seat]?.name!==name||m.scope.session!==(session??room?.scope.session??m.scope.session)||
         (room && m.scope.revision<room.scope.revision))return close('room-mismatch')
      room=m
      started=m.op==='start'
      if(started) {
        for(const seat of m.seat===0?m.players.slice(1).map((_,i)=>i+1):[0]) {
          links.set(seat,onlineLink({pairing,scope:m.scope,local:m.seat,seat,signal:send,receive,checkpoint,openPeer,
            eligible:()=>!ended&&socket.readyState===WebSocket.OPEN&&eligible(seat),
            onState:(state,remote)=>{if(!ended)onState(state,remote)}}))
        }
      }
      onRoom(m)
    } catch {close('room-invalid')}
  }
  function action(op,extra) {
    if(!room||started)throw Error('not in lobby')
    send({op,revision:room.scope.revision,...extra})
  }
  return {ready:ready=>action('ready',{ready}),selectMap:map=>action('map',{map}),setOptions:options=>action('options',{options}),
    start:()=>action('start'),close:()=>close(),send:(seat,bytes)=>links.get(seat)?.send(bytes)??false,
    stats:()=>Promise.all([...links.values()].map(l=>l.stats()))}
}
