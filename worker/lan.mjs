// Anonymous discovery only. The display name, title and membership stay on
// the host's machine until a direct channel has verified the room handshake.
const lease=45000, lifetime=20000
const deny=status=>new Response(null,{status})
// IPv6 privacy addresses usually differ for each device on a home network.
function network(ip) {
  if(!ip.includes(':'))return ip
  const [left,right='']=ip.split('::')
  const a=left?left.split(':'):[]
  const b=right?right.split(':'):[]
  return [...a,...Array(Math.max(0,8-a.length-b.length)).fill('0'),...b]
    .slice(0,4).map(word=>parseInt(word,16).toString(16)).join(':')+'::/64'
}

export default {
  fetch(req,env) {
    const url=new URL(req.url)
    const ip=req.headers.get('CF-Connecting-IP')
    const source=req.headers.get('Origin')
    const allowed=env.LAN_ORIGINS?.split(',')??[]
    if(req.method!=='GET'||!ip||!source||(source!==url.origin&&!allowed.includes(source)))return deny(403)
    if(url.search||!/^\/lan\/v1\/(ra2|yuri|mental-omega)\/[a-f0-9]{64}$/.test(url.pathname))return deny(404)
    if(req.headers.get('Upgrade')?.toLowerCase()!=='websocket')return deny(426)
    // Shared egress narrows discovery only. It never grants room membership.
    const id=env.DISCOVERY.idFromName(network(ip)+url.pathname)
    return env.DISCOVERY.get(id).fetch(req)
  }
}

function description(sdp) {
  return typeof sdp==='string' && sdp.length<=16384 && sdp.startsWith('v=0\r\n') &&
    /^m=application \d+ UDP\/DTLS\/SCTP webrtc-datachannel\r?$/m.test(sdp) &&
    !/^m=(?!application )/m.test(sdp) && /^a=candidate:/m.test(sdp) &&
    sdp.split('\r\n').every(line=>!line.startsWith('a=candidate:') ||
      (/^a=candidate:\S+ \d+ (?:udp|tcp) \d+ (?:[a-z0-9-]+\.local|(?:10|127|192\.168|172\.(?:1[6-9]|2\d|3[01])|169\.254)\.[\d.]+|(?:f[cd][\da-f]{2}|fe[89ab][\da-f]):[\da-f:]+|::1) \d+ typ host(?: |$)/i.test(line) && !/ typ (relay|srflx|prflx)/i.test(line)))
}

export class Discovery {
  peers=new Map()
  pending=new Map()
  expire(now) {
    for(const p of this.peers.values())if(p.until<=now)this.drop(p)
    for(const [id,pair] of this.pending)if(pair.until<=now)this.pending.delete(id)
  }
  drop(p) {
    if(!this.peers.delete(p.id))return
    for(const [id,{host,guest}] of this.pending)
      if(p===host||p===guest)this.pending.delete(id)
    try{p.ws.close(1000,'left')}catch{}
    if(!this.peers.size)clearInterval(this.timer)
  }
  fetch() {
    this.expire(Date.now())
    if(this.peers.size>=48)return deny(429)
    const [client,ws]=Object.values(new WebSocketPair())
    ws.accept()
    const p={ws,id:crypto.randomUUID(),until:Date.now()+lease,budget:40,reset:Date.now()+10000}
    if(!this.peers.size)this.timer=setInterval(()=>this.expire(Date.now()),5000)
    this.peers.set(p.id,p)
    ws.addEventListener('close',()=>this.drop(p))
    ws.addEventListener('error',()=>this.drop(p))
    ws.addEventListener('message',({data})=>{
      const now=Date.now()
      this.expire(now)
      if(!this.peers.has(p.id))return
      if(now>=p.reset){p.budget=40;p.reset=now+10000}
      if(--p.budget<0||typeof data!=='string'||data.length>24576)return this.drop(p)
      try {this.handle(p,JSON.parse(data),now)}
      catch {ws.send('{"op":"error"}')}
    })
    ws.send(JSON.stringify({op:'hello',id:p.id}))
    return new Response(null,{status:101,webSocket:client})
  }
  handle(p,m,now) {
    const keys=Object.keys(m).sort().join()
    if(keys==='op') {
      if(m.op==='host')p.host=true
      else if(m.op!=='list')throw Error()
      p.until=now+lease
      const ids=Array.from(this.peers.values()).filter(q=>q.host&&q!==p).map(q=>q.id)
      return p.ws.send(JSON.stringify({op:'list',ids}))
    }
    if(keys!=='id,op,sdp'||!description(m.sdp))throw Error()
    if(m.op==='offer') {
      const host=this.peers.get(m.id)
      if(!host?.host||p.host)throw Error()
      let incoming=0
      for(const pair of this.pending.values()) {
        if(pair.guest===p)throw Error()
        if(pair.host===host)incoming++
      }
      if(incoming>=4)throw Error()
      const id=crypto.randomUUID()
      this.pending.set(id,{host,guest:p,until:now+lifetime})
      return host.ws.send(JSON.stringify({op:'offer',id,sdp:m.sdp}))
    }
    const pair=this.pending.get(m.id)
    if(m.op!=='answer'||pair?.host!==p)throw Error()
    this.pending.delete(m.id)
    pair.guest.ws.send(JSON.stringify({op:'answer',id:p.id,sdp:m.sdp}))
  }
}
