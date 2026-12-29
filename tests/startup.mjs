import {campaignRequest,installCampaign} from '../web/campaign.mjs'
import {trackFrames} from "../web/frame-times.mjs"
import {skirmishReplay} from './skirmish.mjs'
import {saveReplay} from './save-replay.mjs'
import {ra2Replay} from './ra2-skirmish.mjs'
import {checkDialogs} from './dialog.mjs'
import {extensions} from './extend.mjs'
import {decode} from '../tools/bink.mjs'
import {bink} from '../web/bink.mjs'
import {createHash} from 'node:crypto'
import {Saves} from '../web/saves.mjs'
import {Files} from '../web/files.mjs'
import {localStore} from '../tools/local-store.mjs'
import {observer} from '../tools/observe.mjs'
import {appendFileSync,writeFileSync,readFileSync,openAsBlob,statfsSync} from 'node:fs'
import assert from 'node:assert/strict'
import {startup} from '../web/startup.mjs'

const root = process.argv[2]
const {game,image,entries} = JSON.parse(readFileSync(root+'/mount.json'))
const video = process.env.MEDIA==='video'
const ra2=game==='ra2', childName=ra2?'game.exe':'gamemd.exe'
const archives=ra2?['movies01.mix','movies02.mix']:['movmd03.mix']
if (video) for (const name of archives) assert(entries[name],name)
if (!video) for (const path of ['movies01.mix','movies02.mix','movmd03.mix']) delete entries[path]
const mission=process.env.MISSION,loadSave=process.env.LOAD_SAVE
const pixels=mission && process.env.PIXEL_TRACE==='1' && createHash('sha256')
assert(!(mission && loadSave),'choose MISSION or LOAD_SAVE')
const direct=process.env.DIRECT_SKIRMISH==='1'
const scripted=mission || loadSave || direct
const reload=!scripted && process.env.SKIRMISH==='1' && process.env.PROBE_SAVE==='reload'
// Only the save created by the previous diagnostic process should be listed.
if (reload) for (const k of Object.keys(entries)) if (/\.sav$/i.test(k)) delete entries[k]
const disk = await openAsBlob(image)
const sector=async n=>Buffer.from(await disk.slice(n*512,n*512+512).arrayBuffer())
const boot=await sector((await sector(0)).readUInt32LE(454))
const volume={serial:boot.readUInt32LE(39),label:boot.toString('ascii',43,54).trimEnd(),sectors:boot[13]}
const staged=process.env.STAGED_TREE ?
  await (await import('./staged-ranges.mjs')).stageFiles(process.env.STAGED_TREE,root,game) : null
if (staged) assert.deepEqual(staged.volume,volume)
const mounts = staged?.mounts ?? Object.entries(entries).map(([name,ranges]) =>
  [name,new Blob(ranges.map(([a,b])=>disk.slice(a,b)))])
