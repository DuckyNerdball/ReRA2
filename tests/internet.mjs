// Drive two complete launchers against the loopback directory and real RTC.
import {fileURLToPath,pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'
import {spawn} from 'node:child_process'
import {once} from 'node:events'
import {readFile,mkdtemp,link,rm} from 'node:fs/promises'

async function run(game,directory,installed) {
  const clients=[]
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
    view.src=(installed.includes(i)?'/download':'')+'/index.html#measure'
    const loaded=new Promise(r=>view.onload=r)
    document.body.append(view)
    await loaded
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
      await until(()=>pick(i,'section:not([hidden]) .skirmish')?.disabled===false,'installation',30)
      delete win.HTMLInputElement.prototype.click
      if(pick(i,'section:not([hidden]) .online'))throw Error('download has Internet entry')
    }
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
        if(url!=='http://127.0.0.1:8942/lan/v1')return request(url,options)
        if(offline||directory==='assisted')return Promise.reject(Error('Directory disconnected'))
        return request(directory+'/lan/v1',options)
      }
      pick(i,'section:not([hidden]) .lan').click()
      await until(()=>room(i,'button.action:enabled'),'LAN directory')
      room(i,'input[name=player]').value='联机_'+i
      continue
    }
    const online=pick(i,'section:not([hidden]) .online')
    if(!online||online.disabled||!pick(i,'section:not([hidden]) .lan'))throw Error('mode controls')
    online.click()
    await until(()=>room(i,'.create:enabled'),'directory')
    room(i,'input').value='Team_'+i
  }
  if(directory) {
    if(clients.some(c=>c.discovery!==(directory==='assisted'?1:0)))throw Error('Incorrect discovery selection')
    room(0,'button.action').click()
    const button=(i,label)=>Array.from(clients[i].doc.querySelectorAll('.lobby button:enabled')).find(b=>b.textContent===label)
    const join=await until(()=>button(1,'Join'),'LAN list')
    join.click()
    await until(()=>clients.every((c,i)=>button(i,'Ready up') && c.doc.querySelectorAll('.lobby .stack:not([hidden]) .box .seat').length===2),'LAN roster')
    for(const i of [0,1])button(i,'Ready up').click()
  } else {
    room(0,'.create').click()
    await until(()=>room(0,'.start:disabled'),'create')
    room(1,'.refresh').click()
    const join=await until(()=>room(1,'.join:enabled'),'list')
    join.click()
    await until(()=>clients.every((c,i)=>room(i,'button.ready')&&c.doc.querySelectorAll('.internet .stack:not([hidden]) .seat').length===2),'roster')
    for(const i of [0,1])room(i,'button.ready').click()
  }
  const start=await until(()=>room(0,'.start:enabled'),'ready')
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
  },'simulation',145)
  const frames=clients.map(c=>c.frame)
  if(Math.abs(frames[0]-frames[1])>2)throw Error('ticks '+frames)
  pick(1,'main > div').dispatchEvent(new Event('gameexit'))
  await until(()=>clients.every(c=>!c.doc.body.classList.contains('playing')),'exit')
  return {game,frames}
}

const root=process.env.TEST_STAGE?pathToFileURL(process.env.TEST_STAGE+'/'):stage
const download=process.env.TEST_DOWNLOAD && pathToFileURL(process.env.TEST_DOWNLOAD+'/site/')
const matrix=process.argv.includes('--matrix')
if(matrix && (!download || !process.argv.includes('--lan') || process.argv.includes('--assisted')))
  throw Error('Use --matrix with TEST_DOWNLOAD and --lan')
const {url,dispose}=await rtcStage(null,root,download)

async function mixed(game,expression,count) {
  const index=JSON.parse(await readFile(new URL('versions.json',download)))
  const dir=await mkdtemp(fileURLToPath(new URL('../lan-install-',root)))
  try {
    for(const {path,digest} of index[game].required)
      await link(new URL('objects/sha256/'+digest.slice(0,2)+'/'+digest,root),dir+'/'+path)
    return await runChrome('window.matchTest='+expression+';true',url,200000,async(_,call)=>{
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
        if(!result.objectId)throw Error('Missing installation picker '+picker)
        await call('DOM.setFileInputFiles',{objectId:result.objectId,files:[dir]})
      }
      const out=await call('Runtime.evaluate',{expression:'window.matchTest',awaitPromise:true,returnByValue:true})
      if(out.exceptionDetails)throw Error(out.exceptionDetails.exception.description)
      return out.result.value
    })
  } finally {await rm(dir,{recursive:true})}
}
let server,directory
try {
  if(process.argv.includes('--assisted'))directory='assisted'
  else if(process.argv.includes('--lan')) {
    const script=matrix?fileURLToPath(new URL('../lan.py',download)):'tools/lan.py'
    server=spawn('python3',['-B',script,'--port','0','--allow-origin',new URL(url).origin],{stdio:['ignore','pipe','inherit']})
    const [line]=await once(server.stdout,'data')
    directory=new URL(String(line).trim().split(' ').pop()).origin
  }
  for(const game of process.env.TEST_GAME?[process.env.TEST_GAME]:['ra2','yuri']) {
    const pairs=matrix?[[],[0],[1],[0,1]]:[download && directory?[game==='ra2'?0:1]:[]]
    for(const installed of pairs){
      const expression='('+run+')(...'+JSON.stringify([game,directory,installed])+')'
      const [host,guest]=[0,1].map(i=>installed.includes(i)?'download':'web')
      const result=installed.length?await mixed(game,expression,installed.length):await runChrome(expression,url,200000)
      console.log({host,guest,...result})
    }
  }
} finally {server?.kill();await dispose()}
