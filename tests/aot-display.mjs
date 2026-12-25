// Instrument a temporary copy of the menu replay. Leave the package read-only.
import {mkdtempSync,readFileSync,rmSync,symlinkSync,writeFileSync} from 'node:fs'
import {spawnSync} from 'node:child_process'
import {tmpdir} from 'node:os'
import {join,resolve} from 'node:path'
import assert from 'node:assert/strict'

const dir=resolve(process.argv[2])
const mount=JSON.parse(readFileSync(join(dir,'mount.json')))
assert.equal(mount.image,'assets.bin')
for (const path of ['debug.wasm','launcher/debug.wasm']) {
  const mod=new WebAssembly.Module(readFileSync(join(dir,path)))
  assert(!WebAssembly.Module.imports(mod).some(i=>i.name==='guest_more'))
}

function measure(session,trackFrames,scalar,expand565,surfaceUpdates) {
  let out,pixels,update,convertMs=0,guestMs=0,slices=0,runs=0,calls=0,active=false
  const present=session.present,event=session.event,intervals=[]
  let first,last
  session.event=name=>{
    if (!active && name==='dialog:226') active=true
    event(name)
  }
  session.present=(bytes,surface)=>{
    const {w,h,pitch}=surface
    if (pixels?.length!==w*h) {
      out=new Uint8ClampedArray(w*h*4)
      pixels=new Uint32Array(out.buffer)
      update=surfaceUpdates(w,h,pixels)
    }
    const t=performance.now()
    if (process.env.MODE==='scalar') scalar(bytes,w,h,pitch,out)
    else if (process.env.MODE==='dirty') update(bytes,pitch)
    else expand565(bytes,w,h,pitch,pixels)
    if (active) {
      convertMs+=performance.now()-t
      calls++
    }
    present(bytes,surface)
  }
  trackFrames(session,({now})=>{
    if (!active) return
    if (last!==undefined) intervals.push(now-last)
    first??=now
    last=now
  })
  process.on('beforeExit',()=>{
    assert(intervals.length)
    intervals.sort((a,b)=>a-b)
    console.log('DISPLAY',JSON.stringify({mode:process.env.MODE,calls,runs,slices,guestMs,convertMs,
      changes:intervals.length+1,elapsed:last-first,fps:1000*intervals.length/(last-first),
      p95:intervals[Math.ceil(intervals.length*.95)-1],max:intervals.at(-1),
      late:intervals.filter(t=>t>1000/120).length}))
  })
  return (x,tick)=>{
    if (!active) return x.run(tick)
    const t=performance.now()
    const pc=x.run(tick)
    guestMs+=performance.now()-t
    runs++
    if (pc===0x20504) slices++
    return pc
  }
}

let source=readFileSync(new URL('startup.mjs',import.meta.url),'utf8')
source=source.replace(/from (['"])(\.[^'"]+)\1/g,(_,q,path)=>'from '+JSON.stringify(new URL(path,import.meta.url).href))
assert(source.includes('const replay=') && source.includes('const pc = x.run(tick)'))
source=source.replace('const replay=',`import {scalar} from '${new URL('rgb565.mjs',import.meta.url)}'
import {expand565,surfaceUpdates} from '${new URL('../web/rgb565.mjs',import.meta.url)}'
const timedRun=(${measure})(session,trackFrames,scalar,expand565,surfaceUpdates)
const replay=`).replace('const pc = x.run(tick)','const pc = timedRun(x,tick)')
const modes=process.argv.slice(3)
for (const MODE of modes.length?modes:['scalar','packed']) {
  assert(['scalar','packed','dirty'].includes(MODE))
  const tmp=mkdtempSync(join(tmpdir(),'display-'))
  try {
    for (const name of ['mount.json','assets.bin','launcher','debug.wasm','pe.bin','meta.json','server.bin'])
      symlinkSync(join(dir,name),join(tmp,name))
    writeFileSync(join(tmp,'probe.mjs'),source)
    const result=spawnSync(process.execPath,['probe.mjs',tmp],{cwd:tmp,stdio:'inherit',env:{MODE,MEDIA:'skip',PATH:''}})
    assert.equal(result.status,0)
  } finally {rmSync(tmp,{recursive:true,force:true})}
}