if (!video) for (const name of archives) mounts.push([name,new Blob([new Uint8Array(10)])])
const omega=process.env.OMEGA
let files = new Files(game,mounts,await localStore(root+'/user'))
const launcherFiles=files
if(omega){
  assert(!ra2 && !!mission!==direct)
  const {directory}=await import('./omega-directory.mjs')
  const {omegaContent}=await import('../web/omega-content.mjs')
  const source=await omegaContent({base:directory(process.env.HOME+'/Downloads/MentalOmega330Mod'),
    patch:directory(process.env.HOME+'/Downloads/MentalOmega336Patch'),yuri:mounts})
  const choice=direct?{kind:'skirmish',map:source.maps.findIndex(m=>m.path.endsWith('/actionreaction.map')),
    mode:'Standard',players:[{country:0,color:2},{country:3,color:1,ai:1}]}:{kind:'new',mission}
  const prepared=await source.prepare(choice,await localStore(root+'/user'))
  files=prepared.files
  console.log('MO',prepared.scenario)
}
// The local RA2 inventory has [Intro] Play=no. Select the diagnostic
// path explicitly in its disposable overlay without transcoding the INI.
if (staged) await staged.prepare(files)
else if (ra2) {
  const ini=await files.open('ra2.ini')
  const source=Buffer.from(await ini.read(await ini.size())).toString('latin1')
  const intro=/(\[Intro\]\r?\nPlay=)(?:yes|no)/i
  assert(intro.test(source))
  const updated=source.replace(intro,video?'$1yes':'$1no')
  let bytes=Buffer.from(updated,'latin1')
  if(process.env.CONSCRIPTS) {
    const {engineIni}=await import('../web/options.mjs')
    bytes=engineIni(bytes,{speed:4,scroll:4,resolution:'1024x768'})
  }
  await (await files.open('ra2.ini','w')).write(bytes)
}
const modCheck=process.env.MOD_TEST && await (await import('./mod-fixture.mjs')).installFixture(game,files,process.env.MOD_TEST)
let tick = 0
const events = [], screens=new Set()
const campaignScore=process.env.CAMPAIGN_SCORE==='1'
let scoreFrame,scoreClicked,nextMission
if(campaignScore){
  assert(ra2 && mission==='sov01t.map')
  // Enable the existing VICTORY! trigger on a timer in the disposable VFS.
  const archive=Buffer.from(await files.base.get('maps02.mix').arrayBuffer())
  const map=archive.subarray(249956,434174).toString('latin1')
  assert(map.includes('0A301C50=1,1,0,13,0,0,0,0,A'))
  const updated=map.replace('VICTORY!,1,','VICTORY!,0,')
    .replace(/(\[Events\][^[]*?\n0A301C50=)[^\r\n]+/,'$1'+'1,13,0,2')
  assert(updated.includes('VICTORY!,0,') && updated.includes('0A301C50=1,13,0,2'))
  files.base.set(mission,new Blob([Buffer.from(updated,'latin1')]))
}
let frames = 0, nonzero = false, action=0, pendingClick
const skirmish=!scripted && process.env.SKIRMISH==='1'
const portable=skirmish && process.env.PROBE_SAVE==='portable'
const saveProbe=portable || skirmish && process.env.PROBE_SAVE==='1'
const frameAddress=ra2?0xa40d2c:0xa8ed84
const actions=[[226,1667],[256,1401],...(skirmish?[[258,1559]]:[[258,1472],[256,1670]])]
let pauseSample,loadFrame,restored=false
if (reload) actions.splice(1,2,[256,1673],[183,1039])
if (saveProbe) actions.push([181,1311],[692,1735])
let startFrame, startCommand=false
const afterStart=new Set()
// RA2 drives the sidebar with mouse events. For Yuri the test-only
// SIDEBAR=command path enters the native dialog via its pending action.
const sidebarCommand=mission && !ra2 && process.env.SIDEBAR==='command'
const sidebar=mission && (sidebarCommand || process.env.SIDEBAR==='1')
const pauseTest=sidebar && process.env.PAUSE_TEST
const pauseActions={controls:[1313,3003,1670],load:[1310,183,1670],save:[1311,692,1735],
  delete:[1312,693,1670],abort:[1314,182,1670]}
if(pauseTest)assert(Object.hasOwn(pauseActions,pauseTest),'unknown pause action')
const [choice,submenu,back]=pauseTest?pauseActions[pauseTest]:[1670]
const sidebarSteps=[[268,1059],[181,choice]]
if(pauseTest)sidebarSteps.push([submenu,back])
if(pauseTest==='save')sidebarSteps.push([206,1454])
if(pauseTest && pauseTest!=='abort')sidebarSteps.push([181,1670])
const sidebarDialogs=[]
let lastBox,clickedAt,initialSlots
const session = {volume,video,decode,movies:new Set(),desktops:new Map(),trace:process.env.TRACE,
  onCommand(box,id) {
    if (!startCommand && skirmish && box.resourceId===258 && id===1559) {
      startFrame??=frames
      startCommand=true
      console.log('WM_COMMAND StartGame',frames,tick)
    }
  },
  onDialog(box,post) {
    if(campaignScore && box.resourceId===259){
      scoreFrame=frames
      const button=box.items.find(w=>w.id===1059)
      assert(button)
      const ready=tick+6000
      pendingClick=()=>{
        if(tick<ready || frames<scoreFrame+3)return
        assert(button.visible && !(button.style&0x8000000))
        session.mouseX=box.x+button.x+(button.w>>1)
        session.mouseY=box.y+button.y+(button.h>>1)
        for(const msg of [0x200,0x201,0x202])
          post(button.hwnd,msg,Number(msg===0x201),(button.h>>1)<<16|(button.w>>1))
        console.log('Score button',button.title)
        scoreClicked=true
        pendingClick=null
      }
    }
    if (box.resourceId===258) modCheck?.(box)
    if(sidebar && sidebarSteps.some(([dialog])=>dialog===box.resourceId)){
      const [expected,id]=sidebarSteps[sidebarDialogs.length]??[]
      assert.equal(box.resourceId,expected)
      lastBox=box
      const button=box.items.find(w=>w.id===id)
      assert(button)
      sidebarDialogs.push(box.resourceId)
      const ready=tick+(pauseTest?2500:6000)
      pendingClick=()=>{
        if(tick<ready)return
        assert(button.visible && !(button.style&0x8000000))
        session.mouseX=box.x+button.x+(button.w>>1)
        session.mouseY=box.y+button.y+(button.h>>1)
        for(const msg of [0x200,0x201,0x202])
          post(button.hwnd,msg,Number(msg===0x201),(button.h>>1)<<16|(button.w>>1))
        clickedAt=tick
        console.log('Return',button.title)
        pendingClick=null
      }
      return
    }
    if (scripted) {
      if (box.resourceId===226) session.menu=true
      return
    }
    if (box.resourceId===226) {
      session.menu=true
      if (action===actions.length) roundTrip=true
    }
    if (box.resourceId!==actions[action]?.[0] || action>=actions.length) return
    const button=box.items.find(c=>c.id===actions[action][1])
    assert(button)
    if (button.id===1559) assert.equal(button.title,'GUI:StartGame')
    const ready=tick+(startCommand?2000:6000)
    pendingClick=(host,x)=>{
      if (saveProbe && button.id===1311) pauseSample??=host.get(frameAddress)
      if (tick<ready) return
      if (saveProbe && button.id===1311) {
        const end=host.get(frameAddress)
        console.log('Paused frame range',pauseSample,end)
        assert.equal(end,pauseSample)
      }
      assert(button.visible && !(button.style&0x8000000),'unavailable control '+button.id)
      for (const [id,s] of host.dd.surfaces) if (s.caps&512) {
        const p=x.ddPixels(id)
        const data=host.mem.subarray(p,p+s.pitch*s.h)
        const hash=createHash('sha256').update(data).digest('hex')
        screens.add(hash)
        console.log('dialog pixels',box.resourceId,hash)
        if (process.env.CAPTURE) writeFileSync(root+'/'+action+'.rgb565',data)
      }
      session.mouseX=box.x+button.x+(button.w>>1)
      session.mouseY=box.y+button.y+(button.h>>1)
      const pos=(button.h>>1)<<16|(button.w>>1)
      for (const msg of [0x200,0x201,0x202]) post(button.hwnd,msg,msg===0x201?1:0,pos)
      events.push('press:'+button.id)
      console.log('press:'+button.id,frames)
      if (button.id===1559) startFrame=frames
      if (button.id===1039) loadFrame=frames
      action++
      pendingClick=null
    }
  },
  event(name) {
    if (name==='dialog:226' && !session.menu) {
      if (video) assert(session.copied)
      else {
        assert(!session.copied)
        assert(archives.every(name=>!entries[name]))
      }
      events.push('video:'+(session.copied?'video':'skip'))
    }
    if (name!=='dialog:198') events.push(name)
    if(name.startsWith('dialog:')) console.log(name) },
  present(bytes,{w,h,pitch,bits}) {
    assert.equal(bits,16)
    assert.equal(bytes.byteLength,pitch*h)
    frames++
    if(pixels){
      pixels.update(JSON.stringify([frames,tick,w,h,pitch]))
      pixels.update(bytes)
    }
    if (reload && loadFrame && w===1024 && h===768 && frames-loadFrame>200) {
      const rows=Array.from({length:13},(_,j)=>bytes.slice((3+j)*pitch+1738,(3+j)*pitch+1954))
      if (createHash('sha256').update(Buffer.concat(rows)).digest('hex').startsWith('f9ae396e1c6f03ab')) {
        restored=true
        console.log('Restored field',frames,createHash('sha256').update(bytes).digest('hex'))
      }
    }
    if (startCommand && source) return
    if (startCommand) replay.present(bytes,{w,h,pitch},frames-startFrame)
    if (startCommand && afterStart.size<8) {
      const hash=createHash('sha256').update(bytes).digest('hex')
      if (!afterStart.has(hash)) {
        console.log('post-start pixels',frames,tick,hash)
        afterStart.add(hash)
      }
    }
    const changed = !nonzero && bytes.some(b=>b!==0)
    if (frames===1 || changed) {
      if (frames===1 && process.env.CAPTURE) writeFileSync(root+'/first.rgb565',bytes)
      console.log('Primary',frames,w,h,pitch,createHash('sha256').update(bytes).digest('hex'))
      if (changed) {
        events.push('frame')
        nonzero=true
        writeFileSync(root+(video?'/video.rgb565':'/skip.rgb565'),bytes)
      }
    }
  },
  now:()=>tick,delay:async ms=>{ tick+=ms },named:new Map(),storage() {
  const {blocks,bsize,bavail} = statfsSync(root)
  return {quota:blocks*bsize,usage:(blocks-bavail)*bsize}
}}
const gameType=Number(process.env.GAME_TYPE??1)
const teams=!!process.env.TEAM,tournament=!!process.env.TOURNAMENT
const testMap=tournament?174:gameType===9?29:ra2?1:23
const testFile=omega?'spawnmap.ini':process.env.RANDOM_MAP?'random01.map':tournament?'game.yrm':gameType===9?'xmp03t4.map':ra2?'mp06t2.map':'xmp06t2.map'
if (direct){
  const options={game,kind:'skirmish',map:testMap,mode:gameType,
  random:process.env.RANDOM_MAP?{seed:356,size:Number(process.env.MAP_SIZE??68),players:4,climate:'TEMPERATE',light:1,ore:5,terrain:1}:undefined,
  speed:4,credits:10000,units:5,shortGame:true,crates:false,superWeapons:false,redeploy:true,
  players:[
    {country:0,color:2,position:teams?0:-1,team:teams?0:-1},
    {country:3,color:1,ai:1,position:teams?1:-1,team:teams?1:-1},
    ...(teams && process.env.RANDOM_MAP?[{country:1,color:0,ai:2,team:0}]:[]),
    ...(tournament?[0,3,4,5,6,7].map((color,i)=>({country:i,color,position:i+2,ai:1,team:i%2})):[])
  ]}
  if(omega)session.match=(await import('../web/skirmish.mjs')).skirmishRequest(game,options)
  else await installCampaign(files,session,options)
}
const stream=process.env.ARMY_STREAM==='1'
if(stream)assert(loadSave && ra2 && process.env.CONSCRIPTS==='10000')
const stress=process.env.CONSCRIPTS && await import('./conscript.mjs')
if(stress) {
  assert(ra2 && (mission==='sov01t.map'||loadSave))
  if(mission)await stress.prepareConscripts(files,Number(process.env.CONSCRIPTS),process.env.ARMY_EXACT==='1',
    process.env.ARMY_GROUND_FILE && JSON.parse(readFileSync(process.env.ARMY_GROUND_FILE)))
}
if(omega){
  session.omega=true
  if(direct)session.match.omega=true
  else session.battle={slot:'ALL1',difficulty:1}
}
else if (mission) await installCampaign(files,session,campaignRequest(game,{mission,difficulty:Number(process.env.DIFFICULTY??1)}))
if (loadSave || pauseTest || portable || mission && process.env.PROBE_SAVE==='portable') {
  // Only for locally generated guest fixtures. Never present a bare SAV as a
  // verified portable package in the launcher.
  const hash=path=>createHash('sha256').update(readFileSync(root+'/'+path)).digest('hex')
  const profile={release:'probe',saves:{build:hash('meta.json'),content:hash('mount.json')}}
  // Isolate pause tests from the user's library, including deletion probes.
  const testSlots=new Map()
  files.saves=new Saves(pauseTest?{
    keys:()=>Array.from(testSlots.keys()), get:k=>testSlots.get(k),
    put:(k,v)=>testSlots.set(k,v), remove:k=>testSlots.delete(k)
  }:files.store,game,profile)
  if (loadSave) {
    let file
    if (loadSave.endsWith('.r2save')) file=await openAsBlob(loadSave)
    else {
      const source=new Saves(await localStore(root+'/export'),game,profile)
      await source.commit('save0001.sav',new Uint8Array(readFileSync(loadSave)))
      file=(await source.read('save0001.sav')).file
    }
    const save=await files.saves.import(file)
    await installCampaign(files,session,campaignRequest(game,{save}))
  }
}
if (process.env.FRAME_TIMES) trackFrames(session, sample=>console.log("FRAME_TIMES",JSON.stringify(sample)))
const mapTest=process.env.MAP_TEST
if (mapTest) assert(skirmish && !saveProbe && !reload,'MAP_TEST requires SKIRMISH=1 without other probes')
const source=process.env.FRAME_REPLAY && JSON.parse(readFileSync(process.env.FRAME_REPLAY))
const seeds=[]
const pair=process.env.PAIR_TEST && JSON.parse(process.env.PAIR_TEST)
if(pair?.battle)await installCampaign(files,session,pair.battle)
if(pair)assert(skirmish && process.send && !source && !process.env.FRAME_LOG)
if (process.env.FRAME_LOG || source) {
  assert(process.env.FRAME_LOG && skirmish && !saveProbe && !mapTest && !reload)
  if (source) assert(source.game===game && source.seeds.length===2)
}
const replay=pair ? (pair.drive ? (await import('./frame-input.mjs')).drive(game,session,1) : {input(){},present(){}}) :
  source ? {input(){}} :
  process.env.FRAME_LOG ? (await import('./frame-input.mjs')).drive(game,session) :
  portable || ra2 && saveProbe ? saveReplay(session,game) :
  mapTest ? await (await import('./map-replay.mjs')).mapReplay(mapTest,game,files,session) :
  skirmish && (ra2 && !saveProbe && !reload ? ra2Replay(session) : skirmishReplay(session,root,saveProbe))
let resume,childRun,roundTrip=false
session.idle=async (threads,deadline)=>{
  if (threads!==session.parent || !session.started) return false
  const pending=new Promise(resolve=>{ resume=resolve })
  childRun??=execute(root)
  const status=await Promise.race([pending,childRun.then(()=>false)])
  if (!status) throw completed
  return true
}
const completed=Symbol('child stopped')
async function execute(dir) {
  const file = name => readFileSync(dir+'/'+name)
  const meta = JSON.parse(file('meta.json'))
  assert.equal(meta.game,game)
  if (!meta.launcher) {
    const imports={...meta.imports}
    const open=Object.keys(imports).find(slot=>imports[slot]==='binkw32.dll!_BinkOpen@8')
    assert(open)
    delete imports[open]
    assert.throws(()=>bink({imports}),/missing Bink import Open@8/)
    events.push('image:'+meta.sha256)
  }
  const invoke = (i,...args) => x.__indirect_function_table.get(i)(...args)
  let extra
  const env = {guest_more:(...args)=>extra?.(...args)??0,invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
    _emscripten_throw_longjmp() { throw Error('longjmp unsupported') }}
  const x = new WebAssembly.Instance(new WebAssembly.Module(file('debug.wasm')),{env,wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}}).exports
  x._initialize?.()
  if(pair?.pointer && !meta.launcher)x.enablePeerFeedback()
  if(!meta.launcher && !x.initializeData)session.server=readFileSync(root+'/server.bin')
  const image=x.initializeData?null:file('pe.bin')
  const host = startup(x,meta,image,meta.launcher?launcherFiles:files,session)
  if(!meta.launcher)checkDialogs(image??host.mem.subarray(meta.base,meta.base+x.regionSize(0)))
  if(omega && !meta.launcher){
    const {attachOmega}=await import('../web/omega-runtime.mjs')
    const extension=JSON.parse(readFileSync(omega+'/meta.json'))
    const data=x.initializeData?null:readFileSync(omega+'/data.bin')
    console.log('Ares initialized',await attachOmega(x,host,meta,{extension,data},session.now))
  }
  if (!meta.launcher) events.push('imports','entry:'+'0x'+meta.entry.toString(16))
  if (!meta.launcher) extra=extensions(dir,x.memory,host.mem.byteOffset,meta.imports,host.ui.callbacks)
  session.desktops.set(meta.launcher?1:2,host.ui)
  const seen = new Set(), workers = new Set()
  const hex = n => '0x'+n.toString(16)
  const tracePath = !meta.launcher && process.env.SIM_TRACE
  const record=!meta.launcher && process.env.FRAME_LOG &&
    (await import('./frame-input.mjs')).frameInput(game,host,process.env.FRAME_LOG,source,seeds)
  const sync=pair && !meta.launcher && (await import('./pair-endpoint.mjs')).endpoint(game,host,seeds,pair.local,pair.pointer?session:undefined)
  const observe = tracePath && observer(ra2 ? 'ra2' : 'yuri')
  if (tracePath) writeFileSync(tracePath, '', {flag:'wx'})
  const profile=stress && !meta.launcher && process.env.ARMY_PROFILE && stress.profile()
  let child = null, stopped = false, scenarioProbe=false, firstTick, lastTick, move
  const audit=mission && !meta.launcher && process.env.REDRAW_TRACE &&
    (await import('./redraw-trace.mjs')).redrawTrace(game,host,x,meta.imports,process.env.REDRAW_TRACE==='extra')
  let clicked=0
  let sampledFrame, pathPrevious
  for (let i=0; i<(skirmish || scripted || ra2 && video?24000000:6000000); ++i) {
    const before=profile && move && performance.now()
    const pc=x.run(tick)
    if(profile && move)profile(pc===0x20504?hex(x.last()):meta.imports[pc],host.get(frameAddress),performance.now()-before)
    if (sync && (startCommand||pair.battle&&seeds.length===2)) {
      const pending=sync()
      if(pending && await pending)return
    }
    if (record && startCommand && record()) return
    if (observe && startCommand) {
      const row = observe(host.get)
      if (row) appendFileSync(tracePath, JSON.stringify(row)+'\n')
    }
    if (session.trace && ra2 && video && i%1000000===999999) console.log('movie progress',i+1,tick,frames,session.copied,hex(x.last()),meta.imports[pc])
    if (!(audit && firstTick) && (pc===0x20504 || i%32===0)) tick++
    const name = meta.imports[pc]
    if (session.trace && i%100000===99999) console.log(tick,host.pool.current.id,hex(x.last()),name,hex(host.arg(0)))
    if (host.pool.current.id>1 && name) workers.add(name)
    if (process.env.TRACE && !seen.has(name))
      console.log(hex(x.last()),hex(pc),name,[0,1,2,3].map(n=>hex(host.arg(n))))
    if (meta.launcher && name === 'kernel32.dll!CreateProcessA') {
      assert(seen.has('kernel32.dll!ReadFile'))
      assert(seen.has('kernel32.dll!CreateMutexA'))
      assert.equal(host.str(host.arg(1)).toLowerCase(),childName)
      console.log('Launcher requested',childName,'after',seen.size,'imports')
      const info=host.arg(9)
      if (host.arg(4)) session.inherited=[...host.mappings].filter(([,m])=>m.inherit)
      session.parent=host.pool.threads
      session.started=true
      child={slot:0,id:2}
      const hProcess=host.alloc(16), hThread=host.alloc(16)
      host.pool.handles.set(hProcess,child)
      host.pool.handles.set(hThread,child)
      ;[hProcess,hThread,2,2].forEach((v,i)=>host.put(info+4*i,v))
      x.reply(1,10)
      continue
    }
    if (child && name==='kernel32.dll!GetExitCodeProcess') {
      host.put(host.arg(1),child.exit??259)
      x.reply(1,2)
      continue
    }
    if (child && name==='kernel32.dll!ExitProcess') return childRun??execute(root)
    if (!name) {
      console.log('Missing block',hex(x.last()),'->',hex(pc),'return',hex(host.get(x.stack())))
      stopped = true
      break
    }
    if (!meta.launcher && name === 'kernel32.dll!HeapCreate') {
      assert.equal(host.get(ra2?0xb2afc8:0xb781d0),4)
      assert.equal(host.get(ra2?0xb2afcc:0xb781d4),10)
    }
    if (!meta.launcher && name==='user32.dll!PeekMessageA') {
      session.campaignPoll?.()
      if (mapTest) replay.poll(host)
      // Back may reveal the existing parent instead of creating a new one.
      if(pauseTest && clickedAt && tick-clickedAt>25000 && host.get(frameAddress)===pauseSample)
        throw Error('Pause menu stalled after '+sidebarDialogs)
      if(pauseTest && !pendingClick && lastBox && sidebarSteps[sidebarDialogs.length]){
        const top=[...host.ui.windows.values()].reverse().find(w=>w.items && w.visible)
        if(top && top!==lastBox && top.resourceId===sidebarSteps[sidebarDialogs.length][0])
          session.onDialog(top,host.ui.post)
      }
      if(pauseTest && pendingClick)pauseSample=host.get(frameAddress)
      pendingClick?.(host,x)
      if (startCommand) replay.input(host,frames-startFrame)
    }
    if (scripted && !meta.launcher && !session.campaignPoll) {
      if (loadSave && name==='ole32.dll!OleLoadFromStream') scenarioProbe=true
      if (name==='kernel32.dll!CreateFileA' || name==='kernel32.dll!FindFirstFileA') {
        const path=host.str(host.arg(0)).split(/[\\/]/).at(-1).toLowerCase()
        if (direct && path===testFile && events.includes('skirmish:'+session.match.map)) scenarioProbe=true
        if(scoreClicked && path==='sov02t.map'){
          nextMission=path
          stopped=true
          break
        }
        if (path===mission && !scenarioProbe) {
          console.log('Guest requested',mission)
          scenarioProbe=true
        }
      }
      const sim=host.get(frameAddress)
      if (sim>0 && sim<100000 && firstTick===undefined) {
        firstTick=sim
        if(pauseTest){
          const [slot]=await files.saves.list()
          assert(slot && !slot.error,'expected a campaign autosave')
          const {raw}=await files.saves.read(slot.name)
          await files.saves.commit('save0002.sav',new Uint8Array(await raw.arrayBuffer()))
          initialSlots=new Set((await files.saves.list()).map(row=>row.name))
          assert.equal(initialSlots.size,2)
        }
        if(stress){
          if(process.env.ARMY_SURVEY){
            const ground=stress.infantryGround(host)
            const free=stress.surveyStarts(ground,10000)
            console.log('GROUND',ground.size,free.length)
            writeFileSync(process.env.ARMY_SURVEY,JSON.stringify(free))
          }
          const positions=stress.roster(host)
          if(process.env.ARMY_EXACT==='1'){
            const placed=stress.onMap(host,positions)
            console.log('PLACED',sim,placed.length,'of',positions.size)
            assert.equal(sim,1)
            assert.equal(positions.size,10000)
            assert.equal(placed.length,10000)
          }
          console.log('CENSUS',sim,positions.size,'live E2')
        }
      }
      if(stress && process.env.ARMY_EXACT!=='1' && loadSave && sim>=firstTick && sim<100000){
        move??=stress.movement(host,sim,Number(process.env.CONSCRIPTS),console.log,{
          burst:stream,stream,ground:process.env.ARMY_GROUND==='1',census:process.env.ARMY_CENSUS==='1',formation:process.env.ARMY_FORMATION==='1'
        })
        if(stream){
          if(sampledFrame===sim)move.pump(sim,x)
          else{
            sampledFrame=sim
            if(x.takeRoutes){
              const count=x.takeRoutes()
              const rows=new Uint32Array(x.memory.buffer,x.pathRoutes(),count*257)
              const paths=new Map()
              for(let offset=0;offset<rows.length;offset+=257){
                const path=rows.subarray(offset+1,offset+1+rows[offset])
                assert.equal(path[0],0x427814)
                const key=Array.from(path,n=>n.toString(16)).join(',')
                paths.set(key,(paths.get(key)??0)+1)
              }
              for(const [path,n] of paths)console.log('ROUTE',sim,n,path)
            }
            if(x.pathStats){
              const fields=['searches','expanded','repeated','checks','revisits','disagreements',
                'maxChecks','invalid','infantry','waiting','stored','repeatStored',
                'changedRegs','changedFlags','changedSaved','comparable','differentCost']
              const values=fields.map((_,i)=>x.pathStats(i)>>>0)
              const sample=Object.fromEntries(fields.map((key,i)=>[key,
                pathPrevious && key!=='maxChecks' && key!=='waiting' ? (values[i]-pathPrevious[i])>>>0 : values[i]]))
              console.log('PATH',sim,JSON.stringify(sample))
              pathPrevious=values
            }
            const units=Array.from(stress.roster(host),([id,{x,y}])=>[id,x,y])
            console.log('ROSTER',sim,units.length,createHash('sha256').update(JSON.stringify(units)).digest('hex'))
          }
        }
        if(move(sim)){
          lastTick=sim
          stopped=true
          break
        }
        assert(sim-firstTick<300,'orders did not drain')
      }
      if(sidebar && firstTick && sim>=firstTick+30+clicked*3 && clicked<6){
        const box=[...host.ui.windows.values()].reverse().find(w=>w.visible && !w.items && w.w>=640)
        const x=box.w-(clicked<3?100:48),y=29,phase=clicked%3
        session.mouseX=x
        session.keys=new Set(phase===1?[1]:[])
        session.mouseY=y
        if(sidebarCommand){
          if(phase===2)host.put(0xa8eda0,clicked<3?9:1)
        }else host.ui.post(box.hwnd,0x200+phase,phase===1?1:0,y<<16|x)
        console.log('SIDEBAR',box.w,x,y,clicked++)
      }
      if(audit && firstTick!==undefined){
        audit.sample(sim,tick)
        if(name==='kernel32.dll!Sleep' && audit.pacer()){
          await audit.inject(pc,tick,()=>frames)
          tick++
        }
      }
      if(campaignScore && !scoreClicked && sim>0 && sim<100000)lastTick=sim
      if (!campaignScore && !move && sim>=firstTick+(pixels || audit?120:sidebar?60:10) && sim<100000) {
        lastTick=sim
        stopped=true
        break
      }
    }
    if(pair && /^(wsock32|ws2_32)\.dll!/i.test(name))assert.equal(name,'wsock32.dll!WSAStartup')
    if ((record || sync) && name==='kernel32.dll!GetTickCount' && host.get(x.stack())===(ra2?0x5158e4:0x52fdf4)) {
      const seed=pair?pair.seeds[seeds.length]:source?source.seeds[seeds.length]:tick
      assert(Number.isInteger(seed) && seed>=0 && seed<=0xffffffff)
      seeds.push(seed)
      x.reply(seed,0)
      continue
    }
    try { await host.invoke(name) }
    catch (e) {
      if (!e.message?.startsWith('unresolved ')) throw e
      console.log(hex(x.last()),hex(pc),e.message)
      if (session.trace) {
        const stack=Array.from({length:Math.min(1024,(0xf00000-x.stack())>>>2)},(_,i)=>host.get(x.stack()+4*i))
        console.log('Possible callers',stack.filter(p=>p>=0x401000 && p<0x7e0000 &&
          [0xe8,0xff].includes(host.mem[p-5])).map(hex).slice(0,16).join(' '))
      }
      stopped = true
      break
    }
    if (!meta.launcher && resume && (name.endsWith('SetEvent')||name.endsWith('ReleaseMutex'))) {
      const wake=resume
      resume=null
      wake(true)
      await new Promise(resolve=>setImmediate(resolve))
    }
    seen.add(name)
    if (!meta.launcher && saveProbe && name==='IStorage!2' && events.includes('press:1735')) {
      const key=(await files.store.keys()).find(k=>k.toLowerCase().endsWith('.sav'))
      if (key && (await files.store.get(key)).size>0) {
        console.log('Nonempty save in overlay',key)
        stopped=true
        break
      }
    }
    if (!meta.launcher && (skirmish ? restored || replay.complete : roundTrip)) {stopped=true;break}
  }
  assert(!meta.launcher,'launcher failed to request game')
  assert(stopped,'startup exceeded call budget')
  for (const required of ['kernel32.dll!GetVersion','kernel32.dll!HeapCreate',
      'kernel32.dll!TlsAlloc','kernel32.dll!GetVersionExA','winmm.dll!timeBeginPeriod',
      'kernel32.dll!OpenMutexA','kernel32.dll!SetCurrentDirectoryA','kernel32.dll!ReadFile',
      'host!attached','ole32.dll!OleRun','ITypeLib!Release','ole32.dll!CoRegisterClassObject'])
    assert(seen.has(required),required)
  if (seen.has('kernel32.dll!SetThreadPriority')) {
    assert(workers.has('kernel32.dll!WaitForSingleObject'))
    assert(workers.has('kernel32.dll!ReleaseMutex'))
    assert(workers.has('kernel32.dll!Sleep'))
  }
  if(omega && !meta.launcher)assert(nonzero && frames>0,'MO produced no visible frames')
  if (nonzero && !omega) {
    assert.deepEqual(events.filter(e=>!e.startsWith('battle:')).slice(3,7),['window','ddraw','primary','frame'])
    if (video) assert(session.copied>0,'missing Bink copy')
    else {
      assert(!session.copied && !session.menuCopies,'unexpected video copy')
      assert(ra2 ? archives.every(name=>!entries[name]) : session.skipped,'missing skip')
    }
  }
  if (frames && !omega) assert.deepEqual(events.filter(e=>!e.startsWith('battle:')).slice(3,6),['window','ddraw','primary'])
  if (scripted) {
    if (direct) {
      assert(scenarioProbe,'expected selected scenario')
      assert(!events.some(e=>/^(press:|dialog:(226|256|258|107)$)/.test(e)))
      const base=ra2?0xa3d298:0xa8b238
      const match=session.match
      assert.equal(host.get(base+24),match.mode)
      if(!omega){
        // Check the spawned house, after the engine has consumed the session fields.
        const human=host.get(ra2?0xa35db4:0xa83d4c)
        assert.equal(host.str(host.get(human+0x34)+0x24),'Americans')
        const colors=ra2?0x7f3224:0x83ed14
        assert.equal(host.get(human+(ra2?0x15f40:0x16054)),host.mem[colors+match.players[0].color])
      }
      if(process.env.TEAM) {
        assert.equal(host.get(0xa8b39c),0)
        assert.equal(host.get(base+164),1)
        assert.equal(host.get(0xa8b3a4),0)
        assert.equal(host.get(base+196),1)
        if(match.random)assert.equal(host.get(base+200),0)
      }
      assert.deepEqual([28,36,48,56,60,68,100,132].map(n=>host.get(base+n)),[omega?0:testMap,10000,2,5,match.players.length-1,1,3,1])
      assert.deepEqual([42,43,ra2?168:232,41].map(n=>host.mem[base+n]),[1,0,1,0])
    } else if (loadSave) {
      assert(seen.has('ole32.dll!StgOpenStorage') && scenarioProbe,'missing guest load')
      assert.deepEqual(events.filter(e=>e.startsWith('press:')),['press:1667','press:1673','press:1039'])
    } else {
      assert(scenarioProbe,'guest did not probe '+mission)
      assert(!events.some(e=>/^(press:|dialog:(226|256|148)$)/.test(e)))
      const scenario=host.get(ra2?0xa3d290:0xa8b230)
      const difficulty=session.battle.difficulty
      assert.deepEqual([host.get(scenario+0x610),host.get(scenario+0x60c)],[2-difficulty,difficulty])
      events.push('verified-difficulty:'+difficulty)
    }
    if(campaignScore){
      assert(frames>=scoreFrame+3,'campaign score dialog did not render')
      assert.equal(nextMission,'sov02t.map')
      console.log('Campaign score dialog 259 displayed',scoreFrame,frames,nextMission)
    }
    assert(lastTick>=firstTick+10,'campaign simulation did not advance')
    if(sidebar){
      assert.deepEqual(sidebarDialogs,sidebarSteps.map(([dialog])=>dialog))
      assert.equal(pendingClick,null)
      if(pauseTest==='save'){
        const rows=await files.saves.list()
        assert.equal(rows.length,3)
        assert(rows.every(row=>!row.error && row.size>0))
        const added=rows.filter(row=>!initialSlots.has(row.name))
        assert.equal(added.length,1)
        if(process.env.PAUSE_EXPORT){
          const {file}=await files.saves.read(added[0].name)
          writeFileSync(process.env.PAUSE_EXPORT,new Uint8Array(await file.arrayBuffer()),{flag:'wx'})
        }
      }
    }
    if(audit)audit.finish()
    if(pixels)console.log('PIXELS',JSON.stringify({game,mission,frames,firstTick,lastTick,digest:pixels.digest('hex')}))
    writeFileSync(root+'/events.json',JSON.stringify(events))
    console.log(direct?'Direct skirmish':mission??'Loaded save','guest ticks',firstTick,lastTick)
    return
  }
  if (reload) {
    assert.deepEqual(events.slice(8,14),['dialog:226','press:1667','dialog:256','press:1673',
      'dialog:183','press:1039'])
    assert(restored && seen.has('ole32.dll!OleLoadFromStream'),'missing restored battlefield')
    console.log('Reloaded simulation frame',host.get(frameAddress))
    writeFileSync(root+'/events.json',JSON.stringify(events))
    return
  }
  if (mapTest) {
    await replay.verify()
    writeFileSync(root+'/events.json',JSON.stringify(events))
    writeFileSync(root+'/map-test.json',JSON.stringify(replay.evidence,null,2))
    return
  }
  if (skirmish) {
    assert.deepEqual(events.slice(8,14),['dialog:226','press:1667','dialog:256','press:1401',
      'dialog:258','press:1559'])
    assert(startCommand,'StartGame not delivered')
    console.log('Updates since start input',frames-startFrame)
    if (saveProbe) {
      const key=(await files.store.keys()).find(k=>k.toLowerCase().endsWith('.sav'))
      assert(events.includes('press:1735') && key && (await files.store.get(key)).size>0,
        'missing nonempty save in overlay')
    } else assert(replay.complete,'incomplete skirmish production diagnostic')
    writeFileSync(root+'/events.json',JSON.stringify(events))
    writeFileSync(root+'/skirmish.json',JSON.stringify(replay.evidence,null,2))
    console.log(saveProbe?'Save bytes observed. Reload not tested.':
      ra2?'RA2 skirmish replay checkpoints matched.':'Skirmish production and movement OK. Settlement not tested.')
    return
  }
  assert(roundTrip,'incomplete dialog round trip')
  assert(screens.size>=3,'menu frames did not change')
  assert.deepEqual(events.slice(-9),['dialog:226','press:1667','dialog:256','press:1401',
    'dialog:258','press:1472','dialog:256','press:1670','dialog:226'])
  writeFileSync(root+'/events.json',JSON.stringify(events))
  console.log(JSON.stringify(events))
  console.log(seen.size,'distinct imports handled.','Dialog round trip OK')
}
try { await execute(root+'/launcher') } catch(e) { if(e!==completed) throw e }
finally { await Promise.all([...session.movies].map(m=>m.close())) }
