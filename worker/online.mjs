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

const relayTTL=600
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
    const turn=[].concat(urls).filter(url=>typeof url==='string' && /^turns?:/.test(url) && !/:53(?:\?|$)/.test(url))
    if (!turn.length) continue
    check(typeof username==='string' && username && typeof credential==='string' && credential)
    servers.push({urls:turn,username,credential})
  }
  check(servers.length)
  return servers
}

// One account-wide gate shared by all games, builds, rooms and generations.
// A trailing 31 days covers any monthly billing start (including a partial
// month). Reported usage is sampled and can lag. This is not a billing cap.
const usageInterval=300000
const usageWindow=31*86400000
const maxEgress=800_000_000_000
const quota=env=>env.TURN_BUDGET.get(env.TURN_BUDGET.idFromName('account'))
async function usage(env,now){
  const {TURN_ANALYTICS_TOKEN:token,TURN_ACCOUNT_ID:id}=env
  check(token&&/^[a-f0-9]{32}$/.test(id))
  const filter='limit:1,filter:{datetime_geq:$from,datetime_lt:$until}'
  const query=`query Usage($id:String!,$from:Time!,$until:Time!){
    viewer{accounts(filter:{accountTag:$id}){
      turn:callsTurnUsageAdaptiveGroups(${filter}){sum{egressBytes}}
      sfu:callsUsageAdaptiveGroups(${filter}){sum{egressBytes}}
    }}
  }`
  const variables={id,from:new Date(now-usageWindow).toISOString(),until:new Date(now).toISOString()}
  const response=await fetch('https://api.cloudflare.com/client/v4/graphql',{
    method:'POST',headers:{Authorization:'Bearer '+token,'Content-Type':'application/json'},
    signal:AbortSignal.timeout(4500),redirect:'manual',body:JSON.stringify({query,variables})
  })
  check(response.ok)
  const {data,errors}=await response.json()
  const rows=data?.viewer?.accounts
  check((errors==null||Array.isArray(errors)&&!errors.length)&&rows?.length===1)
  function total(groups){
    check(Array.isArray(groups)&&groups.length<=1)
    if(!groups.length)return 0
    const bytes=groups[0]?.sum?.egressBytes
    check(Number.isSafeInteger(bytes)&&bytes>=0)
    return bytes
  }
  return total(rows[0].turn)+total(rows[0].sfu)
}

