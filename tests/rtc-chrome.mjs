import {spawn} from 'node:child_process'
import {mkdtemp,rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'

export async function runChrome(expression,url,timeout=45000,after,init) {
const profile=await mkdtemp(join(tmpdir(),'w1-'))
const chrome=spawn(process.env.CHROME ?? '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
  ['--headless=new','--disable-background-networking','--no-first-run','--remote-debugging-pipe',
   // Allow loopback ICE in isolated tests when the default route is a VPN.
   // Fake devices let Chrome enumerate interfaces without touching real media.
   ...(process.env.TEST_RTC_LOOPBACK==='1' && url?.startsWith('http://127.0.0.1:') ?
     ['--use-fake-device-for-media-stream','--use-fake-ui-for-media-stream','--allow-loopback-in-peer-connection']:[]),
   '--user-data-dir='+profile,'about:blank'],{stdio:['ignore','ignore','ignore','pipe','pipe']})
const done=new Promise(resolve=>chrome.once('close',resolve))
chrome.on('error',error=>console.error(error.message))
const timer=setTimeout(()=>chrome.kill(),timeout)
const stream=chrome.stdio[4].setEncoding('utf8')[Symbol.asyncIterator]()
let id=0,buffer=''
async function call(method,params={},sessionId) {
  chrome.stdio[3].write(JSON.stringify({id:++id,method,params,sessionId})+'\0')
  for (;;) {
    while (!buffer.includes('\0')) {
      const chunk=await stream.next()
      if (chunk.done) throw Error('Chrome exited')
      buffer+=chunk.value
    }
    const end=buffer.indexOf('\0')
    const reply=JSON.parse(buffer.slice(0,end))
    buffer=buffer.slice(end+1)
    if (reply.id!==id) continue
    if (reply.error) throw Error(reply.error.message)
    return reply.result
  }
}
try {
  // Reuse this isolated profile's startup tab. A second tab can lose
  // focus to about:blank even after Page.bringToFront during startup.
  let page
  for(let i=0;i<40 && !page;i++){
    const {targetInfos}=await call('Target.getTargets')
    page=targetInfos.find(t=>t.type==='page' && t.url==='about:blank')
    if(!page)await new Promise(resolve=>setTimeout(resolve,25))
  }
  const {targetId}=page??await call('Target.createTarget',{url:'about:blank'})
  const {sessionId}=await call('Target.attachToTarget',{targetId,flatten:true})
  if(init){
    await call('Page.enable',{},sessionId)
    await call('Page.addScriptToEvaluateOnNewDocument',{source:init},sessionId)
  }
  if(url) {
    await call('Page.navigate',{url},sessionId)
    for(let i=0;i<100;i++) {
      await new Promise(resolve=>setTimeout(resolve,25))
      const page=await call('Runtime.evaluate',{expression:'location.href'},sessionId)
      if(page.result.value===url)break
    }
  }
  await call('Page.bringToFront',{},sessionId)
  const {result,exceptionDetails}=await call('Runtime.evaluate',{
    expression,awaitPromise:true,returnByValue:true
  },sessionId)
  if (exceptionDetails) throw Error(exceptionDetails.exception?.description?.slice(0,220) ?? exceptionDetails.text)
  return after ? await after(result.value,(method,params)=>call(method,params,sessionId)) : result.value
} finally {
  clearTimeout(timer)
  chrome.kill()
  chrome.stdio[4].destroy()
  await done
  await rm(profile,{recursive:true,force:true,maxRetries:3})
}
}
