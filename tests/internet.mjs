// Drive two complete launchers against the loopback directory and real RTC.
import {pathToFileURL} from 'node:url'
import {rtcStage,stage} from './rtc-stage.mjs'
import {runChrome} from './rtc-chrome.mjs'

async function run(game) {
  const clients=[]
  const sleep=ms=>new Promise(r=>setTimeout(r,ms))
  const pick=(i,sel)=>clients[i].doc.querySelector(sel)
  const room=(i,sel)=>pick(i,'.internet '+sel)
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
    view.src='/index.html#measure'
    const loaded=new Promise(r=>view.onload=r)
    document.body.append(view)
    await loaded
    const doc=view.contentDocument
    const client={doc,frame:0}
    clients.push(client)
    doc.addEventListener('primary-update',e=>{client.frame=e.detail.tick})
    const cover=await until(()=>pick(i,'nav>button[data-game="'+game+'"]'),'covers')
    cover.click()
    const online=pick(i,'section:not([hidden]) .online')
    if(!online||online.disabled||!pick(i,'section:not([hidden]) .lan'))throw Error('mode controls')
    online.click()
    await until(()=>room(i,'.create:enabled'),'directory')
    room(i,'input').value='Team_'+i
  }
  room(0,'.create').click()
  await until(()=>room(0,'.start:disabled'),'create')
  room(1,'.refresh').click()
  const join=await until(()=>room(1,'.join:enabled'),'list')
  join.click()
  await until(()=>clients.every((c,i)=>room(i,'button.ready')&&c.doc.querySelectorAll('.internet .stack:not([hidden]) .seat').length===2),'roster')
  for(const i of [0,1])room(i,'button.ready').click()
  const start=await until(()=>room(0,'.start:enabled'),'ready')
  start.click()
  await until(()=>{
    const problem=clients.map(({doc,frame})=>[frame,doc.querySelector('main>div')?.dataset.event,
      doc.querySelector('main p')?.textContent||doc.querySelector('body>[role=status]')?.textContent,
      doc.querySelector('.internet .error')?.textContent])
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
const {url,dispose}=await rtcStage(null,root)
try {
  for(const game of ['ra2','yuri'])
    console.log(await runChrome('('+run+')('+JSON.stringify(game)+')',url,200000))
} finally {await dispose()}