export class TurnBudget {
  constructor(ctx,env){
    this.storage=ctx.storage
    this.env=env
    this.pending=Promise.resolve()
  }
  // Serialize check and reservation even when two different rooms need TURN
  // at once. Never persist credential passwords or client IP addresses.
  run(fn){
    const result=this.pending.then(fn)
    this.pending=result.catch(()=>{})
    return result
  }
  async refresh(force=false){
    const now=Date.now()
    const state=await this.storage.get('budget')??{leases:[]}
    state.leases=state.leases.filter(l=>l.until>now)
    if(force||!state.checked||now-state.checked>=usageInterval||state.checked>now){
      state.checked=now
      try{state.bytes=await usage(this.env,now)}
      catch{
        state.bytes=null
        console.warn('TURN analytics unavailable, credentials paused')
      }
    }
    return state
  }
  async save(state){
    await this.storage.put('budget',state)
    if(state.leases.length)await this.storage.setAlarm(Math.max(Date.now()+1000,state.checked+usageInterval))
  }
  async revoke(state){
    const {TURN_KEY_ID:id,TURN_KEY_API_TOKEN:token}=this.env
    for(const lease of state.leases){
      if(!lease.users?.length)continue
      const failed=[]
      await Promise.all(lease.users.map(async name=>{
        try{
          const url='https://rtc.live.cloudflare.com/v1/turn/keys/'+encodeURIComponent(id)+'/credentials/'+encodeURIComponent(name)+'/revoke'
          const response=await fetch(url,{method:'POST',redirect:'manual',signal:AbortSignal.timeout(3000),
            headers:{Authorization:'Bearer '+token}})
          if(!response.ok)failed.push(name)
        }catch{failed.push(name)}
      }))
      lease.users=failed
    }
    await this.save(state)
  }
  alarm(){
    return this.run(async()=>{
      const state=await this.refresh(true)
      await this.save(state)
      if(state.bytes>=maxEgress)await this.revoke(state)
    })
  }
  fetch(req){
    return this.run(async()=>{
      const {source,lease,users}=await req.json()
      const state=await this.refresh()
      if(lease){
        const found=state.leases.find(l=>l.id===lease)
        if(!found||found.users)return error(403)
        found.users=[...new Set(users)]
        found.until=Date.now()+relayTTL*1000
      }
      await this.save(state)
      if(state.bytes===null)return error(503)
      if(state.bytes>=maxEgress){
        if(state.leases.some(l=>l.users?.length))await this.revoke(state)
        return error(409)
      }
      if(lease)return error(204)
      // Cover the largest room (seven host links), plus renewal overlap.
      if(!source||state.leases.length>=20||state.leases.filter(l=>l.source===source).length>=14)return error(429)
      const id=crypto.randomUUID()
      state.leases.push({id,source,until:Date.now()+(relayTTL+15)*1000})
      await this.save(state)
      return Response.json({id})
    })
  }
}
async function budget(env,body){
  check(env.TURN_KEY_ID&&env.TURN_KEY_API_TOKEN&&env.TURN_ANALYTICS_TOKEN&&env.TURN_ACCOUNT_ID)
  const result=await quota(env).fetch('https://internal/turn',{method:'POST',body:JSON.stringify(body)})
  if(result.status===409)throw Error('relay-budget')
  check(result.ok)
  return result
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
    const player={ws,source:req.headers.get('CF-Connecting-IP'),expires:Date.now()+ttl,budget:80,reset:Date.now()+10000}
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
      op:started?'start':'room',game,build,map,options:this.options,players,seat,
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
    const fail=reason=>{
      if (!current()) return
      // Notify both endpoints before either can tear down the room.
      const message={op:'relay-error',...reply,reason}
      guest.ws.send(JSON.stringify({...message,seat:0}))
      host.ws.send(JSON.stringify(message))
    }
    // Each of the seven guest seats has its own quota, shared across offer generations.
    if (Date.now()<guest.nextRelay) return fail()
    guest.nextRelay=Date.now()+relayCooldown
    guest.issuing=true
    try {
      check(host.source)
      const bytes=await crypto.subtle.digest('SHA-256',new TextEncoder().encode(host.source))
      const source=Array.from(new Uint8Array(bytes),b=>b.toString(16).padStart(2,'0')).join('')
      const {id:lease}=await (await budget(this.env,{source})).json()
      check(lease&&current())
      const signal=AbortSignal.timeout(6000)
      const [a,b]=await Promise.allSettled([issueTurn(this.env,signal),issueTurn(this.env,signal)])
      if (!current()) return
      if (a.status!=='fulfilled' || b.status!=='fulfilled') return fail()
      await budget(this.env,{lease,users:[...a.value,...b.value].map(s=>s.username)})
      if(!current())return
      guest.relayGeneration=reply.generation
      const message={op:'relay',...reply,ttl:relayTTL}
      guest.ws.send(JSON.stringify({...message,seat:0,iceServers:b.value}))
      host.ws.send(JSON.stringify({...message,iceServers:a.value}))
    } catch(e) { fail(e.message==='relay-budget'?'budget':undefined) }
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
      // Keep the downstream WebSocket active through idle proxy timeouts.
      // No seat: older clients ignore this without touching the game links.
      p.ws.send('{"op":"pong"}')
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
    if (m.op==='options') {
      keys(m,...fields,'options')
      check(!seat)
      // Older builds use their own directory and send just the three numbers.
      const switches=['shortGame','redeploy','crates','superWeapons']
      const extra=switches.some(k=>Object.hasOwn(m.options,k))?switches:[]
      keys(m.options,'speed','credits','units',...extra)
      check(extra.every(k=>typeof m.options[k]==='boolean'))
      const {speed,credits,units}=m.options,mo=this.game==='mental-omega'
      check([speed,credits,units].every(Number.isInteger)&&speed>=0&&speed<=6&&
        credits>=5000&&credits<=(mo?50000:10000)&&credits%500===0&&units>=0&&units<=(mo?50:10))
      this.options={...m.options}
      return this.broadcast(true)
    }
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
