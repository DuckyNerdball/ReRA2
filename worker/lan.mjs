// Anonymous discovery only. The display name, title and membership stay on
// the host's machine until a direct channel has verified the room handshake.
const lease=45000, lifetime=20000, ticketLifetime=6000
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
    // Match the game/build first. Lists and ordinary offers stay scoped to one
    // egress, but a proxy or mixed IPv4/IPv6 can split one physical LAN.
    const id=env.DISCOVERY.idFromName(url.pathname)
    return env.DISCOVERY.get(id).fetch(req)
  }
}

// A cross-egress ticket allows only browser-generated mDNS host candidates.
// No IP literals, arbitrary DNS names, related addresses or other media.
function mdnsOnly(sdp) {
  return sdp.split('\r\n').every(line=>{
    if(/^a=candidate:/i.test(line))
      return /^a=candidate:\S+ 1 udp \d+ [a-f\d]{8}(?:-[a-f\d]{4}){3}-[a-f\d]{12}\.local \d+ typ host(?: (?:generation|network-id|network-cost) \d+| ufrag [a-zA-Z0-9+/]+)*$/i.test(line)
    if(/^c=/i.test(line))return line==='c=IN IP4 0.0.0.0'
    if(/^o=/i.test(line))return /^o=- \d+ \d+ IN IP4 127\.0\.0\.1$/.test(line)
    return !/^a=(?:remote-candidates|rtcp):/i.test(line)
  })
}

function description(sdp,stun) {
  return typeof sdp==='string' && sdp.length<=16384 && sdp.startsWith('v=0\r\n') && !/\r(?!\n)|(?<!\r)\n/.test(sdp) &&
    /^m=application \d+ UDP\/DTLS\/SCTP webrtc-datachannel\r?$/m.test(sdp) &&
    !/^m=(?!application )/m.test(sdp) && /^a=candidate:/m.test(sdp) &&
    sdp.split('\r\n').every(line=>!line.startsWith('a=candidate:') ||
      (stun&&/^a=candidate:\S+ 1 udp \d+ [a-f\d.:]+ \d+ typ srflx(?: |$)/i.test(line)&&!/ typ (relay|prflx)\b/i.test(line))||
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
  fetch(req) {
    this.expire(Date.now())
    const scope=network(req.headers.get('CF-Connecting-IP'))
    if(this.peers.size>=512||[...this.peers.values()].filter(p=>p.scope===scope).length>=48)return deny(429)
    const [client,ws]=Object.values(new WebSocketPair())
    ws.accept()
    const p={ws,scope,cursor:0,id:crypto.randomUUID(),until:Date.now()+lease,budget:40,reset:Date.now()+10000}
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
    ws.send(JSON.stringify({op:'hello',id:p.id,mdns:true,stun:true}))
    return new Response(null,{status:101,webSocket:client})
  }
  handle(p,m,now) {
    const keys=Object.keys(m).sort().join()
    if(keys==='op') {
      if(m.op==='host'||m.op==='host-mdns') {
        p.host=true
        p.mdns=m.op==='host-mdns'
      } else if(m.op==='nearby'&&!p.host) {
        // Never list other networks. Issue a single short-lived, guest-bound
        // ticket, rotating across willing hosts, with bounded work per host.
        if(p.nextTicket>now)return
        p.nextTicket=now+ticketLifetime
        const hosts=[...this.peers.values()].filter(q=>q.mdns&&q.scope!==p.scope)
        if(!hosts.length)return
        const host=hosts[p.cursor++%hosts.length]
        if(host.nextProbe>now)return
        p.ticket={host:host.id,id:crypto.randomUUID(),until:p.nextTicket}
        return p.ws.send(JSON.stringify({op:'nearby',id:p.ticket.id}))
      } else if(m.op!=='list')throw Error()
      p.until=now+lease
      const ids=Array.from(this.peers.values()).filter(q=>q.host&&q!==p&&q.scope===p.scope).map(q=>q.id)
      return p.ws.send(JSON.stringify({op:'list',ids}))
    }
    const stun=m.stun===true
    if(keys!==(stun?'id,op,sdp,stun':'id,op,sdp')||!description(m.sdp,stun))throw Error()
    if(m.op==='offer') {
      const ticket=p.ticket?.id===m.id?p.ticket:null
      const host=this.peers.get(ticket?.host??m.id)
      if(!host?.host||p.host)throw Error()
      if(ticket) {
        if(stun||ticket.until<=now||host.nextProbe>now||!host.mdns||!mdnsOnly(m.sdp))throw Error()
        p.ticket=null
        host.nextProbe=now+2000
      } else if(p.scope!==host.scope)throw Error()
      let incoming=0
      for(const pair of this.pending.values()) {
        if(pair.guest===p&&!!pair.mdns===!!ticket)throw Error()
        if(pair.host===host&&!!pair.mdns===!!ticket)incoming++
      }
      if(incoming>=(ticket?2:4))throw Error()
      const id=crypto.randomUUID()
      this.pending.set(id,{host,guest:p,stun,mdns:ticket?.id,until:now+(ticket?9000:lifetime)})
      return host.ws.send(JSON.stringify({op:'offer',id,sdp:m.sdp,mdns:ticket?.id,stun:m.stun}))
    }
    const pair=this.pending.get(m.id)
    if(m.op!=='answer'||pair?.host!==p||pair.stun!==stun||(pair.mdns&&!mdnsOnly(m.sdp)))throw Error()
    this.pending.delete(m.id)
    pair.guest.ws.send(JSON.stringify({op:'answer',id:pair.mdns??p.id,sdp:m.sdp,stun:m.stun}))
  }
}
