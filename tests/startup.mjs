import {checkDialogs} from './dialog.mjs'
import {extensions} from './extend.mjs'
import {decode} from '../tools/bink.mjs'
import {createHash} from 'node:crypto'
import {Files} from '../web/files.mjs'
import {localStore} from '../tools/local-store.mjs'
import {writeFileSync,readFileSync,openAsBlob,statfsSync} from 'node:fs'
import assert from 'node:assert/strict'
import {startup} from '../web/startup.mjs'

const root = process.argv[2]
const {image,entries} = JSON.parse(readFileSync(root+'/mount.json'))
const video = process.env.MEDIA==='video'
if (video && !entries['movmd03.mix']) throw Error('MOVMD03.MIX is not mounted')
if (!video) for (const path of ['movies01.mix','movies02.mix','movmd03.mix']) delete entries[path]
const disk = await openAsBlob(image)
const mounts = Object.entries(entries).map(([name,ranges]) =>
  [name,new Blob(ranges.map(([a,b])=>disk.slice(a,b)))])
if (!video) mounts.push(['movmd03.mix',new Blob([new Uint8Array(10)])])
const files = new Files('yuri',mounts,await localStore(root+'/user'))
let tick = 0
const events = [], screens=new Set()
let frames = 0, nonzero = false, action=0, pendingClick
const actions=[[226,1667],[256,1401],[258,1472],[256,1670]]
const session = {video,decode,movies:new Set(),desktops:new Map(),trace:process.env.TRACE,
  onDialog(box,post) {
    if (box.resourceId===226) {
      session.menu=true
      if (action===actions.length) roundTrip=true
    }
    if (box.resourceId!==actions[action]?.[0] || action>=actions.length) return
    const button=box.items.find(c=>c.id===actions[action][1])
    assert(button)
    const ready=tick+6000
    pendingClick=(host,x)=>{
      if (tick<ready) return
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
      action++
      pendingClick=null
    }
  },
  event(name) {
    if (name==='dialog:226' && !session.menu) {
      assert(session.copied || session.skipped)
      events.push('video:'+(session.copied?'video':'skip'))
    }
    if (name!=='dialog:198') events.push(name)
    if(name.startsWith('dialog:')) console.log(name) },
  present(bytes,{w,h,pitch,bits}) {
    assert.equal(bits,16)
    assert.equal(bytes.byteLength,pitch*h)
    frames++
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
  now:()=>tick,delay:async ms=>{ tick+=ms },server:readFileSync(root+'/server.bin'),named:new Map(),storage() {
  const {blocks,bsize,bavail} = statfsSync(root)
  return {quota:blocks*bsize,usage:(blocks-bavail)*bsize}
}}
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
  if (!meta.launcher) {
    checkDialogs(file('pe.bin'))
    events.push('image:'+meta.sha256)
  }
  const invoke = (i,...args) => x.__indirect_function_table.get(i)(...args)
  let extra
  const env = {guest_more:(...args)=>extra?.(...args)??0,invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
    _emscripten_throw_longjmp() { throw Error('longjmp unsupported') }}
  const x = new WebAssembly.Instance(new WebAssembly.Module(file('debug.wasm')),{env,wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}}).exports
  x._initialize?.()
  const host = startup(x,meta,file('pe.bin'),files,session)
  if (!meta.launcher) events.push('imports','entry:'+'0x'+meta.entry.toString(16))
  if (!meta.launcher) extra=extensions(dir,x.memory,host.mem.byteOffset,meta.imports,host.ui.callbacks)
  session.desktops.set(meta.launcher?1:2,host.ui)
  const seen = new Set(), workers = new Set()
  const hex = n => '0x'+n.toString(16)
  let child = null, stopped = false
  for (let i=0; i<6000000; ++i) {
    const pc = x.run(tick)
    if (pc===0x20504 || i%32===0) tick++
    const name = meta.imports[pc]
    if (session.trace && i%100000===99999) console.log(tick,host.pool.current.id,hex(x.last()),name,hex(host.arg(0)))
    if (host.pool.current.id>1 && name) workers.add(name)
    if (process.env.TRACE && !seen.has(name))
      console.log(hex(x.last()),hex(pc),name,[0,1,2,3].map(n=>hex(host.arg(n))))
    if (meta.launcher && name === 'kernel32.dll!CreateProcessA') {
      assert(seen.has('kernel32.dll!ReadFile'))
      assert(seen.has('kernel32.dll!CreateMutexA'))
      assert.equal(host.str(host.arg(1)).toLowerCase(),'gamemd.exe')
      console.log('Launcher requested gamemd.exe after',seen.size,'imports')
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
      assert.equal(host.get(0xb781d0),4)
      assert.equal(host.get(0xb781d4),10)
    }
    if (!meta.launcher && pendingClick && name==='user32.dll!PeekMessageA') pendingClick(host,x)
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
    if (roundTrip && !meta.launcher) {stopped=true;break}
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
  if (nonzero) {
    assert.deepEqual(events.slice(3,7),['window','ddraw','primary','frame'])
    if (video) assert(session.copied>0,'missing Bink copy')
    else assert(session.skipped && !session.copied,'missing skip')
  }
  if (frames) assert.deepEqual(events.slice(3,6),['window','ddraw','primary'])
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
