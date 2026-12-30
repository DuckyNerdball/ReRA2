// Guest CPUs share memory. Only switch between translated blocks or at imports.
const state = (slot,id) => ({slot,id,tls:[],error:0,oleDepth:0,factories:[],ticks:0})
export function scheduler(x,{arg,get,put,mem,alloc,mutexes,session,str}) {
  const main = state(0,1)
  const threads = [main]
  const handles = new Map()
  const slots = new Set()
  const stacks=[]
  const events = new Map()
  const tls = new Set()
  let current = main, serial = 1, bottom = mem.length
  const now = session.now ?? (()=>performance.now())
  const delay = session.delay ?? (ms=>new Promise(resolve=>setTimeout(resolve,ms)))
  const reply = (value,n)=>x.reply(value,n)
  function fail(code,n,value=0) {
    current.error = code
    return reply(value,n)
  }
  function lookup(h) {
    return h===0xfffffffe ? current : handles.get(h) ?? events.get(h) ?? mutexes.get(h)
  }
  function ready(obj,t) {
    if ('slot' in obj) return obj.exit!==undefined
    if ('signaled' in obj) return obj.signaled
    return !obj.owner || obj.owner===t
  }
  function acquire(obj,t) {
    if ('signaled' in obj) {
      if (!obj.manual) obj.signaled=false
    } else if ('depth' in obj) {
      obj.owner=t
      obj.depth++
    }
  }
  function wait(objects,all,ms,n) {
    if (objects.some(o=>!o)) return fail(6,n,-1)
    const until = ms===0xffffffff ? Infinity : now()+ms
    const t=current
    t.until=until
    t.poll=()=>{
      const index = objects.length===1 ? (ready(objects[0],t)?0:-1)
        : all ? (objects.every(o=>ready(o,t))?0:-1) : objects.findIndex(o=>ready(o,t))
      if (index<0 && (until===Infinity || now()<until)) return false
      if (index>=0) {
        if (all && objects.length>1) for (const o of objects) acquire(o,t)
        else acquire(objects[index],t)
      }
      t.poll.result=index<0?258:index
      return true
    }
    t.poll.objects=objects
    t.poll.words=n
  }
  function schedule(force=false) {
    if (!force && !current.poll && current.exit===undefined && ++current.ticks<32) return
    return rotate()
  }
  function waitUntil(until) {
    current.until=until
    current.poll=()=>now()>=until
  }
  // Unlike Sleep, leave the import pending on the original guest stack.
  function hold(until) {
    waitUntil(until)
    return rotate()
  }
  // Poll shared locks, timers and handles before switching the Wasm CPU.
  // Only a successful wait needs its thread's guest stack for the reply.
  function selectReady(at,keepCurrent=false) {
    let deadline=Infinity
    for (let i=1;i<=threads.length;i++) {
      const t=threads[(at+i)%threads.length]
      if (t.exit!==undefined || t.suspended) continue
      if (t.poll && !t.poll()) {
        deadline=Math.min(deadline,t.until)
        continue
      }
      if (!keepCurrent || t!==current) x.selectThread(t.slot)
      if (t.poll?.objects) reply(t.poll.result,t.poll.words)
      t.poll=null
      t.ticks=0
      current=t
      return
    }
    return deadline
  }
  // A completed compute slice has no pending import. If every other
  // thread is blocked the same CPU wins, with no promise or re-selection.
  function slice() {
    if(current.poll || current.exit!==undefined || current.suspended)return rotate()
    const previous=current
    selectReady(threads.indexOf(current),true)
    if(previous!==current)return Promise.resolve()
  }
  async function rotate() {
    const at=threads.indexOf(current)
    for (;;) {
      const deadline=selectReady(at)
      if (deadline===undefined) return
      if (session.idle && await session.idle(threads,deadline)) continue
      if (!Number.isFinite(deadline)) throw Error('guest threads deadlocked or finished')
      await delay(Math.max(0,Math.ceil(deadline-now())))
    }
  }
  function finish(code) {
    current.exit=code>>>0
    slots.delete(current.slot)
    if (current.stack) stacks.push(current.stack)
    for (const m of mutexes.values()) if (m.owner===current) {
      m.owner=null
      m.depth=0
    }
  }
  function lock(p,enter) {
    const n=get(p+8)
    if (n && get(p+12)!==current.id) {
      if (!enter) throw Error('lock owner mismatch')
      current.until=Infinity
      current.poll=()=>!get(p+8) // retry EnterCriticalSection on the original stack
      return
    }
    if (!n && !enter) throw Error('unbalanced lock')
    const depth=n+(enter?1:-1)
    put(p+4,depth-1)
    put(p+8,depth)
    put(p+12,depth?current.id:0)
    reply(0,1)
  }
  function dispatch(name) {
    switch (name) {
    case 'host!slice': return
    case 'host!threadReturn': return finish(x.retval())
    case 'CreateThread': {
      let slot=1
      while (slots.has(slot)) slot++
      const size=Math.max(1<<20,Math.ceil(arg(1)/65536)*65536)
      const reuse=stacks.findIndex(s=>s.size>=size)
      if (slot>=32 || reuse<0 && bottom-size<(mem.length>0x4000000?mem.length-(32<<20):0x3100000)) return fail(8,6)
      if (arg(4)&~4) throw Error('unsupported thread flags')
      const h=alloc(16)
      if (!h) return fail(8,6)
      const t=state(slot,++serial)
      t.suspended=Boolean(arg(4)&4)
      mem.fill(0,0x10000+slot*4096,0x10000+(slot+1)*4096)
      if (reuse<0) {
        t.stack={top:bottom,size}
        bottom-=size
      } else {
        t.stack=stacks.splice(reuse,1)[0]
        mem.fill(0,t.stack.top-t.stack.size,t.stack.top)
      }
      x.spawnThread(slot,t.id,arg(2),arg(3),t.stack.top-t.stack.size,t.stack.top)
      slots.add(slot)
      threads.push(t)
      handles.set(h,t)
      if (arg(5)) put(arg(5),t.id)
      current.ticks=32
      return reply(h,6)
    }
    case 'GetCurrentThreadId': return reply(current.id,0)
    case 'GetCurrentThread': return reply(-2,0)
    case 'ExitThread': return finish(arg(0))
    case 'GetExitCodeThread': {
      const t=lookup(arg(0))
      if (!t || !('slot' in t)) return fail(6,2)
      put(arg(1),t.exit??259)
      return reply(1,2)
    }
    case 'SetThreadPriority': {
      const t=lookup(arg(0))
      if (!t || !('slot' in t)) return fail(6,2)
      t.priority=arg(1)|0
      return reply(1,2)
    }
    case 'ResumeThread': {
      const t=handles.get(arg(0))
      if (!t) return fail(6,1,-1)
      const old=t.suspended
      t.suspended=false
      return reply(Number(old),1)
    }
    case 'Sleep': {
      waitUntil(now()+arg(0))
      return reply(0,1)
    }
    case 'WaitForSingleObject': return wait([lookup(arg(0))],false,arg(1),2)
    case 'WaitForMultipleObjects':
      if (!arg(0)||arg(0)>64) return fail(87,4,-1)
      return wait(Array.from({length:arg(0)},(_,i)=>lookup(get(arg(1)+4*i))),arg(2),arg(3),4)
    case 'ReleaseMutex': {
      const m=mutexes.get(arg(0))
      if (!m || m.owner!==current) return fail(288,1)
      if (!--m.depth) m.owner=null
      return reply(1,1)
    }
    case 'CreateEventA':
    case 'OpenEventA': {
      const create=name==='CreateEventA', n=create?4:3
      const label=arg(n-1)?str(arg(n-1)):null
      let event=label && session.named.get(label)
      if (event && !('signaled' in event)) return fail(6,n)
      if (!event && !create) return fail(2,n)
      current.error=event?183:0
      event ??= {label,manual:!!arg(1),signaled:!!arg(2),refs:0}
      event.refs++
      if (label) session.named.set(label,event)
      const h=alloc(16)
      events.set(h,event)
      return reply(h,n)
    }
    case 'SetEvent':
    case 'ResetEvent': {
      const event=events.get(arg(0))
      if (!event) return fail(6,1)
      event.signaled=name==='SetEvent'
      return reply(1,1)
    }
    case 'InitializeCriticalSection':
    case 'DeleteCriticalSection':
      mem.fill(0,arg(0),arg(0)+24)
      put(arg(0)+4,-1)
      return reply(0,1)
    case 'EnterCriticalSection': return lock(arg(0),true)
    case 'LeaveCriticalSection': return lock(arg(0),false)
    case 'TlsAlloc': {
      let i=0
      while(tls.has(i)) i++
      tls.add(i)
      return reply(i,0)
    }
    case 'TlsFree':
      if (!tls.delete(arg(0))) return fail(87,1)
      for (const t of threads) delete t.tls[arg(0)]
      return reply(1,1)
    case 'TlsSetValue':
      if (!tls.has(arg(0))) return fail(87,2)
      current.tls[arg(0)]=arg(1)
      return reply(1,2)
    case 'TlsGetValue':
      if (!tls.has(arg(0))) return fail(87,1)
      current.error=0
      return reply(current.tls[arg(0)]??0,1)
    default: throw Error('unresolved kernel32.dll!'+name)
    }
  }
  function close(h) {
    if (handles.delete(h)) return true
    const event=events.get(h)
    if (!event) return false
    if (!--event.refs && event.label) session.named.delete(event.label)
    return events.delete(h)
  }
  return {dispatch,schedule,slice,hold,close,handles,lookup,get current(){return current},threads}
}

