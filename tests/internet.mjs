// Drive two complete launchers against the loopback directory and real RTC.
import {fileURLToPath,pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {spawn} from 'node:child_process'
import {once} from 'node:events'
import {readFile,mkdtemp,link,rm,mkdir} from 'node:fs/promises'

async function run(game,directory,installed,custom,archive) {
  const clients=[]
  const testId=crypto.randomUUID().slice(0,6)
  let offline=false
  const sleep=ms=>new Promise(r=>setTimeout(r,ms))
  const pick=(i,sel)=>clients[i].doc.querySelector(sel)
  const room=(i,sel)=>pick(i,(directory?'.lobby ':'.internet ')+sel)
  async function until(action,phase,seconds=15) {
    const end=performance.now()+seconds*1000
    do {
      const result=action()
      if(result)return result
      await sleep(100)
    }while(performance.now()<end)
    throw Error(phase+' '+clients.map(({doc,frame})=>frame+' '+doc.body.innerText.slice(-150)).join(' / '))
  }
  for(let i=0;i<2;i++){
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
    doc.addEventListener('primary-update',e=>{client.frame=e.detail.tick})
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
    if(custom && !i){
      const win=view.contentWindow,drop=new win.DataTransfer()
      if(archive){
        drop.items.add(new win.File([Uint8Array.from(atob(archive),ch=>ch.charCodeAt(0))],game==='ra2'?'host.mmx':'host.yro'))
      }else{
        const {generate}=await import('/random-map.mjs')
        const {text}=generate({size:112,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:2,seed:314})
        drop.items.add(new win.File([text],game==='ra2'?'host.mpr':'host.map'))
      }
      menu.querySelector('[id^=maps]').click()
      await until(()=>!pick(i,'.map-area').inert,'map library')
      pick(i,'.map-console').dispatchEvent(new win.DragEvent('drop',{dataTransfer:drop}))
      await until(()=>pick(i,'.play-map:enabled'),'import')
      if(archive && doc.querySelectorAll('.map-files strong').length!==2)throw Error('Expected two maps')
      pick(i,'.map-console').close()
    }
    const multi=menu.querySelector('.multiplayer')
    if(!multi||multi.disabled||menu.querySelector('.lan,.online'))throw Error('mode controls')
    if(directory) {
      const win=view.contentWindow,request=win.fetch.bind(win)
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
    if(clients.some(c=>c.discovery!==(directory==='assisted'?1:0)))throw Error('Incorrect discovery selection')
    room(0,'button.action').click()
    const button=(i,label)=>Array.from(clients[i].doc.querySelectorAll('.lobby button:enabled')).find(b=>b.textContent===label)
    const join=await until(()=>[...clients[1].doc.querySelectorAll('.lobby .listing')].find(row=>row.textContent.includes(testId))?.querySelector('.join:enabled'),'LAN list')
    join.click()
    await until(()=>clients.every((c,i)=>button(i,'Ready up') && c.doc.querySelectorAll('.lobby [role=tabpanel] > .stack:not([hidden]) .box .seat').length===2),'LAN roster')
    for(const i of [0,1])button(i,'Ready up').click()
  } else {
    room(0,'.create').click()
    await until(()=>room(0,'.start:disabled'),'create')
    if(room(0,'.leave')||room(0,'.back').textContent!=='Back')throw Error('room navigation')
    room(0,'.back').click()
    await until(()=>room(0,'.create:enabled') && !pick(0,'.lobby.in-room'),'back to Internet')
    room(0,'.create').click()
    await until(()=>room(0,'.start:disabled'),'recreate')
    room(1,'.refresh').click()
    const join=await until(()=>room(1,'.listing strong') && [...clients[1].doc.querySelectorAll('.internet .listing')].find(row=>row.querySelector('strong').textContent.startsWith('Team_'+testId+'_0’'))?.querySelector('.join:enabled'),'list')
    join.click()
    await until(()=>clients.every((c,i)=>room(i,'button.ready')&&c.doc.querySelectorAll('.internet [role=tabpanel] > .stack:not([hidden]) .seat').length===2),'roster')
    for(const i of [0,1])room(i,'button.ready').click()
  }
  await until(()=>room(0,'.start:enabled'),'ready')
  const picker=room(0,'select.room-map')
  if(!picker || picker.options.length<2 || room(1,'select.room-map') || !room(0,'select.room-mode'))throw Error('Map permissions')
  if(custom)picker.value=picker.querySelector('optgroup option').value
  else picker.selectedIndex=1
  const chosen=picker.selectedOptions[0].text
  picker.dispatchEvent(new Event('change'))
  await until(()=>room(1,'strong.room-map')?.textContent===(custom?'Download at start':chosen) &&
    clients.every((c,i)=>!room(i,'.start:enabled') && !room(i,'span.ready') && ((custom&&i)||room(i,'.meter img')?.naturalWidth)),'map revision')
  for(const i of [0,1])room(i,directory?'.orders .action':'.orders button.ready').click()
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
  start.click()
  if(directory) {
    await until(()=>clients.every(c=>c.doc.body.classList.contains('playing')),'direct link',40)
    offline=true
  }
  await until(()=>{
    const problem=clients.map(({doc,frame})=>[frame,doc.querySelector('main>div')?.dataset.event,
      doc.querySelector('main p')?.textContent||doc.querySelector('body>[role=status]')?.textContent,
      doc.querySelector('.internet .error,.lobby .error')?.textContent])
    if(problem.some(([, ,e,r])=>e||r))throw Error(JSON.stringify(problem))
    return clients.every(c=>c.frame>=40)
  },'simulation',game==='mental-omega'?240:145)
  const frames=clients.map(c=>c.frame)
  if(Math.abs(frames[0]-frames[1])>2)throw Error('ticks '+frames)
  pick(1,'main > div').dispatchEvent(new Event('gameexit'))
  await until(()=>clients.every(c=>!c.doc.body.classList.contains('playing')),'exit')
  if(custom){
    pick(1,'section:not([hidden]) [id^=maps]').click()
    await until(()=>pick(1,'.map-files strong')?.textContent===chosen,'persistent guest map')
    if(clients[1].doc.querySelectorAll('.map-files strong').length!==1)throw Error('Unexpected guest files')
    pick(1,'.play-map').click()
    await until(()=>pick(1,'.match[open] .map-list option:checked')?.text.endsWith(chosen),'reuse guest map')
    clients[1].frame=0
    pick(1,'.match[open] .start-battle').click()
    await until(()=>clients[1].frame>=30,'guest skirmish',100)
    return {game,chosen,frames,solo:clients[1].frame}
  }
  return {game,chosen,frames}
}

// Web and download launchers under the test origin would otherwise share maps.
let archive
if(process.argv.includes('--pack')){
  const {pack}=await import('./pack-fixture.mjs')
  const {generate}=await import('../web/random-map.mjs')
  archive=pack([314,315].map(seed=>({name:'Arena'+seed,
    text:generate({size:112,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:2,seed}).text}))).toString('base64')
}
const custom=!!archive || process.argv.includes('--custom')
const isolate=custom?`if(window.name==='seat0'||window.name==='seat1'){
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
      const expression='('+run+')(...'+JSON.stringify([game,directory,installed,custom,archive])+')'
      const [host,guest]=[0,1].map(i=>installed.includes(i)?'download':'web')
      const result=installed.length?await mixed(game,expression,installed.length):await runChrome(expression,url,game==='mental-omega'?410000:280000,undefined,isolate)
      console.log({host,guest,...result})
    }
  }
} finally {server?.kill();await launcher?.dispose();await stageServer.dispose()}
