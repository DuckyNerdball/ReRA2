import {validOptions} from './room-options.mjs'
import {localSDP,remoteLAN,lanPeer,gatherLAN} from './lan-duel.mjs'

import {hostKey,rememberHost,pairedIP,signHost,tryPaired} from './paired-host.mjs'

const pause=ms=>new Promise(resolve=>setTimeout(resolve,ms))
const valid=(s,n)=>typeof s==='string' && s.length>0 && s.length<=n
const id=()=>crypto.randomUUID()
const missing={error:'missing'}

// The Worker handles anonymous IDs and SDP. Roster RPCs and the separate
// game channel negotiation travel over the verified direct connection.
const worker='https://rera2-lan-discovery.xingbizhou.workers.dev'
export async function discover(game,build,signal,hostIP,remember=false) {
  const localPreview=location.protocol==='http:' && location.port!=='8940'
  const url=new URL('/lan/v1/'+game+'/'+build,localPreview?location.href:worker)
  url.protocol=url.protocol==='https:'?'wss:':'ws:'
  const ws=new WebSocket(url)
  const links=new Set(),visible=new Map(),attempted=new Map()
  let self,hosting,joined,probing,ids=[],closed=false,refresh,tabs,lookup
  const gamePorts=new Map()
  function takePort(session,player) {
    const key=session+'/'+player,port=gamePorts.get(key)
    gamePorts.delete(key)
    return port
  }
  function clearPorts(){
    for(const port of gamePorts.values())port.close()
    gamePorts.clear()
  }
  let mdns=false,allowStun=false,nearby,failed=false,lastFailure=-Infinity
  const send=m=>ws.send(JSON.stringify(m))
  function close() {
    if(closed)return
    closed=true
    clearTimeout(lookup?.timer)
    tabs?.postMessage(null)
    tabs?.close()
    clearPorts()
    clearInterval(refresh)
    ws.close()
    for(const link of links)link.drop()
  }
  function pair(host,remote,ticket,port,stun=false) {
    const pc=port?null:lanPeer(stun)
    const dc=port??pc.createDataChannel('directory',{negotiated:true,id:1,ordered:true})
    function write(message){
      const data=JSON.stringify(message)
      if(port)port.postMessage(data)
      else dc.send(data)
    }
    const timeout=setTimeout(drop,ticket?9000:18000)
    let retry,pairedTimer
    let pending,replyTimer,verified=false
    const link={pc,port,drop,remote,ticket,stun,
      answered(sdp){
        if(link.ip && !hostIP && !verified)pairedTimer=setTimeout(()=>{
          const active=()=>links.has(link)&&!verified&&dc.readyState!=='open'
          if(!active())return
          link.usedIP=link.ip
          void tryPaired(pc,sdp,link.ip,active)
        },800)
        if(links.has(link)&&!ticket&&!stun&&!hostIP&&allowStun&&!verified)retry=setTimeout(drop,3500)
      },
      request(op,fields) {
        if(pending||!links.has(link)||(!port&&dc.readyState!=='open'))return Promise.resolve(missing)
        return new Promise(resolve=>{
          pending=resolve
          replyTimer=setTimeout(drop,4000)
          write({op,fields})
        })
      }
    }
    links.add(link)
    function drop() {
      if(!links.delete(link))return
      clearTimeout(timeout)
      clearTimeout(retry)
      clearTimeout(pairedTimer)
      if(link.summary&&visible.get(link.summary.id)===link)visible.delete(link.summary.id)
      if(probing===link) {
        failed=ids.includes(remote)
        probing=null
        // Only a normal list entry can retry with STUN. A nearby ticket
        // never carries a public mapping, even if both probes overlap.
        if(failed&&!verified&&!port&&!stun&&!hostIP&&allowStun&&ws.readyState===1){
          queueMicrotask(()=>{
            if(closed||hosting||joined||probing||visible.has(remote)||!ids.includes(remote))return
            probing=pair(false,remote,null,null,true)
            describe(probing)
          })
        }
      }
      if(nearby===link) {
        lastFailure=Date.now()
        nearby=null
      }
      if(joined===link)joined=null
      if(hosting?.links.includes(link))removeGuest(link)
      clearTimeout(replyTimer)
      pending?.(missing)
      if(port)port.postMessage(null)
      dc.close()
      pc?.close()
    }
    dc.addEventListener('close',drop)
    dc.onmessageerror=drop
    const hello=()=>write({op:'hello',build,pair:!!(hostIP&&remember),room:ticket??remote})
    if(pc){
      dc.onerror=drop
      pc.onconnectionstatechange=()=>{if(pc.connectionState==='failed')drop()}
      if(!host)dc.onopen=hello
    }else if(!host)hello()
    dc.onmessage=async({data,ports})=>{
      if(!links.has(link))return
      if(port && !host && verified && joined===link && ports.length===1 && data?.session && data.player){
        gamePorts.set(data.session+'/'+data.player,ports[0])
        return
      }
      try {
        if(typeof data!=='string'||data.length>(host?24576:8*24576))return drop()
        const m=JSON.parse(data)
        if(!verified) {
          if(m.op!=='hello'||m.build!==build||m.room!==(ticket??(host?self:remote)))return drop()
          if(host) {
            if(!hosting||hosting.session)return drop()
            const key=m.pair===true&&!stun&&!port?await hostKey():undefined
            if(!links.has(link)||!hosting||hosting.session)return drop()
            write({...m,summary:summary(),key})
          } else {
            const s=m.summary
            // A cross-egress probe learns the room ID only through this channel.
            if(!valid(s.id,36)||(!ticket&&s.id!==remote)||visible.has(s.id))return drop()
            if(!valid(s.title,72)||!valid(s.host,40))return drop()
            link.key=m.key
            link.summary={...s,stun,paired:!!link.ip&&!hostIP}
            visible.set(s.id,link)
            if(ticket)nearby=null
            else probing=null
            failed=false
            lastFailure=-Infinity
          }
          verified=true
          clearTimeout(retry)
          clearTimeout(timeout)
        } else if(host) {
          write(apply(link,m.op,m.fields))
        } else if(pending) {
          clearTimeout(replyTimer)
          const resolve=pending
          pending=null
          resolve(m)
        } else drop()
      } catch {drop()}
    }
    return link
  }
  async function describe(link,offer) {
    try {
      const {pc,remote,ticket,stun}=link
      if(offer)await pc.setRemoteDescription({type:'offer',sdp:localSDP(offer,!!ticket,stun)})
      let sdp=await gatherLAN(pc,()=>links.has(link),!!ticket,stun)
      if(!stun){
        if(offer)sdp=await signHost(['lan',offer],sdp)
        else link.offer=sdp
      }
      if(links.has(link))send({op:offer?'answer':'offer',id:remote,sdp,stun:stun||undefined})
    } catch {link.drop()}
  }
  function probe() {
    if(closed||hosting||joined||probing||lookup||links.size>=4)return
    const skip=[...visible.keys()]
    for(const [key,until] of attempted) {
      if(until>Date.now())skip.push(key)
      else attempted.delete(key)
    }
    const remote=ids.find(i=>!skip.includes(i))
    if(!tabs)return connect(remote)
    lookup={remote,find:id(),timer:setTimeout(()=>connect(remote),500)}
    tabs.postMessage({find:lookup.find,skip})
  }
  function connect(remote,port){
    clearTimeout(lookup?.timer)
    lookup=null
    if(!remote||closed||hosting||joined||(!port&&!ids.includes(remote))||visible.has(remote)){
      port?.close()
      return
    }
    attempted.set(remote,Date.now()+22000)
    probing=pair(false,remote,null,port)
    if(!port)describe(probing)
  }
  function startTabs(){
    try {
      const worker=new SharedWorker(new URL('./lan-tabs.mjs',import.meta.url),{name:'lan-'+game+'-'+build})
      const bus=tabs=worker.port
      worker.onerror=()=>{
        tabs=null
        if(lookup)connect(lookup.remote)
      }
      bus.onmessage=({data,ports:[port]})=>{
        if(!closed && data.incoming===self && hosting && !hosting.session && links.size<12 && port)
          pair(true,self,null,port)
        else if(!closed && lookup && data.find===lookup.find)connect(port?data.room:lookup.remote,port)
        else port?.close()
      }
    } catch { tabs=null } // Unsupported or disabled: keep normal LAN discovery.
  }
  ws.onmessage=async({data})=>{
    const m=JSON.parse(data)
    if(closed)return
    if(m.op==='hello') {
      self=m.id
      mdns=m.mdns===true
      allowStun=m.stun===true
      if(!hostIP)startTabs()
      send({op:'list'})
    } else if(m.op==='list') {
      ids=m.ids
      if(!ids.length)failed=false
      for(const [i,l] of visible)if(!l.ticket&&!l.port&&!ids.includes(i)&&l!==joined)l.drop()
      probe()
    } else if(m.op==='nearby'&&mdns&&!hosting&&!joined&&!nearby&&!visible.size) {
      nearby=pair(false,m.id,m.id)
      describe(nearby)
    } else if(m.op==='offer'&&hosting&&!hosting.session&&links.size<12&&hosting.players.length<8)
      describe(pair(true,m.id,m.mdns,null,allowStun&&!m.mdns&&m.stun===true),m.sdp)
    else if(m.op==='answer') {
      const l=nearby?.remote===m.id?nearby:probing
      if(l?.remote!==m.id||!l.pc||l.stun!==(m.stun===true))return
      try {
        l.ip=hostIP||(!l.stun&&await pairedIP(['lan',l.offer],m.sdp))
        if(!links.has(l))return
        await l.pc.setRemoteDescription({type:'answer',sdp:remoteLAN(m.sdp,!!l.ticket,l.stun,hostIP)})
        l.answered(m.sdp)
      } catch {l.drop()}
    }
  }
  function summary() {
    return {id:self,title:hosting.title,host:hosting.players.find(p=>p.host).name,
      count:hosting.players.length,capacity:8,build,map:hosting.map}
  }
  const player=(name,host)=>({name,id:id(),host,ready:false})
  function changed() {
    const h=hosting
    clearPorts()
    h.revision++
    for(const p of h.players)p.ready=false
    h.session=null
    h.signals.clear()
    if(mdns&&ws.readyState===1)send({op:h.players.length<8?'host-mdns':'host'})
  }
  // Give each browser-local seat pair a private game port before announcing
  // the session. These ports outlive the lobby and never enter JSON or SDP.
  function preparePorts(h){
    const host=h.players.findIndex(p=>p.host)
    const local=i=>i===0||h.links[i].port
    if(!local(host))return
    function deliver(i,j,port){
      const player=h.players[j].id
      if(i===0)gamePorts.set(h.session+'/'+player,port)
      else h.links[i].port.postMessage({session:h.session,player},[port])
    }
    for(let i=0;i<h.players.length;i++){
      if(i===host||!local(i))continue
      const {port1,port2}=new MessageChannel()
      deliver(host,i,port1)
      deliver(i,host,port2)
    }
  }
  function removeGuest(link) {
    const h=hosting,i=h.links.indexOf(link)
    if(i<1)return
    h.links.splice(i,1)
    if(h.players.splice(i,1)[0].host)h.players[0].host=true
    changed()
  }
  function apply(link,op,f={}) {
    const h=hosting
    if(!h)return missing
    let i=h.links.indexOf(link)
    const stunPair=(a,b)=>!h.links[a]?.ticket&&!h.links[b]?.ticket&&
      (h.links[a]?.stun||h.links[b]?.stun)
    if(op==='join') {
      if(!link||i!==-1||f.room!==self||f.build!==build||!valid(f.name,40)||h.session)return missing
      if(h.players.length>=8)return {error:'full'}
      if(h.players.some(p=>p.name===f.name))return {error:'name'}
      i=h.links.push(link)-1
      h.players.push(player(f.name,false))
      changed()
    } else if(i<0)return missing
    else if(op==='leave') {
      if(link)removeGuest(link)
      return {rooms:[]}
    } else if(op!=='list') {
      const me=h.players[i]
      if(f.room!==self||f.revision!==h.revision)return {error:'stale'}
      if(h.session) {
        const target=h.players.find(p=>p.id===f.player)
        const offer=me.host?h.signals.get(target?.id):h.signals.get(me.id)
        if(op!=='signal'||f.session!==h.session||!target||target.host===me.host||
           !valid(f.sdp,16384)||(me.host?offer:!offer||offer.answer))return {error:'stale'}
        const sdp=localSDP(f.sdp,false,stunPair(i,h.players.indexOf(target)))
        if(me.host)h.signals.set(target.id,{sdp})
        else offer.answer=sdp
      } else if(op==='ready'&&typeof f.ready==='boolean')me.ready=f.ready
      else if(op==='options'&&me.host&&validOptions(game,f.options)){
        h.options={...f.options}
        changed()
      } else if(op==='map'&&me.host&&typeof f.map==='string'&&/^[0-9a-f]{64}$/.test(f.map)){
        h.map=f.map
        changed()
      } else if(op==='transfer'&&me.host&&h.players.some(p=>p.id===f.player&&!p.host)) {
        for(const p of h.players)p.host=p.id===f.player
        changed()
      } else if(op==='start'&&me.host&&h.players.every(p=>p.ready)){
        h.session=id()
        preparePorts(h)
        if(mdns&&ws.readyState===1)send({op:'host'})
      } else return {error:'stale'}
    }
    const me=h.players[i],sdps={}
    if(me.host) {
      for(const [peer,pair] of h.signals)if(pair.answer)sdps[peer]=pair.answer
    } else {
      const offer=h.signals.get(me.id)
      if(offer)sdps[h.players.find(p=>p.host).id]=offer.sdp
    }
    const stunPeers=h.players.filter((p,j)=>me.host!==p.host&&stunPair(i,j)).map(p=>p.id)
    return {room:{...summary(),options:h.options,revision:h.revision,session:h.session,sdps,stunPeers,creator:h.players[0].id,
      players:h.players.map((p,j)=>({...p,me:i===j}))}}
  }
  async function post(op,f) {
    if(hosting) {
      if(hosting.players.length===1&&ws.readyState!==1)throw Error('discovery unavailable')
      return apply(null,op,f)
    }
    if(joined) {
      const result=await joined.request(op,f)
      if(result.error==='missing')joined?.drop()
      if(result.room&&(joined?.ticket||hostIP||!allowStun))result.room.stunPeers=[]
      return result
    }
    if(op==='create') {
      for(const l of links)l.drop()
      hosting={title:f.title,players:[player(f.name,true)],revision:1,links:[null],signals:new Map()}
      tabs?.postMessage({host:self})
      send({op:mdns?'host-mdns':'host'})
      return apply(null,'list')
    }
    if(op==='join') {
      const link=visible.get(f.room)
      if(!link)return missing
      const data=await link.request(op,f)
      if(data.room){
        joined=link
        if(hostIP&&remember)data.paired=await rememberHost(link.key,hostIP)
        if(link.ticket||hostIP||!allowStun)data.room.stunPeers=[]
      }
      return data
    }
    if(op!=='list')return missing
    if(ws.readyState!==1)throw Error('discovery unavailable')
    probe()
    const rooms=[...visible.values()].map(l=>l.summary)
    if(!rooms.length) {
      if(probing?.stun)return {rooms,discovery:'stun'}
      if(failed)return {rooms,discovery:'failed'}
      if(probing)return {rooms,discovery:'checking'}
      // A failed cross-egress probe may simply belong to another LAN.
      if(nearby||Date.now()-lastFailure<15000)return {rooms,discovery:'searching'}
    }
    return {rooms}
  }
  for(let n=0;!self&&n<120&&ws.readyState<2&&!signal?.aborted;n++)await pause(50)
  if(!self){close();throw Error('discovery unavailable')}
  refresh=setInterval(()=>{
    if(ws.readyState!==1||closed)return
    send({op:'list'})
    // The fallback runs independently so it never blocks a same-egress room.
    if(mdns&&!hosting&&!joined&&!visible.size&&!nearby&&(!ids.length||failed))send({op:'nearby'})
  },3000)
  return {post,close,takePort,get hostIP(){return hostIP||joined?.usedIP},allowStun}
}
