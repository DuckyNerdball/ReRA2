import {localSDP} from './lan-duel.mjs'

const pause=ms=>new Promise(resolve=>setTimeout(resolve,ms))
const valid=(s,n)=>typeof s==='string' && s.length>0 && s.length<=n
const id=()=>crypto.randomUUID()
const missing={error:'missing'}

// The cloud knows only anonymous host IDs. All roster RPCs, including
// negotiation of the separate game channel, travel over a local connection.
const worker='https://rera2-lan-discovery.xingbizhou.workers.dev'
export async function discover(game,build,signal) {
  const localPreview=location.protocol==='http:' && location.port!=='8940'
  const url=new URL('/lan/v1/'+game+'/'+build,localPreview?location.href:worker)
  url.protocol=url.protocol==='https:'?'wss:':'ws:'
  const ws=new WebSocket(url)
  const links=new Set(),visible=new Map(),attempted=new Map()
  let self,hosting,joined,probing,ids=[],closed=false,refresh
  const send=m=>ws.send(JSON.stringify(m))
  function close() {
    closed=true
    clearInterval(refresh)
    ws.close()
    for(const link of links)link.drop()
  }
  function pair(host,remote) {
    const pc=new RTCPeerConnection({iceServers:[]})
    const dc=pc.createDataChannel('directory',{negotiated:true,id:1,ordered:true})
    const timeout=setTimeout(drop,18000)
    let pending,replyTimer,verified=false
    const link={pc,drop,remote,request(op,fields) {
      if(pending||dc.readyState!=='open')return Promise.resolve(missing)
      return new Promise(resolve=>{
        pending=resolve
        replyTimer=setTimeout(drop,4000)
        dc.send(JSON.stringify({op,fields}))
      })
    }}
    links.add(link)
    function drop() {
      if(!links.delete(link))return
      clearTimeout(timeout)
      if(visible.get(remote)===link)visible.delete(remote)
      if(probing===link)probing=null
      if(joined===link)joined=null
      if(hosting?.guest===link)removeGuest()
      clearTimeout(replyTimer)
      pending?.(missing)
      dc.close()
      pc.close()
    }
    dc.onclose=dc.onerror=drop
    pc.onconnectionstatechange=()=>{if(pc.connectionState==='failed')drop()}
    dc.onopen=()=>{
      if(!host)dc.send(JSON.stringify({op:'hello',build,room:remote}))
    }
    dc.onmessage=({data})=>{
      try {
        if(typeof data!=='string'||data.length>24576)return drop()
        const m=JSON.parse(data)
        if(!verified) {
          if(m.op!=='hello'||m.build!==build||m.room!==(host?self:remote))return drop()
          if(host) {
            if(!hosting||hosting.session)return drop()
            dc.send(JSON.stringify({...m,summary:summary()}))
          } else {
            const s=m.summary
            if(s.id!==remote||!valid(s.title,72)||!valid(s.host,40))return drop()
            link.summary=s
            visible.set(remote,link)
            probing=null
          }
          verified=true
          clearTimeout(timeout)
        } else if(host) {
          dc.send(JSON.stringify(apply(link,m.op,m.fields)))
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
      const {pc,remote}=link
      if(offer)await pc.setRemoteDescription({type:'offer',sdp:localSDP(offer)})
      await pc.setLocalDescription()
      while(pc.iceGatheringState!=='complete'&&links.has(link))await pause(50)
      if(links.has(link))send({op:offer?'answer':'offer',id:remote,sdp:localSDP(pc.localDescription.sdp)})
    } catch {link.drop()}
  }
  function probe() {
    if(hosting||joined||probing||links.size>=4)return
    const remote=ids.find(i=>!visible.has(i)&&!(attempted.get(i)>Date.now()))
    if(!remote)return
    attempted.set(remote,Date.now()+22000)
    probing=pair(false,remote)
    describe(probing)
  }
  ws.onmessage=({data})=>{
    const m=JSON.parse(data)
    if(closed)return
    if(m.op==='hello') {
      self=m.id
      send({op:'list'})
    } else if(m.op==='list') {
      ids=m.ids
      for(const [i,l] of visible)if(!ids.includes(i)&&l!==joined)l.drop()
      for(const i of attempted.keys())if(!ids.includes(i))attempted.delete(i)
      probe()
    } else if(m.op==='offer'&&hosting&&links.size<8)describe(pair(true,m.id),m.sdp)
    else if(m.op==='answer'&&probing?.remote===m.id) {
      const l=probing
      l.pc.setRemoteDescription({type:'answer',sdp:localSDP(m.sdp)}).catch(l.drop)
    }
  }
  function summary() {
    return {id:self,title:hosting.title,host:hosting.players.find(p=>p.host).name,
      count:hosting.players.length,capacity:2,build,map:hosting.map}
  }
  const player=(name,host)=>({name,id:id(),host,ready:false})
  function removeGuest() {
    hosting.guest=null
    hosting.players.length=1
    Object.assign(hosting.players[0],{host:true,ready:false})
    hosting.revision++
    hosting.session=null
    hosting.signals=[]
  }
  function apply(link,op,f={}) {
    const h=hosting
    if(!h)return missing
    const i=link?1:0
    if(op==='join') {
      if(!link||f.room!==self||f.build!==build||!valid(f.name,40))return missing
      if(h.guest)return {error:'full'}
      if(h.players[0].name===f.name)return {error:'name'}
      h.guest=link
      h.players[0].ready=false
      h.players.push(player(f.name,false))
      h.revision++
    } else if(link&&link!==h.guest)return missing
    else if(op==='leave') {
      if(link)removeGuest()
      return {rooms:[]}
    } else if(op!=='list') {
      const me=h.players[i]
      if(f.room!==self||f.revision!==h.revision)return {error:'stale'}
      if(h.session) {
        if(op!=='signal'||f.session!==h.session||h.signals[i]||!valid(f.sdp,16384)||
           (!me.host&&!h.signals[1-i]))return {error:'stale'}
        h.signals[i]=localSDP(f.sdp)
      } else if(op==='ready'&&typeof f.ready==='boolean')me.ready=f.ready
      else if(op==='map' && me.host && typeof f.map==='string' && /^[0-9a-f]{64}$/.test(f.map)){
        h.map=f.map
        for(const p of h.players)p.ready=false
        h.revision++
      }
      else if(op==='transfer'&&me.host&&h.players[1-i]&&h.players[1-i].id===f.player) {
        for(const p of h.players){p.host=!p.host;p.ready=false}
        h.revision++
      } else if(op==='start'&&me.host&&h.players.length===2&&h.players.every(p=>p.ready))h.session=id()
      else return {error:'stale'}
    }
    return {room:{...summary(),revision:h.revision,session:h.session,sdp:h.signals[1-i],
      players:h.players.map((p,j)=>({...p,me:i===j}))}}
  }
  async function post(op,f) {
    if(hosting) {
      if(!hosting.guest&&ws.readyState!==1)throw Error('discovery unavailable')
      return apply(null,op,f)
    }
    if(joined) {
      const result=await joined.request(op,f)
      if(result.error==='missing')joined?.drop()
      return result
    }
    if(op==='create') {
      for(const l of links)l.drop()
      hosting={title:f.title,players:[player(f.name,true)],revision:1,signals:[]}
      send({op:'host'})
      return apply(null,'list')
    }
    if(op==='join') {
      const link=visible.get(f.room)
      if(!link)return missing
      const data=await link.request(op,f)
      if(data.room)joined=link
      return data
    }
    if(op!=='list')return missing
    if(ws.readyState!==1)throw Error('discovery unavailable')
    probe()
    return {rooms:[...visible.values()].map(l=>l.summary)}
  }
  for(let n=0;!self&&n<120&&ws.readyState<2&&!signal?.aborted;n++)await pause(50)
  if(!self){close();throw Error('discovery unavailable')}
  refresh=setInterval(()=>{
    if(ws.readyState===1&&!closed)send({op:'list'})
  },3000)
  return {post,close}
}
