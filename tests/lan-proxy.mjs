// Simulate two different proxy exits and mDNS resolution. Signaling, local
// WebRTC transport and the room handshake use the production implementations.
import {createRequire} from 'node:module'
import {readFileSync} from 'node:fs'
import {runChrome} from './rtc-chrome.mjs'
const {Miniflare}=createRequire(import.meta.url)('miniflare')
const read=path=>readFileSync(new URL('../'+path,import.meta.url),'utf8')
const files=Object.fromEntries(['lan-discovery','lan-duel','room-options','paired-host','data-channel','lan-tabs'].map(name=>
  ['/'+name+'.mjs',read('web/'+name+'.mjs')]))
const mf=new Miniflare({
  cf:false,port:0,host:'127.0.0.1',modules:true,compatibilityDate:'2025-09-01',
  durableObjects:{DISCOVERY:'Discovery'},
  script:read('worker/lan.mjs').replace('export default {','const lan={')+`
    const files=${JSON.stringify(files)}
    let connections=0
    export default {fetch(req,env){
      const path=new URL(req.url).pathname
      if(path.startsWith('/lan/')){
        const local=new Request(req)
        local.headers.set('CF-Connecting-IP',connections++?'2001:db8:3::1':'192.0.2.1')
        return lan.fetch(local,env)
      }
      if(path==='/')return new Response('<title>LAN</title>',{headers:{'Content-Type':'text/html'}})
      if(files[path])return new Response(files[path],{headers:{'Content-Type':'text/javascript'}})
      return new Response(null,{status:404})
    }}`
})
async function check(native,tabs,paired){
  const {discover}=await import('./lan-discovery.mjs')
  const ip='192.168.1.43'
  let attempts=0
  const masked=crypto.randomUUID()+'.local'
  let nearby=0,answers=0
  window.WebSocket=class extends WebSocket {
    constructor(...args){
      super(...args)
      this.addEventListener('message',({data})=>{
        if(JSON.parse(data).op==='answer')answers++
      })
    }
    send(data){
      const msg=JSON.parse(data)
      if(msg.op==='nearby')nearby++
      if(data.includes(ip)||data.includes('Test room')||data.includes('Alice'))throw Error('Cloud metadata')
      super.send(data)
    }
  }
  if(!tabs)window.SharedWorker=undefined
  if(tabs)window.RTCPeerConnection=class {constructor(){throw Error('Unexpected WebRTC probe')}}
  else if(!native)window.RTCPeerConnection=class extends RTCPeerConnection {
    get localDescription(){
      const {sdp,type}=super.localDescription
      return {type,sdp:sdp.replace(/^(a=candidate:\S+ 1 udp \d+ )127\.0\.0\.1 /gm,'$1'+masked+' ')
        .replace(/^c=IN IP4 .+$/gm,'c=IN IP4 0.0.0.0')}
    }
    addIceCandidate(value){
      if(!value.candidate.includes(ip))throw Error('Unexpected manual address')
      attempts++
      return super.addIceCandidate({...value,candidate:value.candidate.replace(ip,'127.0.0.1')})
    }
    setRemoteDescription({sdp,type}){
      if(paired){
        // Drop mDNS, remap the trusted IPv4 onto the isolated loopback.
        sdp=sdp.split('\r\n').filter(l=>!l.includes(masked)&&l!=='a=end-of-candidates').join('\r\n')
        return super.setRemoteDescription({type,sdp:sdp.replaceAll(ip,'127.0.0.1')})
      }
      const candidates=sdp.split('\r\n').filter(l=>l.startsWith('a=candidate:'))
      if(!candidates.length||candidates.some(l=>!l.includes(' '+masked+' ')))throw Error('Non-mDNS probe')
      return super.setRemoteDescription({type,sdp:sdp.replaceAll(masked,'127.0.0.1')})
    }
  }
  const build='a'.repeat(64)
  const a=await discover('yuri',build)
  let b=await discover('yuri',build,null,paired?ip:undefined,paired),again=false
  try {
    const {room}=await a.post('create',{name:'Alice',title:'Test room',build})
    if((await b.post('list')).rooms.length)throw Error('Unverified room')
    const end=Date.now()+16000
    while(Date.now()<end){
      await new Promise(r=>setTimeout(r,150))
      const [row]=(await b.post('list')).rooms
      if(!row)continue
      if((!tabs&&!nearby)||row.id!==room.id||row.title!=='Test room')throw Error('Discovery')
      const join=await b.post('join',{room:row.id,name:'Bob',build})
      if(join.room?.count!==2||(await a.post('list')).room.players[1]?.name!=='Bob')throw Error('Join')
      const settings={room:row.id,revision:join.room.revision,options:{credits:7000,units:0,speed:5,shortGame:false,redeploy:false,crates:true,superWeapons:true}}
      if(!(await b.post('options',settings)).error)throw Error('Guest changed rules')
      if(!(await a.post('options',{...settings,options:{...settings.options,units:11}})).error)throw Error('Invalid units')
      if(!(await a.post('options',{...settings,options:{...settings.options,crates:1}})).error)throw Error('Invalid switch')
      await a.post('options',settings)
      if((await b.post('list')).room.options?.speed!==5)throw Error('Missing rules')
      if(paired&&!again){
        if(!join.paired)throw Error('No pairing')
        await b.post('leave',{})
        b.close()
        again=true
        b=await discover('yuri',build)
        continue
      }
      if(paired&&(!attempts||!row.paired||b.hostIP!==ip))throw Error('No automatic LAN retry')
      return {nearby,answers,native,tabs,joined:true,attempts}
    }
    throw Error('No verified room after '+nearby+' requests, '+answers+' answers')
  } finally {a.close();b.close()}
}
const native=process.argv.includes('--native')
const tabs=process.argv.includes('--tabs')
process.env.TEST_RTC_LOOPBACK=native||tabs?'0':'1'
try {console.log(await runChrome('('+check+')('+native+','+tabs+','+process.argv.includes('--paired')+')',(await mf.ready).href))}
finally {await mf.dispose()}
