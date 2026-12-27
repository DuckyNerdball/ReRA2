// Private, offline. Use the original game's own map catalog to associate
// filenames with the existing plaintext [Digest] fields. No archive decoder.
import assert from 'node:assert/strict'
import {openAsBlob,readFileSync,writeFileSync,mkdirSync} from 'node:fs'
import {crc32,deflateSync} from 'node:zlib'
import {Files} from '../web/files.mjs'
import {startup} from '../web/startup.mjs'
import {parseMap} from '../web/maps.mjs'
import {maps} from '../web/battle-maps.mjs'

async function catalog(root,files,game,volume) {
  const complete=Symbol()
  let tick=0,parent,resume,child
  const session={volume,named:new Map(),desktops:new Map(),movies:new Set(),
    match:{game},video:false,now:()=>tick,delay:async ms=>{tick+=ms},
    storage:()=>({quota:2**32,usage:0}),
    async idle(threads) {
      if (threads!==parent) return false
      const pending=new Promise(resolve=>{resume=resolve})
      child??=execute(root)
      if(!await Promise.race([pending,child.then(()=>false)])) throw complete
      return true
    }}
  async function execute(dir) {
    const read=file=>readFileSync(dir+file)
    const meta=JSON.parse(read('meta.json'))
    const invoke=(i,...args)=>x.__indirect_function_table.get(i)(...args)
    const env={invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
      _emscripten_throw_longjmp(){throw Error('longjmp')}}
    const x=new WebAssembly.Instance(new WebAssembly.Module(read('debug.wasm')),
      {env,wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}}).exports
    x._initialize?.()
    if(!meta.launcher && !x.initializeData)session.server=readFileSync(root+'server.bin')
    const host=startup(x,meta,x.initializeData?null:read('pe.bin'),files,session)
    session.desktops.set(meta.launcher?1:2,host.ui)
    for(let i=0;i<6000000;i++) {
      const pc=x.run(tick),name=meta.imports[pc]
      if(pc===0x20504 || i%32===0) tick++
      if(name==='host!match') {
        const table=game==='ra2'?0xa3d8dc:0xa8b8cc
        const catalog=new Map()
        for(const {id} of maps[game]) {
          assert(id<host.get(table+12))
          const row=host.get(host.get(table)+id*4)
          const filename=host.str(row+88),digest=host.str(row+348)
          assert(/^[^/\\:]+\.(map|yrm|mpr)$/i.test(filename),filename)
          catalog.set(id,{filename,digest})
        }
        return catalog
      }
      if(meta.launcher && name==='kernel32.dll!CreateProcessA') {
        session.inherited=[...host.mappings].filter(([,m])=>m.inherit)
        parent=host.pool.threads
        const info=host.arg(9),handle=host.alloc(16),thread=host.alloc(16)
        host.pool.handles.set(handle,{slot:0,id:2})
        host.pool.handles.set(thread,{slot:0,id:2})
        ;[handle,thread,2,2].forEach((v,i)=>host.put(info+4*i,v))
        x.reply(1,10)
      } else if(meta.launcher && parent && name==='kernel32.dll!GetExitCodeProcess') {
        host.put(host.arg(1),259)
        x.reply(1,2)
      } else if(meta.launcher && name==='kernel32.dll!ExitProcess') return child??execute(root)
      else await host.invoke(name)
      if(!meta.launcher && resume && (name.endsWith('SetEvent') || name.endsWith('ReleaseMutex'))) {
        resume(true)
        resume=null
        await new Promise(resolve=>setImmediate(resolve))
      }
    }
    throw Error('Catalog not reached')
  }
  try { return await execute(root+'launcher/') } catch(e) { if(e===complete)return child; throw e }
}

// Keep the preview's aspect ratio. Use a dark keyline and large 5x7
// numerals so seats remain legible after the browser fits a 2:1 panel.
const glyphs=[
  [4,12,4,4,4,4,14],[14,17,1,2,4,8,31],[30,1,1,14,1,1,30],[2,6,10,18,31,2,2],
  [31,16,16,30,1,1,30],[14,16,16,30,17,17,14],[31,1,2,4,8,8,8],[14,17,17,14,17,17,14]
]
function numbered({width:w,height:h,rgb:source},points) {
  const scale=576/Math.max(w,2*h)
  const width=Math.round(w*scale),height=Math.round(h*scale)
  const rgb=Buffer.alloc(3*width*height)
  for(let y=0;y<height;y++)for(let x=0;x<width;x++) {
    const src=(Math.floor(y*h/height)*w+Math.floor(x*w/width))*3,dst=(y*width+x)*3
    rgb[dst]=source[src]
    rgb[dst+1]=source[src+1]
    rgb[dst+2]=source[src+2]
  }
  const clamp=(v,n)=>Math.max(23,Math.min(n-24,Math.round(v*n)))
  const used=[]
  for(const [i,[u,v]] of points.entries()) {
    const cx=clamp(u,width),cy=clamp(v,height)
    let x=cx,y=cy,best=Infinity
    // Shift labels minimally where adjacent bases would obscure each other.
    for(let dy=-90;dy<=90;dy+=3)for(let dx=-90;dx<=90;dx+=3) {
      const d=dx*dx+dy*dy,a=cx+dx,b=cy+dy
      if(d>=best || a<23 || a>=width-23 || b<23 || b>=height-23)continue
      if(used.some(([px,py])=>(px-a)**2+(py-b)**2<46**2))continue
      x=a;y=b;best=d
    }
    assert(Number.isFinite(best))
    used.push([x,y])
    for(let dy=-22;dy<=22;dy++)for(let dx=-22;dx<=22;dx++) {
      const d=dx*dx+dy*dy
      if(d>22**2)continue
      const ink=dx>=-8 && dx<7 && dy>=-10 && dy<11 &&
        (glyphs[i][Math.floor((dy+10)/3)] & (16>>Math.floor((dx+8)/3)))
      rgb.set(ink || d>19**2 ? [11,17,23] : [255,219,87],3*((y+dy)*width+x+dx))
    }
  }
  return {width,height,rgb}
}

