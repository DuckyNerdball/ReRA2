import {key as mountKey} from './files.mjs'
import {configureMatch} from './skirmish.mjs'
import {themeRead} from './options.mjs'
import {gdi} from './gdi.mjs'
import {storage} from './storage.mjs'
import {fileTime,systemTime,fromFileTime,localFileTime} from './filetime.mjs'
import {resource} from './dialog.mjs'
import {bink} from './bink.mjs'
import {sound} from './sound.mjs'
import {directDraw} from './ddraw.mjs'
import {desktop} from './windows.mjs'
import {scheduler} from './threads.mjs'
import {Registry,guid,clsidFromString} from './registry.mjs'
import {chars,classify,mapCase,compareANSI} from "./ansi.mjs"
export function startup(x, {base,entry,imports,launcher,server,executable}, image, files, session) {
  const now = session.now ?? (()=>performance.now())
  const cwd = 'C:\\Game'
  const exe = executable.toUpperCase()
  const commandLine = !launcher && session.omega ? exe+' -CD -SPEEDCONTROL' : exe
  const offset = x.initGuest(entry, launcher || !x.guestCapacity ? 224 : 320)
  const mem = new Uint8Array(x.memory.buffer,offset,x.guestCapacity?.() ?? (224<<20))
  if (x.initializeData) {
    if (!x.initializeData(0)) throw Error('Missing program data')
  } else mem.set(image,base) // Legacy trace diagnostics only.
  if (!launcher && session.match) {
    if (!x.setBattle?.(11,0)) throw Error('Skirmish API unavailable')
    imports[0x20510]='host!match'
    imports[0x20514]='host!register'
  }
  if (!launcher && session.battle) {
    const {slot,difficulty}=session.battle
    const code=new DataView(new TextEncoder().encode(slot).buffer).getUint32(0,true)
    if (!x.setBattle?.(code,difficulty)) throw Error('Campaign API unavailable')
    session.event?.('battle:'+slot+':'+difficulty)
  }
  const view = new DataView(mem.buffer,mem.byteOffset,mem.length)
  const str = p => new TextDecoder().decode(mem.subarray(p,mem.indexOf(0,p)))
  function widePath(p){
    let path=''
    for(;view.getUint16(p,true);p+=2)path+=String.fromCharCode(view.getUint16(p,true))
    return path
  }
  const put = (p,v) => view.setUint32(p,v,true)
  const get = p => view.getUint32(p,true)
  for (const slot of Object.keys(imports)) put(+slot,+slot)
  const arg = i => get(x.stack()+4*(i+1))
  const dcState={},storageState={}
  const regions = new Map(), released = new Map()
  let filter = 0
  const environment = new Map(), folders = new Set()
  const registry = session.registry ??= new Registry()
  const mutexes = new Map()
  const timers = new Map()
  const heaps = new Set()
  const live = new Map()
  const free = new Map()
  function release(p) {
    const {size}=live.get(p)
    live.delete(p)
    if (!free.has(size)) free.set(size,[])
    free.get(size).push(p)
  }
  let attached = false
  let next = 0x1000000, spare
  // Keep the DLL, DirectDraw surfaces (64..128 MiB) and thread stacks separate.
  const lowLimit=server?.base??0x4000000, highLimit=mem.length-(32<<20)
  let afterDLL=server ? server.base+(x.regionSize ? x.regionSize(1) : session.server.byteLength) : 0x4000000
  if(session.omega && !launcher)afterDLL=0x3200000
  function alloc(size, alignment=16) {
    const length=Math.ceil(Math.max(size,1)/16)*16
    // A large MIX allocation can strand the rest of the low heap.
    // Keep this range available to later small buffers and file handles.
    if (spare && alignment===16 && length<=lowLimit-spare) {
      const addr=spare
      spare+=length
      return addr
    }
    let addr=Math.ceil(next/alignment)*alignment
    if (next<0x8000000 && length>lowLimit-addr) {
      if (session.trace) console.log('Switching heap region',next,size)
      if (length>highLimit-0x8000000) return 0
      if (entry===0x785aa0) spare=next
      addr=0x8000000
    }
    if (length > highLimit-addr) {
      const tail=Math.ceil(afterDLL/alignment)*alignment
      if (length>0x4000000-tail) {
        const reused=reuseHeap(free,length,alignment)
        if(reused)mem.fill(0,reused,reused+length)
        else if(session.trace)console.log('Out of guest memory',size)
        return reused
      }
      afterDLL=tail+length
      return tail
    }
    next=addr+length
    return addr
  }
  const searches = new Map()
  const handles = new Map()
  const mappings = new Map()
  if (!launcher && session.inherited) {
    for (const [h,m] of session.inherited) mappings.set(h,{...m,p:0})
  }
  const views = new Map()
  const classes = new Map()
  const libraries = new Map()
  const pool = scheduler(x,{arg,get,put,mem,alloc,mutexes,session,str})
  const movie=launcher?null:bink({session,imports,handles,files,mem,arg,alloc,put,str,now,x})
  const ds=sound({x,mem,get,put,arg,alloc,imports,now,session})
  const dd=directDraw({x,mem,get,put,arg,alloc,imports,session,resize:(h,m)=>ui.fullscreen(h,m)})
  const ui=desktop({x,base,view,mem,put,get,arg,str,alloc,imports,pool,session})
  imports[0x20500]='host!threadReturn'
  imports[0x20504]='host!slice'
  function callback(entry,slot,args) {
    imports[slot]='host!'+['classFactory','createInstance','releaseFactory','runnable',
      'registerClass'][(slot-0x20300)/4]
    x.enterGuest(entry,args.length+1)
    put(x.stack(),slot)
    args.forEach((v,i)=>put(x.stack()+4+4*i,v))
  }
  // Yuri allocates the human record after host!register. Match its two
  // saved defaults and the newly inserted player before scenario setup.
  let localPlayer
  async function invoke(name) {
    const t=pool.current
    switch (name) {
    // No import to execute. The wrapper still forces a thread switch.
    case 'host!slice': return
    case 'host!match': return configureMatch(x,mem,get,put,session.match)
    case 'host!register': {
      const ra2=session.match.game==='ra2'
      if (!x.retval() || get(x.retval()+40)!==session.match.mode) throw Error('Game type unavailable')
      const human=session.match.players[0]
      if(!ra2 && (human.position!==-1 || human.team!==-1)) localPlayer=human
      session.event?.('skirmish:'+session.match.map)
      put(ra2?0xa3d29c:0xa8b23c,x.retval())
      return x.enterGuest(ra2?0x683302:0x6ad63b,0)
    }
    case 'kernel32.dll!GetVersion': return x.reply(0x88ae0a04,0) // Windows 98 SE
    case 'kernel32.dll!HeapCreate': {
      if (arg(2)) throw Error('fixed heap')
      const heap = alloc(16)
      if (heap) heaps.add(heap)
      return x.reply(heap,3)
    }
    case 'kernel32.dll!HeapAlloc':
    case 'kernel32.dll!HeapReAlloc': {
      const realloc=name.endsWith('ReAlloc'), argc=realloc?4:3
      const heap=arg(0), flags=arg(1), old=realloc?arg(2):0
      const cell=live.get(old)
      if (!heaps.has(heap) || realloc && cell?.heap!==heap) {
        t.error=87
        return x.reply(0,argc)
      }
      const bytes=arg(argc-1), size=Math.ceil(Math.max(bytes,1)/16)*16
      let p=old
      if (!cell || size>cell.size) {
        if (cell && flags&16) return x.reply(0,argc)
        p=free.get(size)?.pop()??alloc(size)
        if (!p) return x.reply(0,argc)
        if (cell) {
          mem.copyWithin(p,old,old+cell.bytes)
          release(old)
        }
      }
      if (flags&8 && bytes>(cell?.bytes??0)) mem.fill(0,p+(cell?.bytes??0),p+bytes)
      live.set(p,{heap,size:Math.max(size,cell?.size??0),bytes})
      return x.reply(p,argc)
    }
    case 'kernel32.dll!HeapFree': {
      if (live.get(arg(2))?.heap!==arg(0)) { t.error=87; return x.reply(0,3) }
      release(arg(2))
      return x.reply(1,3)
    }
    case 'kernel32.dll!HeapDestroy': {
      if (!heaps.delete(arg(0))) { t.error=87;return x.reply(0,1) }
      for (const [p,cell] of live) if (cell.heap===arg(0)) release(p)
      return x.reply(1,1)
    }
    case 'kernel32.dll!VirtualFree': {
      const p=arg(0), size=arg(1), type=arg(2)
      if (type===0x8000 && !size && regions.has(p)) {
        const length=regions.get(p)
        regions.delete(p)
        mem.fill(0,p,p+length)
        if (!released.has(length)) released.set(length,[])
        released.get(length).push(p)
        return x.reply(1,3)
      }
      if (type===0x4000) {
        const start=Math.floor(p/4096)*4096
        const end=size?Math.ceil((p+size)/4096)*4096:p+(regions.get(p)??0)
        if (end>start && [...regions].some(([a,n])=>start>=a&&end<=a+n)) {
          mem.fill(0,start,end)
          return x.reply(1,3)
        }
      }
      t.error=487
      return x.reply(0,3)
    }
    case 'kernel32.dll!VirtualAlloc': {
      let p = arg(0)
      const size = Math.ceil(arg(1)/4096)*4096
      if (!p && size) {
        p = released.get(size)?.pop() ?? alloc(size,65536)
        if (p) regions.set(p,size)
      } else if (![...regions].some(([a,n])=>p>=a && p+size<=a+n)) {
        t.error = 487
        return x.reply(0,4)
      }
      return x.reply(p,4)
    }
    case 'kernel32.dll!SetProcessAffinityMask':
      // Single-threaded Wasm provides only processor zero.
      if(arg(0)!==0xffffffff || arg(1)!==1){t.error=87;return x.reply(0,2)}
      return x.reply(1,2)
    case 'kernel32.dll!GetCurrentProcessId': return x.reply(1,0)
    case 'kernel32.dll!GetCurrentProcess': return x.reply(-1,0)
    case 'kernel32.dll!InitializeSListHead':
      mem.fill(0,arg(0),arg(0)+8)
      return x.reply(0,1)
    case 'kernel32.dll!InterlockedFlushSList': {
      const head=get(arg(0))
      put(arg(0),0)
      if(head)put(arg(0)+4,(get(arg(0)+4)+65536)&0xffff0000)
      return x.reply(head,1)
    }
    case 'kernel32.dll!InitializeCriticalSectionAndSpinCount':
      mem.fill(0,arg(0),arg(0)+24)
      put(arg(0)+4,-1)
      put(arg(0)+20,arg(1))
      return x.reply(1,2)
    case 'kernel32.dll!GetProcessHeap':
      heaps.add(0x20a00)
      return x.reply(0x20a00,0)
    case 'kernel32.dll!GetStartupInfoW':
    case 'kernel32.dll!GetStartupInfoA':
      mem.fill(0,arg(0),arg(0)+68)
      put(arg(0),68)
      return x.reply(0,1)
    case 'kernel32.dll!GetStdHandle':
      return x.reply(0,1)
    case 'kernel32.dll!GetCommandLineW': {
      const p=alloc(2*(commandLine.length+1))
      for(let i=0;i<commandLine.length;i++)view.setUint16(p+2*i,commandLine.charCodeAt(i),true)
      view.setUint16(p+2*commandLine.length,0,true)
      return x.reply(p,0)
    }
    case 'kernel32.dll!GetCommandLineA':
    case 'kernel32.dll!GetEnvironmentStrings': {
      const bytes = new TextEncoder().encode(name.endsWith('LineA') ? commandLine : 'TEMP=C:/TEMP')
      const p = alloc(bytes.length+2)
      mem.set(bytes,p)
      return x.reply(p,0)
    }
    case 'kernel32.dll!GetFileType':
      if (handles.has(arg(0))) return x.reply(1,1)
      if (arg(0) !== 0) throw Error('unknown handle')
      t.error = 6
      return x.reply(0,1)
    case 'kernel32.dll!GetEnvironmentStringsW':
      t.error = 120
      return x.reply(0,0)
    case 'kernel32.dll!SetHandleCount': return x.reply(arg(0),1)
    case 'kernel32.dll!FreeEnvironmentStringsA': return x.reply(1,1)
    case 'kernel32.dll!GetModuleFileNameW':
    case 'kernel32.dll!GetModuleFileNameA': {
      if (arg(0) && arg(0)!==base && arg(0)!==server?.base) throw Error('unknown module')
      const bytes = new TextEncoder().encode(cwd+String.fromCharCode(92)+(arg(0)===server?.base?server.name:exe))
      const n = Math.min(bytes.length,arg(2))
      if(name.endsWith('W')){
        for(let i=0;i<n;i++)view.setUint16(arg(1)+2*i,bytes[i],true)
        if(n<arg(2))view.setUint16(arg(1)+2*n,0,true)
      }else{
        mem.set(bytes.subarray(0,n),arg(1))
        if(n<arg(2))mem[arg(1)+n]=0
      }
      return x.reply(n,3)
    }
    case 'kernel32.dll!FindResourceA': {
      const address=resource(view,arg(0)||base,arg(2),arg(1))
      if (!address) t.error=1814
      return x.reply(address,3)
    }
    case 'kernel32.dll!LoadResource': return x.reply(arg(1),2)
    case 'kernel32.dll!LockResource': return x.reply(arg(0),1)
    case 'kernel32.dll!LoadLibraryExW':
    case 'kernel32.dll!GetModuleHandleW': {
      const load=name.endsWith('ExW')
      if(!load && !arg(0))return x.reply(base,1)
      const path=widePath(arg(0))
      if(/^kernel32(\.dll)?$/i.test(path))return x.reply(0x20000,load?3:1)
      t.error=126
      return x.reply(0,load?3:1)
    }
    case 'kernel32.dll!GetModuleHandleA':
      if (arg(0)) {
        const dll = new TextDecoder().decode(mem.subarray(arg(0),mem.indexOf(0,arg(0)))).toLowerCase()
        if (dll === 'kernel32' || dll === 'kernel32.dll') return x.reply(0x20000,1)
        throw Error('named module '+dll)
      }
      return x.reply(base,1)
    case 'kernel32.dll!IsValidCodePage': return x.reply(Number([1252,437].includes(arg(0))),1)
    case 'kernel32.dll!GetACP': return x.reply(1252,0)
    case 'kernel32.dll!GetOEMCP': return x.reply(437,0)
    case 'kernel32.dll!GetCPInfo':
      if (![0,1252,437].includes(arg(0))) throw Error('codepage')
      mem.fill(0,arg(1),arg(1)+20)
      put(arg(1),1)
      mem[arg(1)+4] = 63
      return x.reply(1,2)
    case 'kernel32.dll!GetStringTypeW': t.error=120; return x.reply(0,4)
    case 'kernel32.dll!GetUserDefaultLCID': return x.reply(0x409,0)
    case 'kernel32.dll!GetLocaleInfoW': t.error=120; return x.reply(0,4)
    case 'kernel32.dll!CompareStringW': t.error=120; return x.reply(0,6)
    case 'kernel32.dll!CompareStringA':
      return x.reply(compareANSI(mem,arg(1),arg(2),arg(3)|0,arg(4),arg(5)|0),6)
    case 'kernel32.dll!MulDiv': {
      const product=(arg(0)|0)*(arg(1)|0), divisor=arg(2)|0
      const result=Math.sign(product/divisor)*Math.round(Math.abs(product/divisor))
      return x.reply(Math.abs(result)<=0x7fffffff?result:-1,3)
    }
    case 'kernel32.dll!LCMapStringW': t.error=120; return x.reply(0,6)
    case 'kernel32.dll!GetStringTypeA':
      if (arg(1)!==1 || arg(3)>256) throw Error('classification')
      for (let i=0;i<arg(3);i++)
        view.setUint16(arg(4)+2*i,classify(mem[arg(2)+i]),true)
      return x.reply(1,5)
    case 'kernel32.dll!LCMapStringA': {
      const n = arg(3)
      if (![256,512].includes(arg(1)) || n>256) throw Error('map flags')
      if (arg(5) && arg(5)<n) { t.error=122; return x.reply(0,6) }
      if (arg(5)) mem.set(mem.slice(arg(2),arg(2)+n).map(b=>mapCase(b,arg(1))),arg(4))
      return x.reply(n,6)
    }
    case 'kernel32.dll!GetProcAddress': {
      const proc = new TextDecoder().decode(mem.subarray(arg(1),mem.indexOf(0,arg(1))))
      if (arg(0)===0x20600 && proc==='DllGetVersion') { imports[0x20604]='comctl32.dll!DllGetVersion'; return x.reply(0x20604,2) }
      if (attached && arg(0)===server.base && Object.hasOwn(server.exports,proc))
        return x.reply(server.exports[proc],2)
      if (arg(0)!==0x20000 || !['IsProcessorFeaturePresent','GetDiskFreeSpaceExA'].includes(proc)) {t.error=127;return x.reply(0,2)}
      const address = proc==='IsProcessorFeaturePresent'?0x20100:0x20104
      imports[address]='kernel32.dll!'+proc
      return x.reply(address,2)
    }
    case 'kernel32.dll!IsProcessorFeaturePresent':
      // The MO translation models scalar SSE in the guest XMM register bank.
      return x.reply(Number(!!session.omega && arg(0)===6),1)
    case 'kernel32.dll!SetUnhandledExceptionFilter': {
      const old = filter
      filter = arg(0)
      return x.reply(old,1)
    }
    case 'winmm.dll!timeGetTime':
    case 'kernel32.dll!GetTickCount': return x.reply(Math.floor(now()),0)
    case 'kernel32.dll!QueryPerformanceFrequency':
      view.setBigUint64(arg(0),1000000n,true)
      return x.reply(1,1)
    case 'winmm.dll!timeBeginPeriod':
    case 'winmm.dll!timeEndPeriod': {
      const ms = arg(0)
      const count = (timers.get(ms)??0)+(name.endsWith('BeginPeriod')?1:-1)
      if (!ms || ms>1000 || count<0) return x.reply(97,1)
      timers.set(ms,count)
      return x.reply(0,1)
    }
    case 'kernel32.dll!GetVersionExA': {
      const p = arg(0)
      if(get(p)!==148) { t.error=87; return x.reply(0,1) }
      put(p+4,4)
      put(p+8,10)
      put(p+12,0x040a08ae)
      put(p+16,1)
      mem.fill(0,p+20,p+148)
      mem.set([32,65],p+20)
      return x.reply(1,1)
    }
    case 'wsock32.dll!WSAStartup':
      return x.reply(10091,2) // WSASYSNOTREADY in offline diagnostic runs
    case 'ole32.dll!OleInitialize':
      if (arg(0)) return x.reply(0x80070057,1)
      return x.reply(t.oleDepth++ ? 1 : 0,1)
    case 'ole32.dll!OleUninitialize':
      if (!t.oleDepth) throw Error('OLE not initialized')
      --t.oleDepth
      return x.reply(0,0)
    case 'kernel32.dll!HeapSize': {
      const cell = live.get(arg(2))
      return x.reply(cell?.heap === arg(0) ? cell.size : -1,3)
    }
    case 'kernel32.dll!CreateMutexA': {
      const label = arg(2) ? new TextDecoder().decode(mem.subarray(arg(2),mem.indexOf(0,arg(2)))) : null
      const existing = label && session.named.get(label)
      t.error = existing ? 183 : 0
      const handle = alloc(16)
      mutexes.set(handle,existing || {label,depth:arg(1)?1:0,owner:arg(1)?t:null})
      const mutex = mutexes.get(handle)
      mutex.refs = (mutex.refs??0)+1
      if (label) session.named.set(label,mutex)
      return x.reply(handle,3)
    }
    case 'kernel32.dll!CloseHandle':
      if (pool.close(arg(0)) || handles.delete(arg(0)) || mappings.delete(arg(0))) return x.reply(1,1)
      if (!mutexes.has(arg(0))) throw Error('unknown handle')
      const obj = mutexes.get(arg(0))
      if (!--obj.refs) session.named.delete(obj.label)
      mutexes.delete(arg(0))
      return x.reply(1,1)
    case 'user32.dll!MessageBoxA':
      throw Error(str(arg(2))+' '+str(arg(1)))
    case 'user32.dll!MessageBoxW':
      throw Error(widePath(arg(2))+' '+widePath(arg(1)))
    case 'kernel32.dll!CreateDirectoryW': {
      let path
      try{path=mountKey(widePath(arg(0)))}catch{t.error=3;return x.reply(0,2)}
      if(folders.has(path)){t.error=183;return x.reply(0,2)}
      if(path.includes('/') && !folders.has(path.slice(0,path.lastIndexOf('/')))){t.error=3;return x.reply(0,2)}
      folders.add(path)
      return x.reply(1,2)
    }
    case 'kernel32.dll!GetCurrentDirectoryW':
      if(arg(0)<=cwd.length)return x.reply(cwd.length+1,2)
      for(let i=0;i<cwd.length;i++)view.setUint16(arg(1)+2*i,cwd.charCodeAt(i),true)
      view.setUint16(arg(1)+2*cwd.length,0,true)
      return x.reply(cwd.length,2)
    case 'kernel32.dll!GetCurrentDirectoryA':
      if (arg(0)<=cwd.length) return x.reply(cwd.length+1,2)
      mem.set(new TextEncoder().encode(cwd),arg(1))
      mem[arg(1)+cwd.length]=0
      return x.reply(cwd.length,2)
    case 'comctl32.dll!#17': return x.reply(0,0) // InitCommonControls
    case 'kernel32.dll!GetLogicalDriveStringsA':
      if (arg(0)<5) return x.reply(5,2)
      mem.set([67,58,92,0,0],arg(1)) // C drive only
      return x.reply(4,2)
    case 'kernel32.dll!GetDriveTypeA':
      return x.reply(!arg(0) || str(arg(0)).toLowerCase()===cwd.slice(0,3).toLowerCase()?3:1,1)
    case 'kernel32.dll!SetCurrentDirectoryA':
      if (!['c:',cwd.toLowerCase(),cwd.toLowerCase()+String.fromCharCode(92)].includes(str(arg(0)).toLowerCase())) {
        t.error=3
        return x.reply(0,1)
      }
      return x.reply(1,1)
    case 'kernel32.dll!GetEnvironmentVariableA': {
      const value=environment.get(str(arg(0)).toUpperCase())
      if (value===undefined) { t.error=203; return x.reply(0,3) }
      const bytes=new TextEncoder().encode(value+'\0')
      if (arg(2)<bytes.length) return x.reply(bytes.length,3)
      mem.set(bytes,arg(1))
      return x.reply(bytes.length-1,3)
    }
    case 'kernel32.dll!SetEnvironmentVariableA':
      if (arg(1)) environment.set(str(arg(0)).toUpperCase(),str(arg(1)))
      else environment.delete(str(arg(0)).toUpperCase())
      return x.reply(1,2)
    case 'kernel32.dll!CreateFileW':
    case 'kernel32.dll!CreateFileA': {
      const write=!!(arg(1)&0x40000000), disposition=arg(4)
      const path=name.endsWith('W')?widePath(arg(0)):str(arg(0))
      if (!write && disposition!==3 || disposition<1 || disposition>5) {
        t.error=87
        return x.reply(-1,7)
      }
      const handle = alloc(16)
      if (session.trace) console.log('open',str(arg(0)))
      try {
        let file
        if (!write) file=await files.open(path)
        else {
          if (disposition!==2) {
            try { file=await files.open(path,'r+') }
            catch(e) {
              if (e.message!=='file missing' || [3,5].includes(disposition)) throw e
            }
          }
          if (file && disposition===1) {t.error=80;return x.reply(-1,7)}
          t.error=file && disposition===4?183:0
          if (!file || disposition===5) file=await files.open(path,'w')
        }
        if (/(?:^|[\\/])theme(?:md)?\.mix$/i.test(path)) file.theme=true
        handles.set(handle,file)
      }
      catch (e) {
        if (e.message==='read only') {t.error=5;return x.reply(-1,7)}
        if (!['file missing','outside mount','invalid path'].includes(e.message)) throw e
        t.error=e.message==='file missing'?2:3
        return x.reply(-1,7)
      }
      return x.reply(handle,7)
    }
    case 'kernel32.dll!FlushFileBuffers': return x.reply(Number(handles.has(arg(0))),1)
    case 'kernel32.dll!WriteFile': {
      const file=handles.get(arg(0))
      if (arg(3)) put(arg(3),0)
      if (!file || arg(4)) { t.error=file?87:6;return x.reply(0,5) }
      try { await file.write(mem.slice(arg(1),arg(1)+arg(2))) }
      catch (e) {
        if (e.message!=='read only') throw e
        t.error=5
        return x.reply(0,5)
      }
      if (arg(3)) put(arg(3),arg(2))
      return x.reply(1,5)
    }
    case 'kernel32.dll!ReadFile': {
      if (arg(4)) throw Error('overlapped read')
      const file=handles.get(arg(0))
      const dst=arg(1), length=arg(2)
      let data=file.readCached?.(mem,dst,length)
      if (!data) {
        data=await file.read(length)
        mem.set(data,dst)
      }
      if(file.theme) themeRead(file,data,t)
      put(arg(3),data.length)
      return x.reply(1,5)
    }
    case 'kernel32.dll!GetFileSize':
      if (arg(1)) put(arg(1),0)
      return x.reply(await handles.get(arg(0)).size(),2)
    case 'kernel32.dll!FileTimeToLocalFileTime': {
      const value=view.getBigUint64(arg(0),true)
      const local=localFileTime(value)
      if (local===null) { t.error=87;return x.reply(0,2) }
      view.setBigUint64(arg(1),local,true)
      return x.reply(1,2)
    }
    case 'kernel32.dll!GetDateFormatA':
    case 'kernel32.dll!GetTimeFormatA': {
      const date=name.endsWith('DateFormatA'), flags=arg(1)
      if (arg(0)!==0x400 || arg(3) || (date?![0,1].includes(flags):flags>3))
        throw Error('unsupported time format '+name+' '+flags)
      const d=systemTime(view,arg(2))
      if (!d) { t.error=87;return x.reply(0,6) }
      const pad=n=>String(n).padStart(2,'0')
      const hour=d.getUTCHours()
      const text=date ? (d.getUTCMonth()+1)+'/'+d.getUTCDate()+'/'+d.getUTCFullYear()
        : String(hour%12||12)+(flags&1?'':':'+pad(d.getUTCMinutes())+(flags&2?'':':'+pad(d.getUTCSeconds())))+
          (hour<12?' AM':' PM')
      if (arg(5)) {
        if (arg(5)<=text.length) { t.error=122;return x.reply(0,6) }
        mem.set(new TextEncoder().encode(text+'\0'),arg(4))
      }
      return x.reply(text.length+1,6)
    }
    case 'kernel32.dll!SystemTimeToFileTime': {
      const date=systemTime(view,arg(0))
      if (!date) { t.error=87;return x.reply(0,2) }
      view.setBigUint64(arg(1),fileTime(date),true)
      return x.reply(1,2)
    }
    case 'kernel32.dll!CompareFileTime': {
      const a=view.getBigUint64(arg(0),true), b=view.getBigUint64(arg(1),true)
      return x.reply(a<b?-1:a>b?1:0,2)
    }
    case 'kernel32.dll!GetSystemTimeAsFileTime':
    case 'ole32.dll!CoFileTimeNow':
      view.setBigUint64(arg(0),fileTime(new Date()),true)
      return x.reply(0,1)
    case 'kernel32.dll!FileTimeToSystemTime':
    case 'kernel32.dll!GetSystemTime':
    case 'kernel32.dll!GetLocalTime': {
      const convert=name.endsWith('FileTimeToSystemTime')
      const d=convert?fromFileTime(view.getBigUint64(arg(0),true)):new Date()
      if (isNaN(d.getTime()) || d.getUTCFullYear()>30827) { t.error=87;return x.reply(0,2) }
      const fields = name.endsWith('SystemTime') ? [d.getUTCFullYear(),d.getUTCMonth()+1,d.getUTCDay(),d.getUTCDate(),d.getUTCHours(),d.getUTCMinutes(),d.getUTCSeconds(),d.getUTCMilliseconds()] : [d.getFullYear(),d.getMonth()+1,d.getDay(),d.getDate(),
        d.getHours(),d.getMinutes(),d.getSeconds(),d.getMilliseconds()]
      fields.forEach((v,i)=>view.setUint16(arg(convert?1:0)+2*i,v,true))
      return convert?x.reply(1,2):x.reply(0,1)
    }
    case 'kernel32.dll!GetTimeZoneInformation':
      mem.fill(0,arg(0),arg(0)+172)
      put(arg(0),new Date().getTimezoneOffset())
      return x.reply(0,1)
    case 'user32.dll!CharToOemBuffA': {
      // GetACP and GetOEMCP expose Windows-1252 and OEM US respectively.
      const high='ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥₧ƒáíóúñÑªº¿⌐¬½¼¡«»░▒▓│┤╡╢╖╕╣║╗╝╜╛┐└┴┬├─┼╞╟╚╔╩╦╠═╬╧╨╤╥╙╘╒╓╫╪┘┌█▄▌▐▀αßΓπΣσµτΦΘΩδ∞φε∩≡±≥≤⌠⌡÷≈°∙·√ⁿ²■ '
      const src=arg(0),dst=arg(1),length=arg(2)
      if(!src || !dst || src+length>mem.length || dst+length>mem.length)return x.reply(0,3)
      mem.copyWithin(dst,src,src+length)
      for(let i=dst;i<dst+length;i++){
        if(mem[i]<128)continue
        const code=high.indexOf(chars[mem[i]])
        mem[i]=code<0?63:128+code
      }
      return x.reply(1,3)
    }
    case 'kernel32.dll!WideCharToMultiByte':
    case 'kernel32.dll!MultiByteToWideChar': {
      if (![0,1252].includes(arg(0))) throw Error('codepage')
      const wide = name.endsWith('MultiByte')
      const argc = wide ? 8 : 6
      let used = false, n = 0
      while (n < arg(3)) {
        const c = wide ? view.getUint16(arg(2)+n*2,true) : view.getUint8(arg(2)+n)
        const b = wide ? chars.indexOf(String.fromCharCode(c)) : chars[c].charCodeAt(0)
        if (b<0) used = true
        if (arg(5)) {
          if (n>=arg(5)) { t.error=122; return x.reply(0,argc) }
          if (wide) mem[arg(4)+n]=b<0 ? (arg(6)?mem[arg(6)]:63) : b
          else view.setUint16(arg(4)+2*n,b,true)
        }
        n++
        if (!c && arg(3)===0xffffffff) break
      }
      if (wide && arg(7)) put(arg(7),Number(used))
      return x.reply(n,argc)
    }
    case 'advapi32.dll!RegOpenKeyExA':
    case 'advapi32.dll!RegCreateKeyExA': {
      const create = name.endsWith('CreateKeyExA')
      const key = registry.open(arg(0),str(arg(1)),create)
      if (!key) return x.reply(2,5)
      put(arg(create?7:4),key.h)
      if (create && arg(8)) put(arg(8),key.exists?2:1)
      return x.reply(0,create?9:5)
    }
    case 'advapi32.dll!RegSetValueExA':
      registry.set(arg(0),arg(1)?str(arg(1)):'',arg(3),mem.slice(arg(4),arg(4)+arg(5)))
      return x.reply(0,6)
    case 'advapi32.dll!RegCloseKey':
      return x.reply(registry.handles.delete(arg(0))?0:6,1)
    case 'ole32.dll!CLSIDFromString':
      return x.reply(clsidFromString(view,arg(0),arg(1)),2)
    case 'ole32.dll!StringFromGUID2': {
      const text = guid(mem,arg(0))+String.fromCharCode(0)
      if (arg(2)<text.length) return x.reply(0,3)
      for(let i=0;i<text.length;i++) view.setUint16(arg(1)+2*i,text.charCodeAt(i),true)
      return x.reply(text.length,3)
    }
    case 'kernel32.dll!OpenMutexA': {
      const obj = session.named.get(str(arg(2)))
      if (!obj) { t.error=2; return x.reply(0,3) }
      const h = alloc(16)
      obj.refs++
      mutexes.set(h,obj)
      return x.reply(h,3)
    }
    case 'kernel32.dll!CreateFileMappingA': {
      if (arg(0)!==0xffffffff || arg(3) || arg(5) || !arg(4)) throw Error('unsupported mapping')
      const h = alloc(16)
      const p = alloc(arg(4))
      if (!p) { t.error=8; return x.reply(0,6) }
      mappings.set(h,{p,size:arg(4),inherit:arg(1)&&get(arg(1)+8),data:mem.subarray(p,p+arg(4))})
      return x.reply(h,6)
    }
    case 'kernel32.dll!MapViewOfFileEx':
    case 'kernel32.dll!MapViewOfFile': {
      const m = mappings.get(arg(0))
      if (!m || arg(2) || arg(3) || arg(4)>m.size) throw Error('unsupported view')
      if (!m.p) {
        m.p=alloc(m.size)
        mem.set(m.data,m.p)
      }
      views.set(m.p,m)
      if (name.endsWith('Ex') && arg(5) && arg(5)!==m.p) {t.error=487;return x.reply(0,6)}
      return x.reply(m.p,name.endsWith('Ex')?6:5)
    }
    case 'kernel32.dll!UnmapViewOfFile':
      return x.reply(Number(views.delete(arg(0))),1)
    case 'kernel32.dll!GetVolumeInformationA': {
      if (arg(0) && str(arg(0)).toLowerCase()!==cwd.slice(0,3).toLowerCase()) {
        t.error=15
        return x.reply(0,8)
      }
      for (const [i,value] of [[1,session.volume.label],[6,'FAT']]) if (arg(i)) {
        if (arg(i+1)<=value.length) { t.error=234; return x.reply(0,8) }
        mem.set(new TextEncoder().encode(value+'\0'),arg(i))
      }
      if (arg(3)) put(arg(3),session.volume.serial)
      if (arg(4)) put(arg(4),255)
      if (arg(5)) put(arg(5),2)
      return x.reply(1,8)
    }
    case 'kernel32.dll!GetDiskFreeSpaceA': {
      const {quota,usage}=await session.storage()
      const clusters=n=>Math.floor(Math.min(0x7fffffff,n)/(512*session.volume.sectors))
      put(arg(1),session.volume.sectors)
      put(arg(2),512)
      put(arg(3),clusters(quota-usage))
      put(arg(4),clusters(quota))
      return x.reply(1,5)
    }
    case 'kernel32.dll!GetDiskFreeSpaceExA': {
      const stats = await session.storage()
      for (const i of [1,2,3]) if (arg(i))
        view.setBigUint64(arg(i),BigInt(i===2 ? stats.quota : stats.quota-stats.usage),true)
      return x.reply(1,4)
    }
    case 'ole32.dll!CoCreateInstance': {
      if (!arg(4)) return x.reply(0x80004003,5)
      put(arg(4),0)
      const clsid=guid(mem,arg(0))
      const local=[...classes.values()].find(c=>!c.weak && c.clsid===clsid && (arg(2)&c.context))
      if (session.trace) console.log('CoCreateInstance',clsid,arg(2),local)
      const key=('hkcr\\clsid\\'+clsid+'\\inprocserver32').toLowerCase()
      if (!local && (!attached || !registry.keys.has(key))) return x.reply(0x80040154,5)
      const iid = alloc(20)
      mem.set([1,0,0,0,0,0,0,0,192,0,0,0,0,0,0,70],iid)
      t.factories.push({out:iid+16})
      // Query the guest's registered object for IClassFactory. Both paths
      // release the acquired interface after CreateInstance.
      if (local) return callback(get(get(local.p)),0x20300,[local.p,iid,iid+16])
      return callback(server.exports.DllGetClassObject,0x20300,[arg(0),iid,iid+16])
    }
    case 'host!classFactory': { // 0x20300
      if (x.retval()<0) { t.factories.pop(); return x.reply(x.retval(),5) }
      const state = t.factories.at(-1)
      const p = state.factory = get(state.out)
      return callback(get(get(p)+12),0x20304,[p,arg(1),arg(3),arg(4)])
    }
    case 'host!createInstance': {
      const state = t.factories.at(-1)
      state.result = x.retval()
      return callback(get(get(state.factory)+8),0x20308,[state.factory])
    }
    case 'host!releaseFactory':
      return x.reply(t.factories.pop().result,5)
    case 'kernel32.dll!LoadLibraryA': {
      const dll = str(arg(0)).toLowerCase()
      if (dll==='comctl32.dll') return x.reply(0x20600,1)
      if (dll!==server?.name) throw Error('unknown library '+dll)
      if (attached) return x.reply(server.base,1)
      if (x.initializeData) {
        if (!x.initializeData(1)) throw Error('Missing component data')
      } else mem.set(session.server,server.base)
      Object.assign(imports,server.imports)
      for (const slot of Object.keys(server.imports)) put(+slot,+slot)
      imports[0x20200]='host!attached'
      return x.attach(server.entry,server.base)
    }
    case 'host!attached':
      if (!x.retval()) throw Error('DLL initialization failed')
      attached = true
      return x.reply(server.base,1)
    case 'kernel32.dll!IsBadReadPtr':
    case 'kernel32.dll!IsBadWritePtr':
      return x.reply(Number(arg(1)>0 && (arg(0)<65536 || arg(0)+arg(1)>mem.length)),2)
    case 'kernel32.dll!lstrlenA':
      return x.reply(arg(0)?mem.indexOf(0,arg(0))-arg(0):0,1)
    case 'kernel32.dll!lstrcatA':
    case 'kernel32.dll!lstrcpyA': {
      const end = mem.indexOf(0,arg(1))
      if (end<0) throw Error('unterminated string')
      mem.set(mem.slice(arg(1),end+1),name.endsWith('catA')?mem.indexOf(0,arg(0)):arg(0))
      return x.reply(arg(0),2)
    }
    case 'kernel32.dll!FreeLibrary':
      if (arg(0)===0x20600) return x.reply(1,1)
      if (arg(0)!==server?.base) throw Error('module handle')
      return x.reply(1,1)
    case 'ole32.dll!OleRun': {
      const iid = alloc(20)
      mem.set([0x26,1,0,0,0,0,0,0,192,0,0,0,0,0,0,70],iid)
      return callback(get(get(arg(0))),0x2030c,[arg(0),iid,iid+16])
    }
    case 'host!runnable':
      if (x.retval()>=0) throw Error('IRunnableObject::Run required')
      return x.reply((x.retval()>>>0)===0x80004002?0:x.retval(),1)
    case 'oleaut32.dll!LoadTypeLib': {
      put(arg(1),0)
      let path = ''
      for (let p=arg(0);view.getUint16(p,true);p+=2)
        path += String.fromCharCode(view.getUint16(p,true))
      const f = await files.open(path)
      const data = await f.read(await f.size())
      if (data.length<84 || new TextDecoder().decode(data.slice(0,4))!=='MSFT')
        return x.reply(0x80029c4a,2)
      const p = alloc(32)
      put(p,p+4)
      for (const [i,method] of ['QueryInterface','AddRef','Release','GetTypeInfoCount'].entries()) {
        const slot = 0x20400+i*4
        imports[slot]='ITypeLib!'+method
        put(p+4+i*4,slot)
      }
      libraries.set(p,{data,refs:1})
      put(arg(1),p)
      return x.reply(0,2)
    }
    case 'ITypeLib!GetTypeInfoCount':
      return x.reply(new DataView(libraries.get(arg(0)).data.buffer).getUint32(32,true),1)
    case 'ITypeLib!AddRef': return x.reply(++libraries.get(arg(0)).refs,1)
    case 'ITypeLib!Release': {
      const refs = --libraries.get(arg(0)).refs
      if (!refs) libraries.delete(arg(0))
      return x.reply(refs,1)
    }
    case 'ole32.dll!CoRegisterClassObject': {
      const cookie = alloc(16)
      const p = arg(1)
      classes.set(cookie,{clsid:guid(mem,arg(0)),p,context:arg(2),flags:arg(3)})
      put(arg(4),cookie)
      return callback(get(get(p)+4),0x20310,[p])
    }
    case 'host!registerClass': return x.reply(0,5)
    case 'oleaut32.dll!RegisterActiveObject': {
      if (arg(2)!==1) throw Error('strong object registration')
      const cookie = alloc(16)
      classes.set(cookie,{p:arg(0),clsid:guid(mem,arg(1)),weak:true})
      put(arg(3),cookie)
      return x.reply(0,4)
    }
    case 'oleaut32.dll!RevokeActiveObject':
      return x.reply(classes.delete(arg(0))?0:0x80070057,2)
    case 'kernel32.dll!SetFilePointer': {
      const file = handles.get(arg(0))
      const origin=arg(3)
      const start=origin===0?0:origin===1?file.tell():origin===2?await file.size():NaN
      const distance = arg(2) ? (get(arg(2))|0)*4294967296+arg(1) : arg(1)|0
      const pos = start+distance
      if (!Number.isSafeInteger(pos) || pos<0) { t.error=131; return x.reply(-1,4) }
      if (arg(2)) put(arg(2),Math.floor(pos/4294967296))
      file.seek(pos)
      t.error = 0
      return x.reply(pos,4)
    }
    case 'user32.dll!GetSystemMetrics': {
      // SM_CXDRAG / SM_CYDRAG are measured in guest pixels, before canvas scaling.
      const metrics={0:session.display?.w??1024,1:session.display?.h??768,11:32,12:32,13:32,14:32,19:1,23:0,43:3,67:0,68:4,69:4,75:1,80:1}
      if (!Object.hasOwn(metrics,arg(0))) throw Error('metric '+arg(0))
      if(session.timings && (arg(0)===68||arg(0)===69))
        session.timings.dragMetrics=(session.timings.dragMetrics??0)+1
      return x.reply(metrics[arg(0)],1)
    }
    case 'comctl32.dll!DllGetVersion':
      if (get(arg(0))!==20) return x.reply(0x80070057,1)
      for (const [i,v] of [5,80,2614,1].entries()) put(arg(0)+4*(i+1),v)
      return x.reply(0,1)
    case 'imm32.dll!ImmGetContext': return x.reply(0,1) // No IME on the US keyboard
    case 'imm32.dll!ImmReleaseContext': return x.reply(0,2)
    case 'imm32.dll!ImmAssociateContext': return x.reply(0,2)
    case 'ddraw.dll!DirectDrawCreate': return dd.create()
    case 'kernel32.dll!GlobalMemoryStatus': {
      const free=highLimit-Math.max(next,0x8000000)+Math.max(0,lowLimit-next)
      const mb=1<<20
      const stats=[32,Math.floor(100*next/mem.length),mem.length,free+64*mb,
        mem.length,free+64*mb,mem.length,free+64*mb]
      stats.forEach((v,i)=>put(arg(0)+4*i,v))
      return x.reply(0,1)
    }
    case 'dsound.dll!#1': return ds.create()
    case 'kernel32.dll!FindFirstFileA':
    case 'kernel32.dll!FindNextFileA': {
      const first=name.endsWith('FirstFileA')
      const h=first?alloc(16):arg(0)
      const names=first?await files.find(str(arg(0))):searches.get(h)
      if (!names?.length) { t.error=first?2:names?18:6;return x.reply(first?-1:0,2) }
      const path=names.shift(), p=arg(1)
      const size=await (await files.open(path)).size()
      const leaf=path.slice(path.lastIndexOf('/')+1)
      const bytes=new TextEncoder().encode(leaf)
      if (bytes.length>=260) throw Error('filename too long')
      mem.fill(0,p,p+320)
      put(p,32); put(p+28,Math.floor(size/4294967296));put(p+32,size)
      mem.set(bytes,p+44)
      if (first) searches.set(h,names)
      return x.reply(first?h:1,2)
    }
    case 'kernel32.dll!FindClose': return x.reply(Number(searches.delete(arg(0))),1)
    default:
      if (name.startsWith('binkw32.dll!_Bink')) return movie(name.slice('binkw32.dll!_Bink'.length))
      if (name.startsWith('DS!')) return ds.device(+name.slice(3))
      if (name.startsWith('DSB!')) return ds.buffer(+name.slice(4),t)
      if (name.startsWith('DDC!')) return dd.clipper(+name.slice(4))
      if (name.startsWith('DD!')) return dd.device(+name.slice(3))
      if (name.startsWith('DDS!')) return dd.surface(+name.slice(4))
      if (name.startsWith('user32.dll!')) return ui.invoke(name.slice(11))
      if (name.startsWith('gdi32.dll!'))return gdi(name.slice(10),{x,arg,state:dcState})
      if (/^(ole32\.dll!(Stg|OleSaveToStream|OleLoadFromStream)|I(Storage|PropertySetStorage|PropertyStorage|Stream)!|host!storage)/.test(name))
        return storage(name,{x,mem,view,imports,files,state:storageState,arg,alloc,get,put})
      if (name.startsWith('host!')) return pool.dispatch(name)
      if (name.startsWith('kernel32.dll!')) return pool.dispatch(name.slice(13))
      throw Error('unresolved '+name)
    }
  }
  async function dispatch(name) {
    while (session.foreground) await session.foreground
    if(localPlayer && get(0xa8da84)===1) {
      const player=get(get(0xa8da78))
      if(!player || get(player+0x4b)!==localPlayer.country || get(player+0x53)!==localPlayer.color)
        throw Error('Unexpected player registration')
      put(0xa8b39c,localPlayer.position)
      put(0xa8b3a4,localPlayer.team)
      put(player+0x5b,localPlayer.position)
      put(player+0x63,localPlayer.team)
      localPlayer=null
    }
    if(!immediate(name))await invoke(name)
    await pool.schedule(name==='host!slice')
  }
  function immediate(name) {
    // These synchronous imports dominate surface polling. Keep the same
    // validation, stdcall reply and thread quantum without nested promises.
    if (name==='DDS!24') {
      if (!dd.surfaces.has(arg(0))) throw Error('invalid IDirectDrawSurface')
      x.reply(0,1)
    } else if (name==='kernel32.dll!QueryPerformanceCounter') {
      view.setBigUint64(arg(0),BigInt(Math.floor(now()*1000)),true)
      x.reply(1,1)
    } else if (name==='kernel32.dll!InterlockedIncrement' || name==='kernel32.dll!InterlockedDecrement') {
      const address=arg(0)
      put(address,get(address)+(name.endsWith('Increment')?1:-1))
      x.reply(get(address),1)
    } else if (name==='kernel32.dll!EnterCriticalSection' || name==='kernel32.dll!LeaveCriticalSection' ||
               name==='kernel32.dll!TlsGetValue') {
      pool.dispatch(name.slice(13))
    } else if(name==='kernel32.dll!GetLastError') {
      x.reply(pool.current.error,0)
    } else if(name==='kernel32.dll!SetLastError') {
      pool.current.error=arg(0)
      x.reply(0,1)
    } else return false
    return true
  }
  // The Yuri and MO main loops can consume synchronous imports without creating a
  // microtask per lock. A contended lock always goes through the scheduler.
  function invokeFast(name) {
    if(session.foreground || localPlayer)return dispatch(name)
    if(name==='host!slice')return pool.slice()
    if((name==='DDS!25'||name==='DDS!32') && dd.offscreenLock(name==='DDS!25'?25:32))return pool.schedule()
    // Keep the original live clocks and input state. A wait installs a
    // poll on the thread, so schedule still rotates even before tick 32.
    switch(name){
    case 'user32.dll!SetRect':
    case 'user32.dll!GetAsyncKeyState':
      ui.invoke(name.slice(11))
      break
    case 'winmm.dll!timeGetTime':
    case 'kernel32.dll!GetTickCount':
      x.reply(Math.floor(now()),0)
      break
    case 'DSB!4': case 'DSB!9':
      ds.buffer(name==='DSB!4'?4:9,pool.current)
      break
    case 'kernel32.dll!WaitForSingleObject':
    case 'kernel32.dll!ReleaseMutex':
      pool.dispatch(name.slice(13))
      break
    default:
      if(!immediate(name))return dispatch(name)
    }
    return pool.schedule()
  }
  // Leave the 32nd import to the ordinary path so the scheduler can
  // rotate threads. A slice or a blocking import can end a batch early.
  function runBatch(time) {
    const t=pool.current
    if(session.foreground || localPlayer || t.poll || t.exit!==undefined || t.ticks>=31)return x.run(time)
    const pc=x.runBatch(time,31-t.ticks)
    t.ticks+=x.batchCount()
    return pc
  }
  return {runBatch,invokeFast,pool,ui,dd,mappings,str,put,alloc,arg,get,mem,invoke(name) {
    // Slices have no guest reply. Keep the normal path for focus and player registration.
    if (name==='host!slice' && !session.foreground && !localPlayer) return pool.schedule(true)
    return dispatch(name)
  }}
}

