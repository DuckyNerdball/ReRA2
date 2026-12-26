// Observe actual menu streaming without intercepting PCM or modifying the player.
import assert from 'node:assert/strict'
import {runChrome} from './rtc-chrome.mjs'
import {pathToFileURL} from 'node:url'

async function menu(game){
  const q=s=>document.querySelector(s)
  const deadline=performance.now()+100000
  const streams=[]
  window.AudioWorkletNode=class extends AudioWorkletNode {
    constructor(context,name,options){
      super(context,name,options)
      if(name!=='pcm-loop')return
      const analyser=context.createAnalyser()
      this.connect(analyser)
      const wave=new Float32Array(analyser.fftSize)
      const stream={patches:0,stop:false,errors:0,signal:0}
      streams.push(stream)
      this.onprocessorerror=()=>stream.errors++
      const send=this.port.postMessage.bind(this.port)
      this.port.postMessage=(data,...args)=>{
        if(data.pcm){
          stream.patches++
          analyser.getFloatTimeDomainData(wave)
          if(wave.some(n=>Math.abs(n)>.0001))stream.signal++
        }
        if(data.stop)stream.stop=true
        return send(data,...args)
      }
    }
  }
  async function until(test){
    while(!test()){
      if(q('main p'))throw Error(q('main p').textContent)
      if(performance.now()>deadline)throw Error(JSON.stringify([q('main div')?.dataset.event,streams.slice(-3)]))
      await new Promise(r=>setTimeout(r,100))
    }
  }
  await until(()=>q('#options')?.onclick)
  q('button.poster[data-game="'+game+'"]').click()
  const {launchOriginal}=await import('./home.mjs')
  launchOriginal(game)
  await until(()=>q('main div')?.dataset.event==='dialog:226')
  await until(()=>streams.some(s=>s.patches>=25&&!s.stop))
  return streams
}
const stage=process.env.PORT?{url:'http://127.0.0.1:'+process.env.PORT+'/',dispose:()=>{}}:
  await (await import('./rtc-stage.mjs')).rtcStage(null,pathToFileURL((process.env.TEST_STAGE||'build/cloudflare/site')+'/'))
try{
  for(const game of ['ra2','yuri']){
    const streams=await runChrome('true',new URL('index.html',stage.url).href,120000,async(_,call)=>{
      const {result,exceptionDetails}=await call('Runtime.evaluate',{
        expression:'('+menu+')('+JSON.stringify(game)+')',userGesture:true,awaitPromise:true,returnByValue:true
      })
      if(exceptionDetails)throw Error(exceptionDetails.exception?.description)
      return result.value
    })
    console.log(game,streams)
    assert(streams.every(s=>!s.errors))
    assert(streams.some(s=>s.patches>=25&&!s.stop&&s.signal>0))
  }
}finally{await stage.dispose()}
