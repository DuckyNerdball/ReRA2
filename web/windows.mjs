import {formatANSI} from './ansi.mjs'
import {resource,template} from './dialog.mjs'
// One desktop per guest. The real window procedure runs in the caller's CPU.
export function desktop({x,base,view,mem,put,get,arg,str,alloc,imports,pool,session}) {
  const classes=new Map(), windows=new Map(), icons=new Map(), queue=[]
  const callbacks=new Set(), timers=new Map()
  const now=()=>session.now?.()??performance.now()
  let nextTimer=1, capture=0
  let focus=0, active=0, cursor=0, show=0
  const current=()=>pool.current
  const name=p=>p>65535?str(p).toLowerCase():p
  function rect(p,left,top,right,bottom) {
    for (const [i,v] of [left,top,right,bottom].entries()) put(p+4*i,v)
  }
  function send(fn,args,done) {
    const t=current()
    ;(t.messages??=[]).push(done)
    imports[0x20700]='user32.dll!ReturnFromProc'
    callbacks.add(fn)
    x.enterGuest(fn,args.length+1)
    put(x.stack(),0x20700)
    args.forEach((v,i)=>put(x.stack()+4+i*4,v))
  }
  function post(hwnd,msg,w=0,l=0) {
    queue.push([hwnd,msg,w,l,session.now?.()??performance.now(),0,0])
  }
  function invalidate(w) {
    if (w?.visible && !w.dirty) { w.dirty=true;post(w.hwnd,15) }
  }
  function child(parent,id) {
    return windows.get(parent)?.children?.find(w=>w.id===id)
  }
  function destroy(w) {
    for (const c of w.children??[]) windows.delete(c.hwnd)
    windows.delete(w.hwnd)
    if(w.items)session.dialogChanged?.()
    for (const [key,t] of timers) if (!windows.has(t.hwnd) && t.hwnd) timers.delete(key)
    if (active===w.hwnd) active=w.parent
    if (!windows.has(focus)) focus=active
  }
  const builtinProc=0x20704, dialogProc=0x20708
  imports[dialogProc]='user32.dll!DialogProc'
  imports[builtinProc]='user32.dll!BuiltinProc'
  function writeText(text,p,size) {
    if ((size|0)<=0) return 0
    const n=Math.min(size-1,typeof text==='string'?text.length:0)
    for (let i=0;i<n;i++) mem[p+i]=text.charCodeAt(i)
    mem[p+n]=0
    return n
  }
  function dispatch(w,msg,wp,lp,done,proc=w?.proc) {
    if (!w) return done(0)
    if (session.trace && (msg===0xf5 || msg===0x111 || msg===0x201 || msg===0x202)) console.log('control',w.id,msg,wp,proc)
    if (msg===0x111) session.onCommand?.(w,wp&0xffff,wp>>>16)
    if (proc===dialogProc) proc=w[4]
    if (proc && proc!==builtinProc) return send(proc,[w.hwnd,msg,wp,lp],done)
    if (msg===13) return done(writeText(w.title,lp,wp))
    if (msg===14) return done(w.title?.length??0)
    if (w.key==='msctls_trackbar32') {
      const t=w.track??={min:0,max:100,pos:0}
      switch(msg) {
      case 0x400: return done(t.pos)
      case 0x401: return done(t.min)
      case 0x402: return done(t.max)
      case 0x405: t.pos=lp|0;break
      case 0x406: t.min=lp<<16>>16;t.max=lp>>16;break
      case 0x407: t.min=lp|0;break
      case 0x408: t.max=lp|0;break
      default: return done(0)
      }
      t.pos=Math.max(t.min,Math.min(t.max,t.pos))
      return done(0)
    }
    const list=w.key===131 || w.key==='listbox', combo=w.key===133 || w.key==='combobox'
    if (list || combo) {
      const items=w.options??=[]
      switch(msg) {
      case 0x18e: return done(w.topIndex??0) // LB_GETTOPINDEX
      case 0x197: // LB_SETTOPINDEX
        if (wp>=items.length) return done(-1)
        w.topIndex=wp
        invalidate(w)
        return done(0)
      case 0x201: { // WM_LBUTTONDOWN, single-selection list
        if (!list || w.style&0x8000000) return done(0)
        const x=lp<<16>>16
        let y=lp>>16
        if (x<0 || y<0 || x>=w.w || y>=w.h) return done(0)
        focus=w.hwnd
        for (let i=w.topIndex??0;i<items.length;i++) {
          y-=items[i].height??w.itemHeight??13
          if (y>=0) continue
          if (w.selected===i) break
          w.selected=i
          invalidate(w)
          if (w.style&1) return dispatch(windows.get(w.parent),0x111,0x10000|w.id,w.hwnd,done)
          break
        }
        return done(0)
      }
      case 0x1a0: // LB_SETITEMHEIGHT, owner-draw variable lists use individual heights
        if (!lp || lp>255) return done(-1)
        if (w.style&0x20) {
          if (!items[wp]) return done(-1)
          items[wp].height=lp
        } else w.itemHeight=lp
        return done(0)
      case 0x1a1: // LB_GETITEMHEIGHT
        if ((w.style&0x20) && !items[wp]) return done(-1)
        return done(items[wp]?.height??w.itemHeight??13)
      case 0x180:case 0x143: return done(items.push({text:lp?str(lp):'',data:lp})-1)
      case 0x182:case 0x144:
        if (wp>=items.length) return done(-1)
        items.splice(wp,1)
        return done(items.length)
      case 0x184:case 0x14b: items.length=0;w.selected=-1;w.topIndex=0;return done(0)
      case 0x186:case 0x14e: return done(w.selected=wp<items.length?wp:-1)
      case 0x188:case 0x147: return done(w.selected??-1)
      case 0x189:case 0x148: return done(items[wp]?writeText(items[wp].text,lp,65536):-1)
      case 0x18a:case 0x149: return done(items[wp]?.text.length??-1)
      case 0x18b:case 0x146: return done(items.length)
      case 0x199:case 0x150: return done(items[wp]?.data??-1)
      case 0x19a:case 0x151:
        if (!items[wp]) return done(-1)
        items[wp].data=lp
        return done(0)
      }
    }
    if (msg===12) { w.title=str(lp);return done(1) }
    if (msg===0xf1) w.checked=wp
    if (msg===0xf0) return done(w.checked??0)
    if ((w.key===128 || w.key==='button') && !(w.style&0x8000000)) {
      if (msg===0x201) {
        focus=capture=w.hwnd
        return done(0)
      }
      if (msg===0x202 && capture===w.hwnd) {
        capture=0
        const x=lp<<16>>16,y=lp>>16
        if (x>=0 && y>=0 && x<w.w && y<w.h) msg=0xf5
      }
    }
    if (msg===0xf5 && !(w.style&0x8000000))
      return dispatch(windows.get(w.parent),0x111,w.id,w.hwnd,done)
    return done(0)
  }
  function dialog(api) {
    const modal=api.startsWith('DialogBox'), indirect=api.includes('Indirect')
    const instance=arg(0)||base, id=arg(1)
    const p=indirect?id:resource(view,instance,5,id)
    if (!p) return x.reply(modal?-1:0,5)
    const box=template(view,p), hwnd=alloc(16)
    const resourceId=indirect?[107,226,256,258,259,264,268,148,181,182,183,184,206,240,288,289,692,693,3003].find(n=>resource(view,instance,5,n)===p):id
    box.resourceId=resourceId
    if (session.trace) console.log(api,id,arg(3).toString(16),box.items.length)
    Object.assign(box,{hwnd,instance,parent:arg(2),proc:dialogProc,4:arg(3),visible:true,children:box.items})
    windows.set(hwnd,box)
    for (const w of [box,...box.items]) {
      // MS Sans Serif, 8pt at 96 dpi.
      for (const k of ['x','w']) w[k]=Math.round(w[k]*6/4)
      for (const k of ['y','h']) w[k]=Math.round(w[k]*13/8)
      if (w===box) continue
      Object.assign(w,{hwnd:alloc(16),proc:builtinProc,parent:hwnd,instance,visible:!!(w.style&0x10000000)})
      windows.set(w.hwnd,w)
    }
    if (modal) active=hwnd
    const first=box.items.find(w=>w.visible && w.style&0x10000)?.hwnd??0
    function pump() {
      if (!modal) return x.reply(hwnd,5)
      if (box.result!==undefined) { destroy(box);return x.reply(box.result,5) }
      const index=queue.findIndex(([h])=>h===hwnd || windows.get(h)?.parent===hwnd)
      if (index<0) throw Error('unresolved modal input '+id)
      const [target,msg,wp,lp]=queue.splice(index,1)[0]
      dispatch(windows.get(target),msg,wp,lp,pump)
    }
    send(box[4],[hwnd,0x110,first,arg(4)],ok=>{
      if (ok) focus=first
      if (resourceId) session.event?.('dialog:'+resourceId)
      invalidate(box)
      for (const w of box.items) invalidate(w)
      session.dialogChanged?.()
      session.onDialog?.(box,post)
      pump()
    })
  }
  function invoke(api) {
    const h=arg(0), win=windows.get(h), reply=(v,n)=>x.reply(v,n)
    switch(api) {
    case 'wsprintfA': return reply(formatANSI(mem,arg),0)
    case 'DialogBoxParamA':
    case 'DialogBoxIndirectParamA':
    case 'CreateDialogParamA':
    case 'CreateDialogIndirectParamA': return dialog(api)
    case 'EndDialog':
      if (win) win.result=arg(1)
      return reply(Number(!!win),2)
    case 'DestroyWindow':
      // The save/load dialogs and their progress and confirmation windows
      // unwind the parent input hook on WM_DESTROY, while children exist.
      if(win && [183,206,240,288,289,692,693].includes(win.resourceId)){
        if(win.destroying)return reply(0,1)
        win.destroying=true
        return dispatch(win,2,0,0,()=>{destroy(win);reply(1,1)})
      }
      if (win) destroy(win)
      return reply(Number(!!win),1)
    case 'GetDlgItem': return reply(child(h,arg(1))?.hwnd??0,2)
    case 'EnumChildWindows': {
      const fn=arg(1), param=arg(2), items=[...(win?.children??[])]
      function next(ok) {
        if (!ok || !items.length) return reply(ok,3)
        send(fn,[items.shift().hwnd,param],next)
      }
      return next(1)
    }
    case 'GetTopWindow': return reply(win?.children?.[0]?.hwnd??0,1)
    case 'GetWindowTextA':
    case 'GetClassNameA': {
      if (!win || (arg(2)|0)<=0) return reply(0,3)
      const builtin=['Button','Edit','Static','ListBox','ScrollBar','ComboBox']
      const text=api==='GetWindowTextA'?win.title:builtin[win.key-128]??(win.key||'#32770')
      return reply(writeText(text,arg(1),arg(2)),3)
    }
    case 'SetWindowPos': {
      if (!win) return reply(0,7)
      const f=arg(6)
      if (!(f&2)) { win.x=arg(2)|0;win.y=arg(3)|0 }
      if (!(f&1)) { win.w=arg(4);win.h=arg(5) }
      if (f&64) win.visible=true
      if (f&128) win.visible=false
      if (!(f&8)) invalidate(win)
      return reply(1,7)
    }
    case 'IsDlgButtonChecked': return reply(child(h,arg(1))?.checked??0,2)
    case 'CheckDlgButton': {
      const c=child(h,arg(1))
      if (c) c.checked=arg(2)
      return reply(Number(!!c),3)
    }
    case 'GetDlgCtrlID': return reply(win?.id??0,1)
    case 'SendMessageA': return dispatch(win,arg(1),arg(2),arg(3),v=>reply(v,4))
    case 'SetDlgItemTextA': return dispatch(child(h,arg(1)),12,0,arg(2),v=>reply(v,3))
    case 'SendDlgItemMessageA': return dispatch(child(h,arg(1)),arg(2),arg(3),arg(4),v=>reply(v,5))
    case 'EnableWindow': {
      const disabled=!!(win?.style&0x8000000)
      if (win) win.style=arg(1)?win.style&~0x8000000:win.style|0x8000000
      return reply(Number(disabled),2)
    }
    case 'MessageBoxIndirectA': throw Error('unresolved message '+str(get(h+16))+' '+str(get(h+12)))
    case 'ReturnFromProc': return current().messages.pop()(x.retval())
    case 'LoadIconA':
    case 'LoadCursorA': {
      const id=[api,h,name(arg(1))].join('/')
      if (!icons.has(id)) icons.set(id,alloc(16))
      return reply(icons.get(id),2)
    }
    case 'RegisterClassA': {
      const key=name(get(h+36))
      if (classes.has(key)) {current().error=1410;return reply(0,1)}
      const atom=0xc000+classes.size
      classes.set(key,{atom,proc:get(h+4)})
      return reply(atom,1)
    }
    case 'CreateWindowExA': {
      const key=name(arg(1))
      const c=classes.get(key)??[...classes.values()].find(c=>c.atom===key)
      const standard=['button','edit','static','listbox','scrollbar','combobox'].includes(key)
      if (!c && !standard) throw Error('unresolved window class '+key)
      const hwnd=alloc(16), info=alloc(48)
      const record={...c,hwnd,key,title:arg(2)?str(arg(2)):'',style:arg(3),
        x:arg(4)|0,y:arg(5)|0,w:arg(6),h:arg(7),parent:arg(8),menu:arg(9),visible:false}
      windows.set(hwnd,record)
      if (!c) {
        record.proc=builtinProc
        record.id=record.menu
        record.visible=!!(record.style&0x10000000)
        const parent=windows.get(record.parent)
        if (parent) (parent.children??=[]).push(record)
        return reply(hwnd,12)
      }
      ;[11,10,9,8,7,6,5,4,3,2,1,0].forEach((j,i)=>put(info+4*i,arg(j)))
      const fail=()=>{windows.delete(hwnd);reply(0,12)}
      return send(c.proc,[hwnd,0x81,0,info],ok=>{
        if (!ok) return fail()
        send(c.proc,[hwnd,1,0,info],status=>{
          if (status===-1) return fail()
          session.event?.('window')
          reply(hwnd,12)
        })
      })
    }
    case 'DefWindowProcA': return reply(Number(arg(1)===0x81),4)
    case 'DialogProc': return dispatch(win,arg(1),arg(2),arg(3),v=>reply(v,4),dialogProc)
    case 'BuiltinProc': return dispatch(win,arg(1),arg(2),arg(3),v=>reply(v,4),builtinProc)
    case 'CallWindowProcA': return dispatch(windows.get(arg(1)),arg(2),arg(3),arg(4),v=>reply(v,5),h)
    case 'IntersectRect': {
      const x=[0,4,8,12].map(i=>(i<8?Math.max:Math.min)(get(arg(1)+i)|0,get(arg(2)+i)|0))
      const valid=x[0]<x[2] && x[1]<x[3]
      rect(h,...(valid?x:[0,0,0,0]))
      return reply(Number(valid),3)
    }
    case 'ChildWindowFromPoint':
    case 'ChildWindowFromPointEx':
    case 'WindowFromPoint': {
      const screen=api==='WindowFromPoint', ex=api.endsWith('Ex')
      const parent=screen?windows.get(active):win, flags=ex?arg(3):screen?3:0
      const px=(arg(screen?0:1)|0)-(screen?parent?.x:0)
      const py=(arg(screen?1:2)|0)-(screen?parent?.y:0)
      const w=parent?.children?.find(c=>px>=c.x && px<c.x+c.w && py>=c.y && py<c.y+c.h &&
        !(flags&1 && !c.visible) && !(flags&2 && c.style&0x8000000) && !(flags&4 && c.exstyle&32))
      const inside=px>=0 && py>=0 && px<parent?.w && py<parent?.h
      return reply(w?.hwnd??(inside?parent.hwnd:0),screen?2:ex?4:3)
    }
    case 'BeginPaint': {
      if (!win) return reply(0,2)
      const p=arg(1)
      mem.fill(0,p,p+64)
      put(p,h)
      rect(p+8,0,0,win.w,win.h)
      win.dirty=false
      return reply(h,2)
    }
    case 'EndPaint':
    case 'ReleaseDC': return reply(1,2)
    case 'GetDC': return reply(h||active,1)
    case 'RedrawWindow':
      if (win && arg(3)&1 && !win.dirty) {win.dirty=true;post(h,15)}
      return reply(Number(!!win),4)
    case 'SetRect': rect(h,arg(1),arg(2),arg(3),arg(4)); return reply(1,5)
    case 'GetMenu': return reply(win?.menu??0,1)
    case 'GetWindow': {
      if (!win) return reply(0,2)
      const siblings=win.style&0x40000000?windows.get(win.parent)?.children??[]:
        [...windows.values()].filter(w=>!(w.style&0x40000000) && w.visible).reverse()
      const index=siblings.indexOf(win)
      switch(arg(1)) {
      case 0: return reply(siblings[0]?.hwnd??0,2)
      case 1: return reply(siblings.at(-1)?.hwnd??0,2)
      case 2: return reply(index<0?0:siblings[index+1]?.hwnd??0,2)
      case 3: return reply(siblings[index-1]?.hwnd??0,2)
      case 4: return reply(win.style&0x40000000?0:win.parent,2)
      case 5: return reply(win.children?.[0]?.hwnd??0,2)
      default: return reply(0,2)
      }
    }
    case 'GetParent': return reply(win?.parent??0,1)
    case 'AdjustWindowRect':
    case 'AdjustWindowRectEx': {
      const border=arg(1)&0x40000?4:arg(1)&0x800000?1:0
      const caption=(arg(1)&0xc00000)===0xc00000?18:0
      rect(h,get(h)-border,get(h+4)-border-caption-(arg(2)?18:0),get(h+8)+border,get(h+12)+border)
      return reply(1,api==='AdjustWindowRect'?3:4)
    }
    case 'MoveWindow':
      if (!win) return reply(0,6)
      Object.assign(win,{x:arg(1)|0,y:arg(2)|0,w:arg(3),h:arg(4)})
      post(h,3,0,(win.y<<16)|(win.x&65535))
      post(h,5,0,(win.h<<16)|(win.w&65535))
      return reply(1,6)
    case 'GetClientRect':
    case 'GetWindowRect': {
      if (!win) return reply(0,2)
      const left=api==='GetWindowRect'?win.x:0, top=api==='GetWindowRect'?win.y:0
      rect(arg(1),left,top,left+win.w,top+win.h)
      return reply(1,2)
    }
    case 'ShowWindow': {
      if (!win) return reply(0,2)
      const was=win.visible
      win.visible=!!arg(1)
      if (win.visible && active!==h) { active=h; post(h,0x1c,1);post(h,6,1) }
      if (was!==win.visible) post(h,0x18,Number(win.visible))
      if (!was) invalidate(win)
      return reply(Number(was),2)
    }
    case 'UpdateWindow':
      if (!win?.visible) return reply(0,1)
      return send(win.proc,[h,15,0,0],()=>reply(1,1))
    case 'SetFocus': {
      const old=focus
      focus=h
      if (old!==h) post(h,7,old)
      return reply(old,1)
    }
    case 'GetFocus': return reply(focus,0)
    case 'GetActiveWindow':
    case 'GetForegroundWindow': return reply(active,0)
    case 'SetCursor': {
      const old=cursor
      cursor=h
      return reply(old,1)
    }
    case 'ShowCursor': show+=h?1:-1;return reply(show,1)
    case 'PostThreadMessageA': {
      const target=session.desktops.get(h)
      if (target) target.post(0,arg(1),arg(2),arg(3))
      return reply(Number(!!target),4)
    }
    case 'PostMessageA': post(h,arg(1),arg(2),arg(3));return reply(1,4)
    case 'PostQuitMessage': post(0,18,h);return reply(0,1)
    case 'SetCapture': {
      const old=capture
      capture=h
      return reply(old,1)
    }
    case 'ReleaseCapture': capture=0;return reply(1,0)
    case 'GetCapture': return reply(capture,0)
    case 'SetTimer': {
      if (h && !win) return reply(0,4)
      const id=h?arg(1):nextTimer++, period=Math.max(10,arg(2))
      timers.set(h+':'+id,{hwnd:h,id,period,fn:arg(3),due:now()+period})
      return reply(id||1,4)
    }
    case 'KillTimer': return reply(Number(timers.delete(h+':'+arg(1))),2)
    case 'PeekMessageA': {
      if (!queue.length) {
        const time=now()
        for (const t of timers.values()) if (t.due<=time) {
          post(t.hwnd,0x113,t.id,t.fn)
          t.due=time+t.period
        }
      }
      const i=queue.findIndex(([w,m])=>(!arg(1)||arg(1)===w)&&
        (m===18||(!arg(2)&&!arg(3))||(m>=arg(2)&&m<=arg(3))))
      if (i<0) return reply(0,5)
      queue[i].forEach((v,j)=>put(h+j*4,v))
      if (arg(4)&1) queue.splice(i,1)
      return reply(1,5)
    }
    case 'IsDialogMessageA': {
      const p=arg(1), key=get(p+8)
      if (win?.children && get(p+4)===0x100 && key===9) {
        const items=win.children.filter(c=>c.visible && c.style&0x10000 && !(c.style&0x8000000))
        if (items.length) {
          const i=items.findIndex(c=>c.hwnd===focus)
          focus=items[(i+1)%items.length].hwnd
          post(focus,7)
          return reply(1,2)
        }
      }
      return reply(0,2)
    }
    case 'TranslateAcceleratorA': return reply(0,3)
    case 'TranslateMessage': return reply(0,1)
    case 'DispatchMessageA': {
      if (get(h+4)===0x113 && get(h+12)) return send(get(h+12),[get(h),0x113,get(h+8),now()],v=>reply(v,1))
      const w=windows.get(get(h))
      if (!w) return reply(0,1)
      return dispatch(w,get(h+4),get(h+8),get(h+12),v=>reply(v,1))
    }
    case 'ClientToScreen':
    case 'ScreenToClient': {
      if (!win) return reply(0,2)
      const sign=api==='ClientToScreen'?1:-1
      put(arg(1),get(arg(1))+win.x*sign)
      put(arg(1)+4,get(arg(1)+4)+win.y*sign)
      return reply(1,2)
    }
    case 'IsWindowVisible': return reply(Number(!!win?.visible),1)
    case 'IsWindowEnabled': return reply(Number(!!win && !(win.style&0x8000000)),1)
    case 'GetWindowLongA':
    case 'SetWindowLongA': {
      const key=({'-4':'proc','-6':'instance','-8':'parent','-12':'id','-16':'style','-20':'exstyle'})[arg(1)|0]??arg(1)
      const old=win?.[key]??0
      if (win && api==='SetWindowLongA') {
        win[key]=arg(2)
        if (key==='style') win.visible=!!(win.style&0x10000000)
      }
      return reply(old,api==='SetWindowLongA'?3:2)
    }
    case 'ValidateRect':
      if (win) win.dirty=false
      return reply(Number(!!win),2)
    case 'InvalidateRect':
      if (win && !win.dirty) { win.dirty=true;post(h,15) }
      return reply(Number(!!win),3)
    case 'GetUpdateRect':
      if (win?.dirty && arg(1)) rect(arg(1),0,0,win.w,win.h)
      return reply(Number(!!win?.dirty),3)
    case 'SetActiveWindow': {
      const old=active
      active=h
      return reply(old,1)
    }
    case 'BringWindowToTop':
    case 'SetForegroundWindow':
      if(win && active!==h) {
        if (active) post(active,6,0,h)
        post(h,6,1,active)
        active=h
        invalidate(win)
      }
      return reply(Number(!!win),1)
    case 'RegisterHotKey':
      if (!win) return reply(0,4)
      ;(win.hotkeys??=new Map()).set(arg(1),{modifiers:arg(2),vk:arg(3)})
      return reply(1,4)
    case 'GetKeyState':
    case 'GetAsyncKeyState': return reply(session.keys?.has(arg(0))?0x8000:0,1)
    case 'GetCursorPos': put(h,session.mouseX??0);put(h+4,session.mouseY??0);return reply(1,1)
    case 'SetCursorPos': session.mouseX=h; session.mouseY=arg(1);return reply(1,2)
    default: throw Error('unresolved user32.dll!'+api)
    }
  }
  function fullscreen(hwnd,mode) {
    const win=windows.get(hwnd)
    session.display=mode
    Object.assign(win,{x:0,y:0,w:mode.w,h:mode.h})
    post(hwnd,3)
    post(hwnd,5,0,mode.h<<16|mode.w)
  }
  return {invoke,windows,post,fullscreen,callbacks}
}
