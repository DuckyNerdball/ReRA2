// Drive complete launchers against the loopback directory and real RTC.
import {fileURLToPath,pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {spawn} from 'node:child_process'
import {basename} from 'node:path'
import {createHash} from 'node:crypto'
import {once} from 'node:events'
import {readFile,mkdtemp,link,rm,mkdir} from 'node:fs/promises'

async function run(game,directory,installed,custom,archive,count,slow,abortLoad,source,tabs,latency,probe,ip,gameSpeed) {
  const clients=[]
  // Increasing delay preserves ordering. Only delay match traffic, leaving
  // signaling, map download, readiness and browser scheduling unchanged.
  const jitter=latency==='jitter',bursts=latency==='bursts',pace=latency==='pace'
  // Fixed RTT, then variable RTT, then return to the original link.
  const rtts=pace?[0,600,[611,562,605,573,717,663,591,845,525],0]:
    bursts?[520,660,60]:jitter?[80,160,240]:[0,10,40,100,160,240,320]
  const span=pace?450:bursts?240:jitter?128:64
  if(latency&&(tabs||count!==2||custom))throw Error('Latency test needs two RTC peers and a stock map')
  const testId=crypto.randomUUID().slice(0,6)
  let offline=false
  const sleep=ms=>new Promise(r=>setTimeout(r,ms))
  const pick=(i,sel)=>clients[i].doc.querySelector(sel)
  const room=(i,sel)=>pick(i,(directory?'.lobby ':'.internet ')+sel)
  async function until(action,phase,seconds=15) {
    const end=performance.now()+seconds*1000
    do {
      if(phase==='per-seat loading' || phase==='loading roster'){
        const failure=clients.map(c=>c.doc.querySelector('main p,body>[role=status]:not(:empty),.lobby .error:not(:empty)')?.textContent).find(Boolean)
        if(failure)throw Error(phase+' '+failure)
      }
      const result=action()
      if(result)return result
      await sleep(100)
    }while(performance.now()<end)
    throw Error(phase+' '+clients.map(({doc,frame})=>frame+' '+doc.body.innerText.slice(-150)).join(' / '))
  }
  for(let i=0;i<count;i++){
    const view=document.createElement('iframe')
    view.style.cssText='position:absolute;top:0;left:'+i*49+'%;transform-origin:top left;transform:scale(.35)'
    view.width=1024
    view.height=768
    view.name='seat'+i
    view.src=(installed.includes(i)?'/download':'')+'/index.html#measure'
    const loaded=new Promise(r=>view.onload=r)
    document.body.append(view)
    await loaded
    if(custom && (await view.contentWindow.navigator.storage.getDirectory()).name!==view.name)
      throw Error('Expected isolated storage for '+view.name)
    const doc=view.contentDocument
    const client={doc,frame:0}
    clients.push(client)
    client.samples=[]
    doc.addEventListener('primary-update',e=>{
      client.frame=e.detail.tick
      if(client.frame>0)client.matchOptions=e.detail.matchOptions
      if(latency&&client.frame>0&&client.frame!==client.samples.at(-1)?.frame)
        client.samples.push({frame:client.frame,time:performance.now(),ahead:e.detail.ahead,wait:e.detail.networkWait,pace:e.detail.paceMs})
    })
    if(latency){
      view.contentWindow.SharedWorker=undefined // model two different computers
      const proto=view.contentWindow.RTCDataChannel.prototype,send=proto.send
      let deliverAt=0
      const delayed=[]
      function flush(){
        const now=performance.now()
        while(delayed.length&&delayed[0].at<=now){
          const {channel,bytes}=delayed.shift()
          if(channel.readyState==='open')send.call(channel,bytes)
        }
        if(delayed.length)setTimeout(flush,Math.ceil(delayed[0].at-now))
      }
      client.packets=0
      proto.send=function(bytes){
        if(this.label==='match'&&client.frame>0){
          client.packets++
          const rtt=rtts[Math.min(rtts.length-1,Math.floor(client.frame/span))]
          let delay=(Array.isArray(rtt)?rtt[Math.floor(client.frame/36)%rtt.length]:rtt)/2
          if(bursts){
            // The last phase groups host deliveries into half-second bursts.
            // Never let a newer packet overtake an earlier delayed one.
            const now=performance.now()
            const due=i===0&&delay===30?Math.ceil((now+delay)/520)*520:now+delay
            deliverAt=Math.max(deliverAt,due)
            delay=Math.ceil(deliverAt-now)
          }else if(jitter){
            // Deterministic one-way bursts without reordering reliable data.
            const now=performance.now()
            deliverAt=Math.max(deliverAt+1,now+delay+(client.packets%11===0?60:0))
            delay=Math.ceil(deliverAt-now)
          }
          if(delay||delayed.length){
            delayed.push({at:performance.now()+delay,channel:this,bytes})
            if(delayed.length===1)setTimeout(flush,delay)
            return
          }
        }
        return send.call(this,bytes)
      }
    }
    const cover=await until(()=>pick(i,'nav>button[data-game="'+game+'"]'),'covers')
    cover.click()
    if(installed.includes(i)) {
      const win=view.contentWindow
      win.showDirectoryPicker=undefined
      win.HTMLInputElement.prototype.click=function(){window.folder=this}
      pick(i,'section:not([hidden]) .pick').click()
      await until(()=>pick(i,'section:not([hidden]) .extras .pick') || (pick(i,'section:not([hidden]) .skirmish')?.disabled===false && !pick(i,'section:not([hidden]) .panel > .pick')),'installation',30)
      delete win.HTMLInputElement.prototype.click
    }
    const menu=pick(i,'section:not([hidden])')
    if(source){
      const {browserStore}=await import('/files.mjs')
      const {listMaps}=await import('/maps.mjs')
      const store=await browserStore(view.contentWindow.navigator.storage.getDirectory())
      client.maps=()=>listMaps(store,game==='mental-omega'?'mo':game)
      if((await client.maps()).length)throw Error('Expected empty map library')
    }
    if(custom && !i){
      const win=view.contentWindow,drop=new win.DataTransfer()
      if(source){
        drop.items.add(new win.File([Uint8Array.from(atob(source.base64),ch=>ch.charCodeAt(0))],source.name))
      }else if(archive){
        drop.items.add(new win.File([Uint8Array.from(atob(archive),ch=>ch.charCodeAt(0))],game==='ra2'?'host.mmx':'host.yro'))
      }else{
        const {generate}=await import('/random-map.mjs')
        const {text}=generate({size:112,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:Math.max(2,count),seed:314})
        drop.items.add(new win.File([count===1?text.replace('MinPlayer=2','MinPlayer=1'):text],game==='ra2'?'host.mpr':'host.map'))
      }
      menu.querySelector('[id^=maps]').click()
      await until(()=>!pick(i,'.map-area').inert,'map library')
      pick(i,'.map-console').dispatchEvent(new win.DragEvent('drop',{dataTransfer:drop}))
      await until(()=>pick(i,'.play-map:enabled') && !pick(i,'.map-area').inert,'import')
      if(archive && doc.querySelectorAll('.map-files strong').length!==2)throw Error('Expected two maps')
      pick(i,'.map-console').close()
    }
    const multi=menu.querySelector('.multiplayer')
    if(!multi||multi.disabled||menu.querySelector('.lan,.online'))throw Error('mode controls')
    if(directory) {
      const win=view.contentWindow,request=win.fetch.bind(win)
      if(probe||ip){
        win.SharedWorker=undefined
        client.stun=0
        win.RTCPeerConnection=class extends win.RTCPeerConnection {
          constructor(options){
            super(probe==='mock'?{iceServers:[]}:options)
            this.mapped=options.iceServers.length>0
            if(this.mapped){
              if(options.iceServers.some(s=>s.urls!=='stun:stun.cloudflare.com:3478'))throw Error('Unexpected ICE server')
              client.stun++
            }
          }
          get localDescription(){
            const desc=super.localDescription
            if(!desc||probe!=='mock')return desc
            // Simulate blocked local checks, then a loopback STUN mapping.
            const sdp=desc.sdp.split('\r\n').map(line=>{
              if(!line.startsWith('a=candidate:'))return line
              if(!/^a=candidate:\S+ 1 udp \d+ 127\.0\.0\.1 /i.test(line))return ''
              return this.mapped?line.replace('typ host','typ srflx raddr 0.0.0.0 rport 0'):
                line.replace(/127\.0\.0\.1 \d+ /,'127.0.0.1 9 ')
            }).filter(Boolean).join('\r\n')+'\r\n'
            return {type:desc.type,sdp}
          }
        }
      }
      if(tabs){
        // Simulate a separate browser on the last seat of a mixed room.
        if(tabs==='mixed' && i===count-1)win.SharedWorker=undefined
        client.rtc=0
        win.RTCPeerConnection=class extends win.RTCPeerConnection {
          constructor(...args){super(...args);client.rtc++}
        }
      }
      client.discovery=0
      win.WebSocket=class extends win.WebSocket {
        constructor(url,...args) {
          super(url,...args)
          if(new URL(url).pathname.startsWith('/lan/'))client.discovery++
        }
      }
      win.fetch=(url,options)=>{
        if(url==='http://rera2.local:8942/lan/v1')return Promise.reject(Error('No mDNS publisher'))
        if(url!=='http://127.0.0.1:8942/lan/v1')return request(url,options)
        if(offline||directory==='assisted')return Promise.reject(Error('Directory disconnected'))
        return request(directory+'/lan/v1',options)
      }
      multi.click()
      await until(()=>room(i,'button.action:enabled'),'LAN directory')
      if(ip&&i){
        room(i,'.configure').click()
        room(i,'input[name=server]').value=ip
        room(i,'.web-host').click()
        await until(()=>room(i,'button.action:enabled')&&pick(i,'.lobby .light').textContent.includes('Web host'),'web IP')
      }
      room(i,'input[name=player]').value='联机_'+testId+'_'+i
      continue
    }
    multi.click()
    const tab=network=>pick(i,'.lobby[open] [role=tab][data-network='+network+']')
    if(!tab('lan')||!tab('internet')||tab('internet').disabled)throw Error('network tabs')
    if(i===0){
      if(tab('lan').getAttribute('aria-selected')!=='true')throw Error('default network')
      tab('internet').click()
      tab('lan').click()
      if(pick(i,'.internet')||pick(i,'.lobby .create'))throw Error('stale panel')
      tab('internet').click()
    }else if(tab('internet').getAttribute('aria-selected')!=='true')throw Error('remembered network')
    await until(()=>room(i,'.create:enabled'),'directory')
    room(i,'input').value='Team_'+testId+'_'+i
  }
  if(directory) {
    if(clients.some((c,i)=>c.discovery!==(directory==='assisted'?(ip&&i?2:1):0)))throw Error('Incorrect discovery selection')
    room(0,'button.action').click()
    const button=(i,label)=>Array.from(clients[i].doc.querySelectorAll('.lobby button:enabled')).find(b=>b.textContent===label)
    for(let i=1;i<count;i++){
      const join=await until(()=>[...clients[i].doc.querySelectorAll('.lobby .listing')].find(row=>row.textContent.includes(testId))?.querySelector('.join:enabled'),'LAN list',35)
      join.click()
      await until(()=>button(i,'Ready up'),'guest admission')
    }
    await until(()=>clients.every((c,i)=>button(i,'Ready up') && c.doc.querySelectorAll('.lobby .box .seat').length===count),'LAN roster')
    if(count===2)for(const i of [0,1])button(i,'Ready up').click()
  } else {
    room(0,'.create').click()
    await until(()=>room(0,'.start:disabled'),'create')
    if(room(0,'.leave')||room(0,'.back').textContent!=='Back')throw Error('room navigation')
    room(0,'.back').click()
    await until(()=>room(0,'.create:enabled') && !pick(0,'.lobby.in-room'),'back to Internet')
    room(0,'.create').click()
    await until(()=>room(0,'.start:disabled'),'recreate')
    for(let i=1;i<count;i++){
      room(i,'.refresh').click()
      const join=await until(()=>[...clients[i].doc.querySelectorAll('.internet .listing')].find(row=>row.querySelector('strong').textContent.startsWith('Team_'+testId+'_0’'))?.querySelector('.join:enabled'),'list')
      join.click()
      await until(()=>room(i,'button.ready'),'guest admission')
    }
    await until(()=>clients.every((c,i)=>room(i,'button.ready')&&c.doc.querySelectorAll('.internet .seat').length===count),'roster')
    if(count===2)for(const i of [0,1])room(i,'button.ready').click()
  }
  if(count===2)await until(()=>room(0,'.start:enabled'),'ready')
  // Change each room rule after both players are ready. The guest
  // sees only the server-confirmed value, including zeros, across map changes.
  const edits=gameSpeed!==null?(gameSpeed===4?null:{speed:gameSpeed}):
    !latency&&count===2&&!custom&&game!=='mental-omega'?{speed:3,credits:7500,units:0,shortGame:false,redeploy:false,crates:true,superWeapons:true}:null
  if(edits){
    for(const [key,n] of Object.entries(edits)){
      if(typeof n==='boolean'){
        const field='.rules [data-option='+key+']'
        const toggle=room(0,field)
        if(!toggle.matches('button[role=switch]:enabled')||toggle.ariaChecked!==String(!n)||
           room(1,'.rules button')||room(1,field).classList.contains('on')===n)throw Error('Switch permissions')
        toggle.click()
        await until(()=>clients.every((c,i)=>room(i,field)?.classList.contains('on')===n &&
          !room(i,'span.ready')&&!room(i,'.start:enabled'))&&room(0,field)?.ariaChecked===String(n),'switch '+key)
        continue
      }
      const slider=room(0,'.rules input[name='+key+']')
      if(!slider || slider.disabled || room(1,'.rules input'))throw Error('Option permissions')
      slider.value=String(n)
      slider.dispatchEvent(new Event('input'))
      const field='.rules output[data-option='+key+']',value=n.toLocaleString('en-US')
      if(room(0,field).value!==value||room(1,field).value===value)throw Error('Local slider preview')
      slider.dispatchEvent(new Event('change'))
      await until(()=>clients.every((c,i)=>room(i,field)?.value===value && !room(i,'span.ready')&&
        !room(i,'.start:enabled'))&&room(0,'.rules input:enabled'),'room option '+key)
    }
    for(const i of clients.keys())room(i,directory?'.orders .action':'.orders button.ready').click()
    await until(()=>room(0,'.start:enabled'),'ready after rule changes')
  }
  const picker=room(0,'select.room-map')
  if(!picker || picker.options.length<2 || (count>1&&room(1,'select.room-map')) || !room(0,'select.room-mode'))throw Error('Map permissions')
  if(custom)picker.value=picker.querySelector('optgroup option').value
  else if(count>2)picker.value=[...picker.options].find(o=>game==='mental-omega'?o.text.startsWith('(8)'):o.text.includes('2-8)')).value
  else picker.selectedIndex=1
  const chosen=picker.selectedOptions[0].text
  picker.dispatchEvent(new Event('change'))
  await until(()=>room(0,'select.room-map').selectedOptions[0].text===chosen && clients.slice(1).every((c,i)=>room(i+1,'strong.room-map')?.textContent===(custom?'Download at start':chosen)) &&
    clients.every((c,i)=>!room(i,'.start:enabled') && !room(i,'span.ready') && ((custom&&i)||room(i,'.meter img')?.naturalWidth)),'map revision')
  for(const i of clients.keys())room(i,directory?'.orders .action':'.orders button.ready').click()
  const start=await until(()=>room(0,'.start:enabled'),'ready after map change')
  for(const {doc} of clients)if(!doc.querySelector('.lobby [role=tab][aria-selected=false]:disabled'))
    throw Error('network switch available in room')
  if(game==='mental-omega' && !custom)await until(()=>clients.every(c=>c.doc.querySelector('.lobby .meter img')?.naturalWidth),'MO preview')
  for(const {doc} of clients) {
    const lobby=doc.querySelector('.lobby.in-room')
    if(!lobby||lobby.clientWidth!==doc.documentElement.clientWidth||lobby.clientHeight!==doc.documentElement.clientHeight||
      (!custom&&!lobby.querySelector('.meter img')?.naturalWidth)||lobby.querySelectorAll('.rules .rule').length!==7)
      throw Error('battle console layout')
  }
  let resume
  if(slow){
    const win=clients[count-1].doc.defaultView,fetch=win.fetch.bind(win)
    const hold=new Promise(resolve=>{resume=resolve})
    if(slow==='native'){
      // Stop the engine at its next cooperative yield after it actually drew
      // the original loading art. RTC and the HTML progress UI keep running.
      const next=win.scheduler.yield.bind(win.scheduler)
      win.scheduler.yield=()=>{
        if(win.document.querySelector('.deployment[data-phase=map]')){
          win.scheduler.yield=next
          clients[count-1].held=true
          return hold
        }
        return next()
      }
    }else win.fetch=async(url,options)=>{
      if(String(url).endsWith('.wasm'))await hold
      return fetch(url,options)
    }
  }
  if(source){
    const [map]=await clients[0].maps()
    if(map.digest!==source.digest || (map.name && map.name!==chosen))throw Error('Incorrect host map')
    for(const c of clients.slice(1))if((await c.maps()).length)throw Error('Guest already has map')
  }
  start.click()
  if(directory) {
    await until(()=>clients.every(c=>c.doc.body.classList.contains('playing')),'direct link',40)
    if(tabs){
      const expected=clients.map((_,i)=>tabs==='mixed'&&(i===0||i===count-1)?2:0)
      if(clients.some((c,i)=>c.rtc!==expected[i]))throw Error('Unexpected RTC counts '+clients.map(c=>c.rtc))
    }
    if(probe==='mock'&&clients.some(c=>c.stun!==2))throw Error('Expected discovery and game STUN')
    if(ip&&clients.some(c=>c.stun))throw Error('Unexpected STUN for manual IP')
    offline=true
  }
  await until(()=>clients.every(c=>c.doc.querySelectorAll('.load-player [role=progressbar]').length===count),'loading roster',40)
  if(slow){
    await until(()=>clients.every(c=>{
      if(slow==='native' && !clients[count-1].held)return false
      const bars=[...c.doc.querySelectorAll('.load-player [role=progressbar]')]
      return bars.length===count && bars.every((bar,i)=>bar.getAttribute('aria-label').includes(testId+'_'+i) &&
        (i===count-1?+bar.ariaValueNow<100&&+bar.ariaValueNow>0:+bar.ariaValueNow===100))
    }),'per-seat loading',Math.max(150,40*count))
    await sleep(400)
    if(clients.some(c=>c.frame>0||!c.doc.querySelector('.deployment')))throw Error('premature start')
    if(slow==='native'){
      for(const c of clients){
        const canvas=c.doc.querySelector('main canvas')
        if(!canvas || !c.doc.querySelector('.deployment[data-phase=map]') ||
           canvas.getContext('2d').getImageData(0,0,canvas.width,canvas.height).data.some((v,i)=>i%4!==3 && v))
          throw Error('native loading frame escaped')
      }
    }
    if(abortLoad){
      pick(count-1,'main > div').dispatchEvent(new Event('gameexit'))
      resume()
      await until(()=>clients.every(c=>!c.doc.body.classList.contains('playing')),'abort load',25)
      if(clients.some(c=>c.frame>0))throw Error('started with a missing player')
      return {game,chosen,aborted:true,frames:clients.map(c=>c.frame)}
    }
    resume()
  }
  await until(()=>{
    const problem=clients.map(({doc,frame})=>[frame,doc.querySelector('main>div')?.dataset.event,
      doc.querySelector('main p')?.textContent||doc.querySelector('body>[role=status]')?.textContent,
      doc.querySelector('.internet .error,.lobby .error')?.textContent])
    if(problem.some(([, ,e,r])=>e||r))throw Error(JSON.stringify(problem))
    return clients.every(c=>c.frame>=(latency?rtts.length*span:40))
  },'simulation',pace?270:game==='mental-omega'?240:145)
  if(edits&&clients.some(c=>Object.keys(edits).some(k=>c.matchOptions?.[k]!==edits[k])))
    throw Error('Engine room options mismatch '+JSON.stringify(clients.map(c=>c.matchOptions)))
  const frames=clients.map(c=>c.frame)
  if(clients.some(c=>c.doc.querySelector('.deployment')))throw Error('loading panel still visible')
  if(Math.max(...frames)-Math.min(...frames)>(pace||bursts?32:latency?6:2))throw Error('ticks '+frames)
  pick(count-1,'main > div').dispatchEvent(new Event('gameexit'))
  await until(()=>clients.every(c=>!c.doc.body.classList.contains('playing')),'exit')
  // Read persisted guest copies after the match, independently of the in-memory snapshot.
  const transfer=probe||ip?{stun:clients.map(c=>c.stun)}:{}
  if(pace){
    transfer.gameSpeed=gameSpeed
    if(clients.some(c=>c.matchOptions?.speed!==gameSpeed))throw Error('Pacing changed room speed')
  }
  const warmup=pace?150:14
  if(latency)transfer.speed=rtts.map((rtt,index)=>({
    addedRttMs:rtt,groupMs:bursts&&index===2?520:0,
    ...(pace?{paceMs:clients.map(c=>+c.samples.findLast(s=>s.frame<(index+1)*span-2).pace.toFixed(1))}:{}),
    longestGapMs:clients.map(({samples})=>{
      const window=samples.filter(s=>s.frame>=index*span+(bursts?80:warmup)&&s.frame<(index+1)*span-2)
      return Math.round(Math.max(...window.slice(1).map((s,i)=>s.time-window[i].time)))
    }),
    ahead:clients.map(c=>c.samples.findLast(s=>s.frame<(index+1)*span-2)?.ahead),
    waitMs:clients.map(({samples})=>{
      const window=samples.filter(s=>s.frame>=index*span+warmup&&s.frame<(index+1)*span-2)
      return Math.round(window.at(-1).wait-window[0].wait)
    }),
    stepsPerSecond:clients.map(({samples,packets})=>{
      const first=samples.find(s=>s.frame>=index*span+warmup)
      const last=samples.findLast(s=>s.frame<(index+1)*span-2)
      if(packets<200||!first||!last||last.frame-first.frame<36)throw Error('Insufficient RTC samples')
      return +(1000*(last.frame-first.frame)/(last.time-first.time)).toFixed(1)
    })
  }))
  if(source){
    for(const [i,c] of clients.entries()){
      const stored=await c.maps()
      if(stored.length!==1 || stored[0].digest!==source.digest)throw Error('Saved map mismatch at seat '+i)
    }
    Object.assign(transfer,{verifiedGuests:clients.length-1,sha256:source.digest})
  }
  if(custom&&count===2){
    pick(1,'section:not([hidden]) [id^=maps]').click()
    await until(()=>pick(1,'.map-files strong')?.textContent===chosen,'persistent guest map')
    if(clients[1].doc.querySelectorAll('.map-files strong').length!==1)throw Error('Unexpected guest files')
    pick(1,'.play-map').click()
    await until(()=>pick(1,'.match[open] .map-list option:checked')?.text.endsWith(chosen),'reuse guest map')
    clients[1].frame=0
    pick(1,'.match[open] .start-battle').click()
    await until(()=>clients[1].frame>=30,'guest skirmish',100)
    return {game,chosen,frames,...transfer,solo:clients[1].frame}
  }
  return {game,chosen,frames,...transfer}
}

// Web and download launchers under the test origin would otherwise share maps.
let archive,source
if(process.env.TEST_MAP){
  if(!process.env.TEST_GAME || process.argv.includes('--pack'))throw Error('TEST_MAP requires TEST_GAME and no --pack')
  const bytes=await readFile(process.env.TEST_MAP)
  source={name:basename(process.env.TEST_MAP),base64:bytes.toString('base64'),
    digest:createHash('sha256').update(bytes).digest('hex')}
}
if(process.argv.includes('--pack')){
  const {pack}=await import('./pack-fixture.mjs')
  const {generate}=await import('../web/random-map.mjs')
  archive=pack([314,315].map(seed=>({name:'Arena'+seed,
    text:generate({size:112,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:2,seed}).text}))).toString('base64')
}
const pace=process.argv.includes('--pace')
const gameSpeed=process.env.TEST_SPEED!==undefined?Number(process.env.TEST_SPEED):pace?6:null
if(gameSpeed!==null&&(!Number.isInteger(gameSpeed)||gameSpeed<0||gameSpeed>6))throw Error('TEST_SPEED must be 0–6')
const count=Number(process.env.TEST_PLAYERS||2)
const tabs=process.argv.includes('--mixed-tabs')?'mixed':process.argv.includes('--tabs')?'local':null
if(tabs && (!process.argv.includes('--assisted')||count<(tabs==='mixed'?3:2)))
  throw Error('Tab tests require --assisted and at least two seats (three for mixed)')
const abortLoad=process.argv.includes('--abort-load')
const slow=abortLoad||process.argv.includes('--native-slow')?'native':process.argv.includes('--slow')
if(!Number.isInteger(count)||count<1||count>8)throw Error('Expected TEST_PLAYERS in 1–8')
const custom=!!source || (count===1 && process.env.TEST_GAME!=='mental-omega') || !!archive || process.argv.includes('--custom')
const isolate=custom?`if(/^seat[0-7]$/.test(window.name)){
  const get=navigator.storage.getDirectory.bind(navigator.storage),seat=window.name
  navigator.storage.getDirectory=async()=>(await get()).getDirectoryHandle(seat,{create:true})
}`:undefined
const root=process.env.TEST_STAGE?pathToFileURL(process.env.TEST_STAGE+'/'):stage
const download=process.env.TEST_DOWNLOAD && pathToFileURL(process.env.TEST_DOWNLOAD+'/site/')
const matrix=process.argv.includes('--matrix')
const cross=process.argv.includes('--cross')
if((matrix||cross) && (!download || process.argv.includes('--assisted')))
  throw Error('Use TEST_DOWNLOAD for the local matrix')
if(cross && (matrix||process.argv.includes('--lan')))throw Error('Use --cross alone')
let port=0
if((matrix||cross) && !process.argv.includes('--lan')){
  const {ra2,yuri}=JSON.parse(await readFile(new URL('versions.json',download)))
  if(ra2.onlineOrigin!==yuri.onlineOrigin||!/^http:\/\/127\.0\.0\.1:\d+$/.test(ra2.onlineOrigin))
    throw Error('Tests require a loopback preview package')
  port=Number(new URL(ra2.onlineOrigin).port)
}
const deployed=process.argv.includes('--deployed-lan') || process.argv.includes('--deployed-online')
const stageServer=deployed?{url:'http://127.0.0.1:8940/',dispose(){}}:await rtcStage(null,root,download,port)
let url=stageServer.url,launcher
async function mixed(game,expression,count) {
  const index=JSON.parse(await readFile(new URL('versions.json',download)))
  const dir=await mkdtemp(fileURLToPath(new URL('../lan-install-',root)))
  try {
    const mo=game==='mental-omega'?JSON.parse(await readFile(new URL('omega/files.json',root))):null
    const ids=new Map(mo?[...mo.base,...mo.patch]:[])
    for(const {path,digest,base} of index[game].required){
      if(path.includes('/'))await mkdir(dir+'/'+path.slice(0,path.lastIndexOf('/')),{recursive:true})
      const file=mo&&!base?'omega/files/'+ids.get(path)+'.bin':'objects/sha256/'+digest.slice(0,2)+'/'+digest
      await link(new URL(file,root),dir+'/'+path)
    }
    return await runChrome('window.matchTest='+expression+';true',url,game==='mental-omega'?330000:200000,async(_,call)=>{
      for(let picker=0;picker<count;picker++){
        const {result}=await call('Runtime.evaluate',{expression:`new Promise(resolve=>{
          const timeout=setTimeout(()=>{clearInterval(id);resolve(null)},30000)
          const id=setInterval(()=>{
            if(!window.folder)return
            clearInterval(id)
            clearTimeout(timeout)
            resolve(window.folder)
            delete window.folder
          },50)
        })`,awaitPromise:true})
        if(!result.objectId) {
          const failure=await call('Runtime.evaluate',{expression:'Promise.race([window.matchTest,Promise.resolve()])',awaitPromise:true})
          throw Error(failure.exceptionDetails?.exception?.description||'Missing installation picker '+picker)
        }
        await call('DOM.setFileInputFiles',{objectId:result.objectId,files:[dir]})
      }
      const out=await call('Runtime.evaluate',{expression:'window.matchTest',awaitPromise:true,returnByValue:true})
      if(out.exceptionDetails)throw Error(out.exceptionDetails.exception.description)
      return out.result.value
    },isolate)
  } finally {await rm(dir,{recursive:true})}
}
let server,directory
try {
  if(cross) {
    launcher=await rtcStage(null,root,download,8941)
    url=launcher.url
  }
  if(process.argv.includes('--deployed-lan')||process.argv.includes('--assisted'))directory='assisted'
  else if(process.argv.includes('--lan')) {
    const script=matrix?fileURLToPath(new URL('../lan.py',download)):'tools/lan.py'
    server=spawn('python3',['-B',script,'--port','0','--allow-origin',new URL(url).origin],{stdio:['ignore','pipe','inherit']})
    const [line]=await once(server.stdout,'data')
    directory=new URL(String(line).trim().split(' ').pop()).origin
  }
  for(const game of process.env.TEST_GAME?[process.env.TEST_GAME]:['ra2','yuri']) {
    const pairs=cross?[[0,1]]:matrix?[[],[0],[1],[0,1]]:[download && directory?[game==='ra2'?0:1]:[]]
    for(const installed of pairs){
      const expression='('+run+')(...'+JSON.stringify([game,directory,installed,custom,archive,count,slow,abortLoad,source,tabs,pace?'pace':process.argv.includes('--bursts')?'bursts':process.argv.includes('--jitter')?'jitter':process.argv.includes('--latency'),
        process.argv.includes('--stun-fallback')?'mock':process.argv.includes('--separate')?'native':null,process.env.TEST_HOST_IPV4,gameSpeed])+')'
      const [host,guest]=[0,1].map(i=>installed.includes(i)?'download':'web')
      const result=installed.length?await mixed(game,expression,installed.length):await runChrome(expression,url,Math.max(55000*count,pace?390000:game==='mental-omega'?410000:280000),undefined,isolate)
      console.log(result.speed?JSON.stringify(result):{host,guest,...result})
    }
  }
} finally {server?.kill();await launcher?.dispose();await stageServer.dispose()}