// A child can only signal an event or mutex shared by object identity.
// Keep polling on any signal for timed waits and non-object predicates.
export function launcherWait(threads,deadline){
  if (deadline!==Infinity) return null
  const objects=new Set()
  for (const t of threads) {
    if (t.exit!==undefined || t.suspended) continue
    if (!t.poll?.objects) return null
    for (const obj of t.poll.objects) objects.add(obj)
  }
  return objects
}


// Retail RA2 starts the frame timer before drawing, then waits after
// incrementing the simulation counter. Move spare time to just before the
// main blit so the next expensive step doesn't inherit the previous wait.
// Keep the guest timer and its final Sleep checks authoritative.
export function ra2FrameWait(host,x,session) {
  let paints=-1
  return name=>{
    if (host.pool.current.slot!==0) return
    if (name==='winmm.dll!timeGetTime') {
      const sp=x.stack(), pc=host.get(sp)
      if (pc===0x69a436 && host.get(sp+4)===0x53fff3) paints=0
      if (pc===0x540616) paints=-1
      return
    }
    if (paints<0 || (name!=='DDS!32' && name!=='DDS!5' && name!=='DDS!7') ||
        !host.dd.isPrimary(host.arg(0)) || ++paints!==2) return
    paints=-1 // Never stall the same import twice when this thread resumes.
    if (host.get(0xa3d298)!==0 || host.get(0xa40b18)!==2 || host.get(0x839998)!==2 ||
        !session.inBattle() || session.dialogOpen || document.hidden) return
    // Speed 4 uses two 16 ms units. Leave 4 ms for the blit and frame tail.
    const until=(host.get(0x839990)+2)*16-4
    const remaining=until-session.now()
    if (remaining>0 && remaining<=32) return until
  }
}
