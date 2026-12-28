// Only fetch() is public. Directory updates come exclusively from Room.
const hash=s=>typeof s==='string' && /^[a-f0-9]{64}$/.test(s)
const directory=(env,key)=>env.DIRECTORY.get(env.DIRECTORY.idFromName(key))
const error=status=>new Response(null,{status})
const ttl=60000

export default {
  async fetch(req,env) {
    const url=new URL(req.url)
    const origin=req.headers.get('Origin')
    const launcher=env.ONLINE_ORIGINS?.split(',').includes(origin) || origin==='http://127.0.0.1:8941' ||
      (url.origin==='http://127.0.0.1:8943' && origin==='http://127.0.0.1:8940')
    const localList=!req.headers.has('Origin') && req.headers.get('Sec-Fetch-Site')==='same-origin'
    if (req.method!=='GET' || (origin!==url.origin && !launcher && !localList)) return error(403)
    const [,game,build,action]=/^\/online\/v1\/(ra2|yuri|mental-omega)\/([a-f0-9]{64})\/(list|create|[a-f0-9]{64})$/.exec(url.pathname)||[]
    if (!game) return error(404)
    if (action==='list') {
      const result=await directory(env,game+'/'+build).fetch('https://internal/list')
      if (!launcher) return result
      const response=new Response(result.body,result)
      response.headers.set('Access-Control-Allow-Origin',origin)
      response.headers.set('Vary','Origin')
      return response
    }
    if (origin!==url.origin && !launcher) return error(403)
    if (req.headers.get('Upgrade')?.toLowerCase()!=='websocket') return error(426)
    let id
    try { id=action==='create'?env.ROOM.newUniqueId():env.ROOM.idFromString(action) }
    catch { return error(404) }
    return env.ROOM.get(id).fetch(req)
  }
}

export class Directory {
  constructor(ctx) { this.storage=ctx.storage }
  async alarm() {
    let next=Infinity
    for (const [session,{expires}] of await this.storage.list()) {
      if (expires<=Date.now()) this.storage.delete(session)
      else next=Math.min(next,expires)
    }
    if (next<Infinity) await this.storage.setAlarm(next)
  }
  async fetch(req) {
    if (req.method==='POST') {
      const {session,entry}=await req.json()
      if (entry) {
        const expires=Date.now()+ttl
        await this.storage.put(session,{...entry,expires})
        if (await this.storage.getAlarm()===null) await this.storage.setAlarm(expires)
      }
      else await this.storage.delete(session)
      return error(204)
    }
    const rooms=[]
    for (const [session,{expires,...info}] of await this.storage.list()) {
      if (expires>Date.now()) rooms.push({session,...info})
    }
    return Response.json({rooms},{headers:{'Cache-Control':'no-store'}})
  }
}

function check(ok) { if (!ok) throw Error('invalid') }
function keys(obj,...fields) {
  check(Object.keys(obj).length===fields.length && fields.every(k=>Object.hasOwn(obj,k)))
}

const relayTTL=3600
const relayCooldown=60000
async function issueTurn({TURN_KEY_ID:id,TURN_KEY_API_TOKEN:token},signal) {
  check(id && token)
  const response=await fetch('https://rtc.live.cloudflare.com/v1/turn/keys/'+encodeURIComponent(id)+'/credentials/generate-ice-servers',{
    method:'POST',redirect:'manual',signal,
    headers:{Authorization:'Bearer '+token,'Content-Type':'application/json'},
    body:JSON.stringify({ttl:relayTTL})
  })
  check(response.ok)
  const {iceServers}=await response.json()
  const servers=[]
  for (const {urls,username,credential} of iceServers) {
    const turn=[].concat(urls).filter(url=>typeof url==='string' && /^turns?:/.test(url))
    if (!turn.length) continue
    check(typeof username==='string' && username && typeof credential==='string' && credential)
    servers.push({urls:turn,username,credential})
  }
  check(servers.length)
  return servers
}