// Yuri's header describes the cropped preview. RA2 uses the full map.
function positions(text,starts,w,h) {
  const header=text.match(/\[Header\]([^\[]+)/i)?.[1]??''
  const fields=Object.fromEntries(header.split(/\r?\n/).map(line=>line.split('=')))
  return starts.map(({u,v},i)=>{
    const [x,y]=(fields['Waypoint'+(i+1)]??'').split(',').map(Number)
    const a=(x-fields.StartX)/fields.Width,b=(y-fields.StartY)/fields.Height
    return a>=0 && a<=1 && b>=0 && b<=1 ? [a,b] : [u/(2*w),v/(2*h)]
  })
}

function png({width,height,rgb}) {
  const u32=n=>{const b=Buffer.alloc(4);b.writeUInt32BE(n);return b}
  const chunk=(type,data)=>{
    const body=Buffer.concat([Buffer.from(type),data])
    return Buffer.concat([u32(data.length),body,u32(crc32(body))])
  }
  const stride=width*3,data=Buffer.alloc((stride+1)*height)
  for(let y=0;y<height;y++)data.set(rgb.subarray(y*stride,(y+1)*stride),y*(stride+1)+1)
  return Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),
    chunk('IHDR',Buffer.concat([u32(width),u32(height),Buffer.from([8,2,0,0,0])])),
    chunk('IDAT',deflateSync(data)),chunk('IEND',Buffer.alloc(0))])
}

for(const game of ['ra2','yuri']) {
  const root='build/direct-'+game+'/',out='build/map-previews/'+game+'/'
  const {entries}=JSON.parse(readFileSync(root+'mount.json'))
  const disk=await openAsBlob(root+'assets.bin')
  const sector=async i=>Buffer.from(await disk.slice(i*512,i*512+512).arrayBuffer())
  const boot=await sector((await sector(0)).readUInt32LE(454))
  const volume={serial:boot.readUInt32LE(39),label:boot.toString('ascii',43,54).trimEnd(),sectors:boot[13]}
  const store=new Map()
  const mounts=Object.entries(entries).map(([name,parts])=>[name,new Blob(parts.map(([a,b])=>disk.slice(a,b)))])
  const files=new Files(game,mounts,{get:k=>store.get(k),put:(k,v)=>store.set(k,v),keys:()=>[...store.keys()]})
  for(const k of ['movies01.mix','movies02.mix','movmd03.mix'])files.base.set(k,new Blob([new Uint8Array(10)]))
  const rows=await catalog(root,files,game,volume)
  mkdirSync(out,{recursive:true})
  const byDigest=new Map()
  for(const [name,file] of mounts) {
    if(!/^(multi(md)?\.mix|[^/]+\.(yrm|mpr|mmx|yro))$/.test(name))continue
    const text=Buffer.from(await file.arrayBuffer()).toString('latin1')
    let start=0
    for(const match of text.matchAll(/\[Digest\]\s*1=([\w+/]{27}=)/gi)) {
      const part=text.slice(start,match.index+match[0].length),digest=match[1]
      start=match.index+match[0].length
      const sections=part.match(/\[(Basic|Map|Preview|PreviewPack|Waypoints|IsoMapPack5)\]\r?\n[^\[\x00]*/gi)
      if(sections?.length===6)byDigest.set(digest,(part.match(/\[Header\][^\[]+/i)?.[0]??'')+'\n'+sections.join('\n'))
      else if(/\.(yrm|mpr)$/.test(name))byDigest.set(digest,text)
    }
  }
  const manifest={}
  for(const {id,capacity} of maps[game]) {
    const {filename,digest}=rows.get(id)
    const text=byDigest.get(digest)
    assert(text,'No plaintext preview for '+filename)
    const {preview,starts,w,h}=parseMap(game,text,true)
    assert(starts.length>=capacity,game+" "+id+" needs "+capacity+" starts, got "+starts.length)
    const points=positions(text,starts.slice(0,capacity),w,h)
    writeFileSync(out+id+'.png',png(numbered(preview,points)))
    manifest[id]={filename,w,h,starts:starts.slice(0,capacity),points}
  }
  writeFileSync(out+'starts.json',JSON.stringify(manifest))
  console.log(game,Object.keys(manifest).length,'numbered previews')
}
