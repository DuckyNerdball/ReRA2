// Only included in a disposable browser benchmark. Keep probe and launcher saves separate.
import {Saves} from './saves.mjs'
import {campaignRequest} from './campaign.mjs'
import {movement} from './conscript-move.mjs'

export async function restoreArmy(files,session) {
  const saved=new Saves(files.store,'ra2',{release:'probe',saves:{
    build:'15bca0a009183e6cef5743538c806896f8622d5ec419979c962197a35f5603eb',
    content:'5d4e4acd949c0f4ba3f34fc2dc61c50b7d713428ccaa08234814e0ff48885a4f'
  }})
  const response=await fetch('./army.bin')
  if(!response.ok)throw Error('Army fixture HTTP '+response.status)
  const save=await saved.import(await response.blob())
  if(save!=='sov01t.sav')throw Error('Expected isolated SOV01 test save')
  files.saves=saved
  const results=window.army={lines:[],slices:{},frame:0}
  let move
  session.measureArmy=(host,x,pc,frame)=>{
    if(!frame || frame>=100000 || results.done)return
    if(pc===0x20504){
      const key=x.last().toString(16)
      results.slices[key]=(results.slices[key]||0)+1
    }
    if(frame===results.frame)return
    results.frame=frame
    move??=movement(host,frame,10000,(...args)=>results.lines.push(args))
    if(move(frame)){
      results.done=true
      results.timings={...session.timings}
      results.top=Object.entries(results.slices).sort((a,b)=>b[1]-a[1]).slice(0,16)
      results.total=Object.values(results.slices).reduce((a,b)=>a+b,0)
    }
  }
  return campaignRequest('ra2',{save})
}
