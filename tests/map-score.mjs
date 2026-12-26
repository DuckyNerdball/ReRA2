// On the flat two-player fixture the MCV is the largest dark vehicle near
// center. The two possible camera positions depend on the initial spawn.
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'

function locateMCV(image) {
  const pixels=new Uint16Array(image.buffer,image.byteOffset,image.length/2)
  let best=0,place
  for (let y=315;y<470;y+=2) for (let x=355;x<490;x+=2) {
    let count=0
    for (let i=y-14;i<y+14;i+=2) for (let j=x-24;j<x+24;j+=2) {
      const color=pixels[i*1024+j]
      if (color && ((color>>5)&63)<28) count++
    }
    if (count>best) { best=count; place=[x,y] }
  }
  assert(place,'MCV not found')
  return place
}

export function scoreReplay(ra2,evidence,session) {
  let image,width,height,scoreDrawn=false,next=500,queue=[],stage=0,scoreDialog
  function click(x,y) { return [[x,y,0],[x,y,1],[x,y,2]] }
  return {
    dialog(box) {
      if (box.resourceId===264) scoreDialog=box
    },
    present(bytes,{w,h}) {
      if (scoreDialog || (w===1024 && h===768)) {
        if (scoreDialog) scoreDrawn=true
        image=bytes
        width=w
        height=h
      }
    },
    input(host,n) {
      if (n<next || !image) return false
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      if (!win && stage<2) return false
      if (!queue.length) {
        const frame=host.get(ra2?0xa40d2c:0xa8ed84)
        if (stage===0) {
          evidence.mcv=locateMCV(image)
          const [x,y]=evidence.mcv
          queue=[...click(x,y),48,[x,y,1],[x,y,2],280]
        } else if (stage===1) {
          // Sell the only construction yard in a short game.
          queue=[...click(957,182),27,...click(...evidence.mcv),260]
        } else if (stage===2) {
          queue=[810]
        } else {
          assert(scoreDrawn,'missing score presentation')
          assert(scoreDialog?.items.some(i=>i.id===1745),'missing skirmish score dialog')
          evidence.score={update:n,frame,width,height,sha256:createHash('sha256').update(image).digest('hex')}
          return true
        }
        evidence.frames.push(frame)
        stage++
      }
      const step=queue.shift()
      if (typeof step==='number') { next=n+step; return false }
      const [x,y,button]=step
      session.mouseX=x
      session.mouseY=y
      session.keys=new Set(button===1?[1]:[])
      host.ui.post(win.hwnd,0x200,Number(button===1),y<<16|x)
      if (button) host.ui.post(win.hwnd,0x200+button,Number(button===1),y<<16|x)
      next=n+10
      return false
    }
  }
}