export class Room {
  constructor(ctx,env) {
    this.env=env
    this.session=ctx.id.toString()
    this.members=[]
    this.revision=0
    this.pending=Promise.resolve()
  }
  fetch(req) {
    const [,,,game,build,action]=new URL(req.url).pathname.split('/')
    const creator=action==='create'
    if (creator) {
      if (this.game) return error(409)
      this.game=game
      this.build=build
    } else if (!this.members.length || game!==this.game || build!==this.build || this.started)
      return error(404)

    const [client,ws]=Object.values(new WebSocketPair())
    const player={ws,expires:Date.now()+ttl,budget:80,reset:Date.now()+10000}
    ws.accept()
    player.timer=setInterval(()=>{
      if (Date.now()>=player.expires) this.leave(player)
    },15000)
    const cleanup=()=>{
      this.leave(player)
    }
    ws.addEventListener('close',cleanup)
    ws.addEventListener('error',cleanup)
    ws.addEventListener('message',({data})=>{
      if(Date.now()>=player.reset){player.reset=Date.now()+10000;player.budget=80}
      if(--player.budget<0)return this.leave(player)
      try {
        check(typeof data==='string' && data.length<=32768)
        this.handle(player,JSON.parse(data),creator)
      } catch { ws.send('{"op":"error"}') }
    })
    return new Response(null,{status:101,webSocket:client})
  }
  publish() {
    const {session,game,build,members,map,started}=this
    const entry=members.length && !started ? {game,build,map,host:members[0].name,count:members.length} : null
    // Serialize heartbeats and withdrawals so a delayed update cannot reopen a room.
    this.pending=this.pending.then(async()=>{
      const response=await directory(this.env,game+'/'+build).fetch('https://internal/update',{
        method:'POST',body:JSON.stringify({session,entry})
      })
      await response.text()
    }).catch(()=>{}) // retry on next host heartbeat, otherwise the entry expires
  }
  broadcast(changed) {
    const {members,game,build,session,map,started}=this
    if (changed) {
      this.revision++
      for (const p of members) {
        p.ready=false
        p.generation=-1
      }
    }
    const players=members.map(({name,ready})=>({name,ready}))
    members.forEach(({ws},seat)=>ws.send(JSON.stringify({
      op:started?'start':'room',game,build,map,players,seat,
      scope:{mode:'online',session,revision:this.revision}
    })))
    if (changed || started) this.publish()
  }
  leave(p) {
    clearInterval(p.timer)
    const seat=this.members.indexOf(p)
    if (seat===0 || (seat>0 && this.started)) {
      for (const member of this.members.splice(0)) {
        clearInterval(member.timer)
        member.ws.close(1000,'ended')
      }
      this.publish()
    } else {
      p.ws.close(1000,'left')
      if (seat>0) {
        this.members.splice(seat,1)
        this.broadcast(true)
      }
    }
  }
  async relay(host,guest,{revision,to,generation}) {
    const reply={session:this.session,revision,seat:to,generation:generation+1}
    const current=()=>this.started && this.revision===revision &&
      this.members[0]===host && this.members[to]===guest && guest.generation===generation &&
      [host,guest].every(p=>p.expires>Date.now() && p.ws.readyState===1)
    const fail=()=>{
      if (!current()) return
      // Notify both endpoints before either can tear down the room.
      const message={op:'relay-error',...reply}
      guest.ws.send(JSON.stringify({...message,seat:0}))
      host.ws.send(JSON.stringify(message))
    }
    // Each of the seven guest seats has its own quota, shared across offer generations.
    if (Date.now()<guest.nextRelay) return fail()
    guest.nextRelay=Date.now()+relayCooldown
    guest.issuing=true
    try {
      const signal=AbortSignal.timeout(10000)
      const [a,b]=await Promise.allSettled([issueTurn(this.env,signal),issueTurn(this.env,signal)])
      if (!current()) return
      if (a.status!=='fulfilled' || b.status!=='fulfilled') return fail()
      guest.relayGeneration=reply.generation
      const message={op:'relay',...reply,ttl:relayTTL}
      guest.ws.send(JSON.stringify({...message,seat:0,iceServers:b.value}))
      host.ws.send(JSON.stringify({...message,iceServers:a.value}))
    } catch { fail() }
    finally { guest.issuing=false }
  }
  handle(p,m,creator) {
    if (p.expires<=Date.now()) return this.leave(p)
    const seat=this.members.indexOf(p)
    if (seat<0) {
      check(!p.name && !this.started && this.members.length<(this.capacity??8))
      check(typeof m.name==='string' && /^[A-Za-z0-9_-]{1,64}$/.test(m.name))
      check(!this.members.some(peer=>peer.name===m.name))
      if (creator) {
        if(Object.hasOwn(m,'capacity')){
          keys(m,'op','name','map','capacity')
          check(Number.isInteger(m.capacity)&&m.capacity>=2&&m.capacity<=8)
          this.capacity=m.capacity
        }else keys(m,'op','name','map')
        check(m.op==='create' && hash(m.map) && !this.revision)
        this.map=m.map
      } else {
        keys(m,'op','name')
        check(m.op==='join' && this.members.length)
      }
      p.name=m.name
      this.members.push(p)
      return this.broadcast(true)
    }
    if (m.op==='leave' || m.op==='ping') {
      keys(m,'op')
      if (m.op==='leave') return this.leave(p)
      p.expires=Date.now()+ttl
      if (!seat && !this.started) this.publish()
      return
    }
    check(m.revision===this.revision)
    const fields=['op','revision']
    if (m.op==='relay') {
      keys(m,...fields,'to','generation','reason')
      check(this.started && !seat && p.ws.readyState===1 && Number.isInteger(m.to) && m.to>0)
      const guest=this.members[m.to]
      check(guest && guest.expires>Date.now() && guest.ws.readyState===1 && !guest.issuing)
      check(m.generation>=0 && m.generation===guest.generation && Number.isSafeInteger(m.generation+1))
      check(guest.relayGeneration===m.generation ? m.reason==='renew' :
        (guest.relayGeneration===undefined || guest.relayGeneration<m.generation) &&
        ['failed','timeout'].includes(m.reason))
      void this.relay(p,guest,m)
      return
    }
    if (['offer','answer','ice'].includes(m.op)) {
      keys(m,...fields,'to','generation','value')
      check(Number.isInteger(m.to) && (seat===0 ? m.to>0 : m.to===0))
      const target=this.members[m.to],guest=seat?p:target
      check(target && Number.isSafeInteger(m.generation) && m.generation>=0)
      if (m.op==='ice') {
        keys(m.value,'candidate','sdpMid','sdpMLineIndex')
        check(typeof m.value.candidate==='string' && /^candidate:[^\r\n]{1,2048}$/.test(m.value.candidate))
        check(typeof m.value.sdpMid==='string' && m.value.sdpMid.length<=64 && m.value.sdpMLineIndex===0)
      } else {
        check(typeof m.value==='string' && /^v=0\r?\n/.test(m.value) && /\nm=application /.test(m.value))
        if (m.op==='offer') {
          check(!seat && m.generation>guest.generation)
          guest.generation=m.generation
        } else check(seat)
      }
      check(guest.generation===m.generation)
      return target.ws.send(JSON.stringify({...m,session:this.session,seat}))
    }
    check(!this.started)
    if (m.op==='map') {
      keys(m,...fields,'map')
      check(!seat && hash(m.map))
      this.map=m.map
      return this.broadcast(true)
    }
    if (m.op==='ready') {
      keys(m,...fields,'ready')
      check(typeof m.ready==='boolean')
      p.ready=m.ready
    } else {
      keys(m,...fields)
      check(m.op==='start' && !seat && this.members.length>=1 && this.members.every(peer=>peer.ready))
      this.started=true
    }
    this.broadcast(false)
  }
}
