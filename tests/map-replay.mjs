// Diagnostic on the pinned installations. Drive the guest controls and only
// observe its simulation frame, file reads and persisted scenario selection.
import assert from 'node:assert/strict'
import {importMaps,listMaps} from '../web/maps.mjs'
import {scoreReplay} from './map-score.mjs'
import {content} from './map-field.mjs'

export async function mapReplay(mode,game,files,session) {
  assert(['builtin','custom','score'].includes(mode),'MAP_TEST=builtin, custom or score')
  const ra2=game==='ra2',custom=mode!=='builtin'
  const path=ra2?'probe.mpr':'probe.yrm'
  const evidence={game,mode,frames:[],reads:0}
  const score=mode==='score'?scoreReplay(ra2,evidence,session):null
  let started=false
  if (custom) {
    await importMaps(files.store,game,[new File([content],path)])
    const rows=await listMaps(files.store,game)
    assert.equal(rows.length,1,'use a clean user directory')
    assert.equal(rows[0].path,path)
    assert.equal(await (await files.store.get(game+'/'+path)).text(),content)
    evidence.digest=rows[0].digest
    const open=files.open.bind(files)
    files.open=async function(name,...args) {
      const file=await open(name,...args)
      if (name.toLowerCase()===path) {
        const read=file.read
        file.read=async n=>{
          const data=await read(n)
          if (started) evidence.reads+=data.length
          return data
        }
      }
      return file
    }
  }
  const route=[[226,1667],[256,1401],[258,1450],[107,1733],[258,1559],[181,1314],[182,1737]]
  if (score) route.splice(5)
  const command=session.onCommand
  session.onCommand=(box,id)=>{
    if (box.resourceId===258 && id===1559) started=true
    command(box,id)
  }
  let pending,complete=false
  session.onDialog=(box,post)=>{
    if (box.resourceId===226) session.menu=true
    if (!route.length) {
      if (score) score.dialog(box)
      else if (box.resourceId===258) complete=true
      return
    }
    const [dialog,id]=route[0]
    if (box.resourceId!==dialog) return
    const button=box.items.find(c=>c.id===id)
    assert(button,'missing map replay control '+id)
    let ready=session.now()+(id===1559?6000:started?1800:2100)
    pending=()=>{
      if (session.now()<ready) return
      if (dialog===107 && evidence.index===undefined) {
        const list=box.items.find(c=>c.id===1363)
        const rows=list.options
        const matches=rows.flatMap(({text},i)=>
          (text===(custom?'FlatField Local (2)':'Urban Rush (2)'))?[i]:[])
        assert.equal(matches.length,1,'expected one matching map in '+rows.length+' rows')
        const i=matches[0]
        Object.assign(evidence,{index:i,label:rows[i].text,rows:rows.length})
        console.log('Selecting map',evidence)
        post(list.hwnd,0x197,i,0)
        post(list.hwnd,0x186,i,0)
        post(box.hwnd,0x111,0x10000|list.id,list.hwnd)
        ready=session.now()+1800
        return
      }
      assert(button.visible && !(button.style&0x8000000),'unavailable control '+id)
      const dx=button.w>>1,dy=button.h>>1
      session.mouseX=box.x+button.x+dx
      session.mouseY=box.y+button.y+dy
      if (id===1559) post(box.hwnd,0x111,id,button.hwnd)
      else for (const msg of [0x200,0x201,0x202]) post(button.hwnd,msg,Number(msg===0x201),dy<<16|dx)
      session.event('press:'+id)
      route.shift()
      pending=null
    }
  }
  return {
    evidence,
    get complete() { return complete },
    poll(host) {
      // Closing ChooseMap reveals the existing skirmish dialog.
      if (!pending && route[0]?.[1]===1559) {
        const top=[...host.ui.windows.values()].filter(w=>w.items && w.visible).at(-1)
        if (top?.resourceId===258) session.onDialog(top,host.ui.post)
      }
      pending?.()
    },
    present(...args){score?.present(...args)},
    input(host,n) {
      if (score) { complete=score.input(host,n); return }
      const stage=evidence.frames.length
      if (stage>=3 || n<500+stage*15) return
      const frame=host.get(ra2?0xa40d2c:0xa8ed84)
      const win=[...host.ui.windows.values()].find(w=>w.w===1024 && w.h===768)
      if (!win || !frame || frame>100000) return
      evidence.frames.push(frame)
      session.mouseX=980
      session.mouseY=27
      session.keys=new Set(stage===1?[1]:[])
      const pos=27<<16|980
      host.ui.post(win.hwnd,0x200,Number(stage===1),pos)
      if (stage) host.ui.post(win.hwnd,0x200+stage,Number(stage===1),pos)
    },
    async verify() {
      assert(complete && started,score?'missing skirmish score':'expected a return to skirmish after aborting the match')
      assert(evidence.frames.length===3 && evidence.frames[2]>evidence.frames[0],'no simulation progress')
      const ini=await files.open(ra2?'ra2.ini':'ra2md.ini')
      const data=Buffer.from(await ini.read(await ini.size())).toString('latin1')
      evidence.scenario=Number(data.match(/\[Skirmish\][^[]*?ScenIndex=(\d+)/i)?.[1])
      if (custom) assert(evidence.reads>=content.length,'missing custom map data after start')
      if (!custom) assert.equal(evidence.scenario,1,'unexpected built-in scenario')
      else assert(Number.isInteger(evidence.scenario) && evidence.scenario>0,'unexpected custom scenario')
      console.log(score?'Skirmish score displayed.':'Skirmish returned after abort. Settlement not tested.',evidence)
    }
  }
}