// Only on heap exhaustion. Preserve normal allocation order and never
// coalesce across live allocations, virtual reservations or guest stacks.
export function reuseHeap(free,size,alignment=16) {
  function take() {
    let best=Infinity
    for(const [length,addresses] of free)
      if(addresses.length && length>=size && length<best &&
         (alignment===16 || addresses.some(p=>aligned(p)+size<=p+length)))best=length
    if(best===Infinity)return 0
    const addresses=free.get(best)
    const address=alignment===16?addresses.pop():
      addresses.splice(addresses.findIndex(p=>aligned(p)+size<=p+best),1)[0]
    const start=aligned(address)
    add(address,start-address)
    add(start+size,address+best-start-size)
    return start
  }
  function aligned(p){return Math.ceil(p/alignment)*alignment}
  function add(address,length) {
    if(!length)return
    if(!free.has(length))free.set(length,[])
    free.get(length).push(address)
  }
  const fit=take()
  if(fit)return fit
  const spans=[]
  for(const [length,addresses] of free)
    for(const address of addresses)spans.push({address,length})
  spans.sort((a,b)=>a.address-b.address)
  free.clear()
  for(let i=0;i<spans.length;i++){
    let {address,length}=spans[i]
    while(spans[i+1]?.address===address+length)length+=spans[++i].length
    add(address,length)
  }
  return take()
}
