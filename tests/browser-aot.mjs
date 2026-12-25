// Start tools/serve-aot.py separately. The temporary browser never uses a personal profile.
import assert from 'node:assert/strict'
import {mkdtemp,rm,readFile} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {spawn} from 'node:child_process'
import {setTimeout as delay} from 'node:timers/promises'

const [profile='yuri',port='8921']=process.argv.slice(2)
assert(['ra2','yuri'].includes(profile) && /^\d+$/.test(port))
const url='http://127.0.0.1:'+port+'/'
const dir=await mkdtemp(join(tmpdir(),'aot-'))
const browser=spawn(process.env.CHROME ?? '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
  ['--headless=new','--no-first-run','--disable-background-networking','--remote-debugging-port=0',
   '--window-size=1200,1100','--user-data-dir='+dir,url],{stdio:'ignore'})
const exited=new Promise(resolve=>browser.once('close',resolve))
async function until(test,seconds=30) {
  for (let i=0;i<seconds*2;i++) {
    const result=await test()
    if (result) return result
    await delay(500)
  }
  throw Error('timeout '+test)
}
try {
  const endpoint=await until(async()=>{
    const info=await readFile(join(dir,'DevToolsActivePort'),'utf8').catch(()=>null)
    if (!info) return
    const list=await (await fetch('http://127.0.0.1:'+info.split('\n')[0]+'/json')).json()
    return list.find(p=>p.url===url)?.webSocketDebuggerUrl
  })
  const socket=new WebSocket(endpoint)
  await new Promise((resolve,reject)=>{socket.onopen=resolve;socket.onerror=reject})
  let id=0
  function call(method,params) {
    return new Promise((resolve,reject)=>{
      socket.onmessage=e=>{
        const data=JSON.parse(e.data)
        if (data.id!==id) return
        if (data.error) reject(Error(data.error.message))
        else resolve(data.result)
      }
      socket.onclose=()=>reject(Error('Chrome closed'))
      socket.send(JSON.stringify({id:++id,method,params}))
    })
  }
  async function evaluate(expression) {
    const value=await call('Runtime.evaluate',{expression,returnByValue:true})
    if (value.exceptionDetails) throw Error(value.result.description)
    return value.result.value
  }
  async function click([x,y]) {
    for (const type of ['mouseMoved','mousePressed','mouseReleased'])
      await call('Input.dispatchMouseEvent',{type,x,y,button:'left',clickCount:1})
  }
  await click(await until(()=>evaluate(`(()=>{
    const button=document.querySelectorAll('section button')[${profile==='yuri'?1:0}]
    if(!button || button.disabled)return
    const r=button.getBoundingClientRect()
    return [r.left+r.width/2,r.top+r.height/2]
  })()`)))
  for (const [dialog,x,y] of [[226,718,222],[256,718,305],[258,720,556],[256,720,556],[226]]) {
    await until(async()=>{
      const [event,error]=await evaluate(`[document.querySelector('main div')?.dataset.event,
        document.querySelector('main p')?.textContent || document.querySelector('[role=status]').textContent]`)
      if (error && !error.startsWith('正在加载')) throw Error(error)
      return event==='dialog:'+dialog
    },180)
    await delay(6500)
    const [w,h,colors,point]=await evaluate(`(()=>{
      const c=document.querySelector('canvas'),r=c.getBoundingClientRect()
      const pixels=c.getContext('2d').getImageData(0,0,c.width,c.height)
      return [c.width,c.height,new Set(new Uint32Array(pixels.data.buffer)).size,
        [r.left+(${x??0}+(c.width-800)/2)*r.width/c.width,r.top+(${y??0}+(c.height-600)/2)*r.height/c.height]]
    })()`)
    console.log({profile,dialog,w,h,colors})
    assert((profile==="ra2" ? w===1024 && h===768 : w===800 && h===600) && colors>1)
    if(x) await click(point)
  }
  socket.close()
} finally {
  browser.kill()
  await exited
  await rm(dir,{recursive:true,force:true,maxRetries:3})
}
