import assert from 'node:assert/strict'
import {runChrome} from './rtc-chrome.mjs'

// Switch away from the running game using an actual browser tab. Observe their
// simulation ticks and audio clocks from outside the page's timer queue.
export function backgroundPair(expression,url){
  return backgroundRun(expression,url,2)
}

export async function backgroundRun(expression,url,count){
  const init=`
    window.framesSeen=Array(${count}).fill(0)
    window.audioClocks=[]
    window.AudioContext=class extends AudioContext{
      constructor(...args){super(...args);audioClocks.push(this)}
    }
  `
  return runChrome('true',url,360000,async(_,call)=>{
    async function evaluate(expression){
      const out=await call('Runtime.evaluate',{expression,awaitPromise:true,returnByValue:true,userGesture:true})
      if(out.exceptionDetails)throw Error(out.exceptionDetails.exception.description)
      return out.result.value
    }
    const sample=()=>evaluate('({hidden:document.hidden,frames:framesSeen,clocks:audioClocks.map(c=>[c.state,c.currentTime])})')
    const sleep=ms=>new Promise(r=>setTimeout(r,ms))
    await evaluate('window.gameRun='+expression+';true')
    await evaluate('Promise.race([gameRun,new Promise(resolve=>{const id=setInterval(()=>{if(Math.min(...framesSeen)>=55){clearInterval(id);resolve()}},100)})])')
    const before=await sample()
    assert.equal(before.hidden,false)
    assert.equal(before.clocks.length,count)
    await call('Target.createTarget',{url:'about:blank',background:false})
    await sleep(12000)
    const during=await sample()
    await call('Page.bringToFront',{})
    await sleep(1500)
    const after=await sample()
    console.log(JSON.stringify({before,during,after}))
    assert(during.hidden&&!after.hidden)
    for(const i of before.frames.keys()){
      assert.equal(before.clocks[i][0],'running')
      assert.equal(after.clocks[i][0],'running')
      assert.equal(during.clocks[i][0],'running')
      assert(during.clocks[i][1]-before.clocks[i][1]>10)
      assert(during.frames[i]-before.frames[i]>=60,'Simulation stalled in background')
      assert(after.frames[i]>during.frames[i])
    }
    if(count===2)assert(Math.abs(during.frames[0]-during.frames[1])<=1)
    return evaluate('gameRun')
  },init)
}
