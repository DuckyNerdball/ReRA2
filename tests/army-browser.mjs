// Only included in a disposable browser benchmark. Keep probe and launcher saves separate.
import {Saves} from './saves.mjs'
import {campaignRequest} from './campaign.mjs'
import {movement,roster} from './conscript-move.mjs'

export async function restoreArmy(files,session,options) {
  const saved=new Saves(files.store,'ra2',{release:'probe',saves:{
    build:'15bca0a009183e6cef5743538c806896f8622d5ec419979c962197a35f5603eb',
    content:'5d4e4acd949c0f4ba3f34fc2dc61c50b7d713428ccaa08234814e0ff48885a4f'
  }})
  const response=await fetch('./army.bin')
  if(!response.ok)throw Error('Army fixture HTTP '+response.status)
  const save=await saved.import(await response.blob())
  if(save!=='sov01t.sav')throw Error('Expected isolated SOV01 test save')
  files.saves=saved
  const results=window.army={lines:[],phases:{},slices:{},frame:0}
  if(options.fixedClock){
    let clock=0
    session.now=()=>clock
    session.delay=async ms=>{clock+=ms}
    session.advanceClock=()=>{clock++}
    results.lines.push(['CLOCK','fixed'])
  }
  let move,start,edges={},prior={}
  const loading={},steps=[],snapshots=[]
  // Match startup.mjs at the first observation of each tick. Hash immutable
  // copies asynchronously so the guest never waits on Web Crypto.
  function snapshot(host,frame){
    const units=Array.from(roster(host),([id,{x,y}])=>[id,x,y])
    const bytes=new TextEncoder().encode(JSON.stringify(units))
    const count=units.length
    return crypto.subtle.digest('SHA-256',bytes).then(hash=>[
      'ROSTER',frame,count,Array.from(new Uint8Array(hash),n=>n.toString(16).padStart(2,'0')).join('')
    ])
  }
  let lastMs
  const sampled=new Set(options?.sampleSteps)
  let exits={},callers={}
  function recordStep(frame){
    const top=counts=>Object.entries(counts).sort((a,b)=>b[1]-a[1]).slice(0,12)
    record('STEP',frame,JSON.stringify({total:Object.values(exits).reduce((a,b)=>a+b,0),
      exits:top(exits),stack:top(callers)}))
    exits={}
    callers={}
  }
  session.armyCost={probeMs:0,importMs:0,wakeMs:0}
  const origin=performance.now()
  function cost(phase){
    // Phase changes happen inside the probe. Charge only the time
    // elapsed up to this boundary, even for multiple changes in one call.
    const now=performance.now()
    session.armyCost.probeMs+=now-session.armyCost.start
    session.armyCost.start=now
    const current={...session.timings,...session.armyCost,wallMs:now-origin}
    const delta={}
    for(const key of ['wallMs','wasmMs','rgbMs','paintMs','yieldMs','probeMs','importMs','wakeMs']){
      delta[key]=Number((current[key]-(prior[key]??0)).toFixed(2))
    }
    // rgbMs and paintMs can be nested within an import, so leave them
    // as diagnostics rather than subtracting the same interval twice.
    delta.otherMs=Number((delta.wallMs-delta.wasmMs-delta.yieldMs-
      delta.probeMs-delta.importMs-delta.wakeMs).toFixed(2))
    results.lines.push(['COST',phase,JSON.stringify(delta)])
    prior={...current}
  }
  function record(...args){
    results.lines.push(args)
    if(args[0]==='START')start=args[1]
    if(args[0]==='DRAIN')results.lines.push(['ISSUE steps/s',1000*(args[1]-start)/args[3]])
    if(args[0]==='START'||args[0]==='DRAIN'||args[0]==='POST steps/s'){
      const phase={'START':'setup','DRAIN':'orders','POST steps/s':'movement'}[args[0]]
      cost(phase)
      const top=Object.entries(results.slices).sort((a,b)=>b[1]-a[1]).slice(0,16)
      const total=Object.values(results.slices).reduce((a,b)=>a+b,0)
      results.lines.push(['SLICES',phase,JSON.stringify({top,total})])
      results.phases[phase]=results.slices
      if(Object.keys(edges).length){
        results.phases.edges??={}
        results.phases.edges[phase]=edges
        edges={}
      }
      results.slices={}
    }
  }
  session.measureArmy=(host,x,pc,frame)=>{
    if(results.done || results.timings)return
    if(!frame || frame>=100000){
      if(!results.frame && pc===0x20504){
        const key=x.last().toString(16)
        loading[key]=(loading[key]??0)+1
      }
      return
    }
    if(!results.frame){
      cost('load')
      const top=Object.entries(loading).sort((a,b)=>b[1]-a[1]).slice(0,16)
      const total=Object.values(loading).reduce((a,b)=>a+b,0)
      results.lines.push(['SLICES','load',JSON.stringify({top,total})])
    }
    if(pc===0x20504){
      const key=x.last().toString(16)
      if(sampled.has(results.frame)){
        exits[key]=(exits[key]??0)+1
        const sp=x.stack()
        for(let i=0;i<16;i++){
          const value=host.get(sp+4*i)
          if(value>=0x401000 && value<0x7a0000){
            const addr=value.toString(16)
            callers[addr]=(callers[addr]??0)+1
          }
        }
      }
      results.slices[key]=(results.slices[key]||0)+1
      if(x.nextPC){
        const pair=key+'>'+x.nextPC().toString(16)
        edges[pair]=(edges[pair]||0)+1
      }
    }
    if(frame===results.frame){move?.pump?.(frame,x);return}
    if(session.search)record('SEARCH',JSON.stringify(session.search.finish(results.frame)))
    if(sampled.has(results.frame))recordStep(results.frame)
    if(options?.burst){
      const ms=session.timings.wasmMs
      if(lastMs!==undefined)steps.push([results.frame,Math.round(ms-lastMs)])
      lastMs=ms
    }
    if(x.queryReuse){
      const values=Array.from({length:10},(_,i)=>x.queryReuse(i)>>>0)
      x.queryReuse(10)
      record('REUSE',results.frame,JSON.stringify(values))
    }
    if(x.listCount)record('LISTS',frame,JSON.stringify(Array.from({length:11},(_,i)=>x.listCount(i))))
    results.frame=frame
    move??=movement(host,frame,10000,record,options)
    if(options?.roster)snapshots.push(snapshot(host,frame))
    if(move(frame)){
      if(steps.length)record('SLOWEST_WASM_MS',JSON.stringify(steps.sort((a,b)=>b[1]-a[1]).slice(0,8)))
      results.timings={...session.timings}
      if(!snapshots.length)results.done=true
      else Promise.all(snapshots).then(rows=>{
        results.lines.push(...rows)
        results.done=true
      }).catch(error=>{results.error=String(error);results.done=true})
    }
  }
  return campaignRequest('ra2',{save})
}
