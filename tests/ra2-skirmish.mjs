import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {createHash} from 'node:crypto'

// Recorded via the same window messages as the YR diagnostic. The reference
// stores a primary-update count, engine frame, image digest and action queue.
// A number waits that many primary updates. Mouse tuples hold x,y,state,key.
export function ra2Replay(session) {
  const path=new URL('../reports/C6/ra2-inputs.json',import.meta.url)
  const route=JSON.parse(readFileSync(path))
  const evidence=[]
  let next=route[0][0], image, queue=[], done=false
  return {
    present(bytes,{w,h}) { if (w===1024 && h===768) image=bytes },
    input(host,n) {
      if (n<next || !image || done) return
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      if (!win) return
      if (!queue.length) {
        const [at,frame,expected,actions]=route[evidence.length]
        assert.equal(n,at,'primary update at command boundary')
        assert.equal(host.get(0xa40d2c),frame,'simulation frame at command boundary')
        const hash=createHash('sha256').update(image).digest('hex')
        assert.equal(hash,expected,'battlefield at update '+n)
        evidence.push({update:n,frame,sha256:hash})
        queue=actions
      }
      const act=queue.shift()
      if (typeof act==='number') {
        next=n+act
        return
      }
      if (act==='end') {
        assert.equal(evidence.length,route.length)
        done=true
        return
      }
      const [x,y,button,key]=act
      session.mouseX=x
      session.mouseY=y
      session.keys=new Set()
      if (button===1) session.keys.add(1)
      if (key) session.keys.add(key)
      const pos=y<<16|x, flags=(button===1?1:0)|(key===17?8:0)
      host.ui.post(win.hwnd,0x200,flags,pos)
      if (button) host.ui.post(win.hwnd,0x200+button,flags,pos)
      next=n+10
    },
    get complete(){return done},
    evidence
  }
}
