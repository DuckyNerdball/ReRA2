// The two pinned installations use the same options button at 1024×768.
// Wait for advancing simulation as well as the end of the loading screen.
export function saveReplay(session,game) {
  let click=0,field=false
  const evidence=[]
  return {
    evidence,
    present(bytes,{w,h}) {field=w===1024 && h===768},
    input(host,elapsed) {
      if (click>2 || !field || elapsed<800+20*click) return
      const frame=host.get(game==='ra2'?0xa40d2c:0xa8ed84)
      if (frame<100 || frame>10000) return
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      if (!win) return
      const x=session.mouseX=980,y=session.mouseY=27
      const pos=y<<16|x,flags=Number(click===1)
      session.keys=new Set(flags?[1]:[])
      host.ui.post(win.hwnd,0x200,flags,pos)
      if (click) host.ui.post(win.hwnd,0x200+click,flags,pos)
      evidence.push({elapsed,frame,click})
      click++
    }
  }
}
