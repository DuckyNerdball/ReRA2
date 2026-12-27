import {skirmishRequest} from './skirmish.mjs'
import {mapAction} from './maps.mjs'
// Retail battle identifiers from the pinned installations. Terrain suffixes
// are part of the scenario name and cannot be inferred from the A4 labels.
function names(prefix,terrain,extension='') {
  return Array.from(terrain,(t,i)=>prefix+String(i+1).padStart(2,'0')+t+extension+'.map')
}
export const campaigns=Object.freeze({
  ra2:Object.freeze([...names('all','tsuusututsts'),...names('sov','ttusutsuutss'),...names('trn','tt')]),
  yuri:Object.freeze([...names('all','uuuduus','md'),...names('sov','usudult','md')])
})
const slots={all:'ALL1',sov:'SOV1',trn:'TUT1'}

export function campaignRequest(game,choice={}) {
  if (!Object.hasOwn(campaigns,game)) throw Error('当前版本不支持战役选择')
  const {mission,save,difficulty}=choice
  if (difficulty!==undefined && (!mission || !Number.isInteger(difficulty) || difficulty<0 || difficulty>2)) throw Error('无效战役难度')
  if (Object.keys(choice).some(k=>!['mission','save','difficulty'].includes(k)) ||
      mission!==undefined && save!==undefined) throw Error('战役请求冲突')
  if (save!==undefined) {
    if (typeof save!=='string' || !/^[a-z0-9_-]{1,64}\.sav$/i.test(save)) throw Error('无效存档名')
    return Object.freeze({game,kind:'load',save:save.toLowerCase()})
  }
  if (mission===undefined) return Object.freeze({game,kind:'continuous'})
  if (!campaigns[game].includes(mission)) throw Error('该版本没有这个任务')
  return Object.freeze({game,kind:'new',mission,side:mission.slice(0,3),...(difficulty===undefined?{}:{difficulty})})
}

// Only change the selected faction's initial scenario. The guest remains
// responsible for difficulty, scenario loading, triggers and transitions.
export function campaignMounts(request) {
  if (request.kind!=='new') return []
  const {game,mission,side}=campaignRequest(request.game,{mission:request.mission})
  const ra2=game==='ra2'
  const sides=ra2?['trn','all','sov']:['all','sov']
  const lines=['[Battles]',...sides.map((id,i)=>(i+1)+'='+slots[id])]
  for (const id of sides) {
    const slot=slots[id]
    const scenario=id===side?mission:campaigns[game].find(m=>m.startsWith(id))
    lines.push('','['+slot+']','CD='+(ra2?Number(id==='sov'):2),
      'Scenario='+scenario,'FinalMovie=','Description=DESC:'+slot)
  }
  return [[ra2?'battle.ini':'battlemd.ini',new Blob([lines.join('\r\n')+'\r\n'])]]
}

// The campaign emblems are static controls. Their parent processes hit tests
// in screen coordinates. Ordinary buttons consume client coordinates.
export function emblemMessage(box,control) {
  return box.resourceId===148 && [1770,1771,1772].includes(control?.id)
}

export async function installCampaign(files,session,request) {
  if (request.game+'/'!==files.prefix) throw Error('战役版本不匹配')
  if (request.kind==='continuous') return routeDialogs(session,[[226,1667],[256,1672]],'Campaign')
  if (request.kind==='skirmish') {
    const custom=request.custom && await mapAction(files.store,request.game,request.custom)
    session.match=skirmishRequest(request.game,request,custom)
    if(custom){
      // Use the same temporary scenario slot as generated terrain. Never
      // point the native fixed-size scenario field at a user filename.
      files.base.set('random01.map',custom.file)
    }
    if(session.match.random) {
      const {generate}=await import('./random-map.mjs')
      files.base.set('random01.map',new Blob([generate(session.match.random).text]))
    }
    return
  }
  if (request.kind==='load' && request.save!==undefined) {
    const {save}=campaignRequest(request.game,{save:request.save})
    if (!files.saves) throw Error('当前版本未启用存档管理')
    await files.saves.read(save)
    // The guest selects the first entry. Restrict enumeration to the selected
    // slot only until its load dialog submits, leaving all other files intact.
    files.loadSlot=save
    return routeDialogs(session,[[226,1667],[256,1673],[183,1039]],save,()=>{delete files.loadSlot})
  }
  if (request.kind!=='new') throw Error('无效任务请求')
  const {game,mission,side}=campaignRequest(request.game,{mission:request.mission})
  const archive=game==='yuri'?'mapsmd03.mix':side==='sov'?'maps02.mix':'maps01.mix'
  if (!files.base.has(archive)) throw Error('缺少任务包 '+archive)
  for (const [name,blob] of campaignMounts(request)) {
    if ((await files.find(name.replace('.ini','*.ini'))).length) throw Error('已有自定义战役配置，无法自动选关')
    files.base.set(name,blob)
  }
  const {difficulty=1}=campaignRequest(game,{mission,difficulty:request.difficulty})
  session.battle={slot:slots[side],difficulty}
}

function routeDialogs(session,route,mission,done) {
  let pending
  const onDialog=session.onDialog
  session.onDialog=(box,post)=>{
    onDialog?.(box,post)
    if (box.resourceId!==route[0]?.[0] || !route.length) return
    const id=route[0][1], control=box.items.find(item=>item.id===id)
    if (!control) throw Error('找不到战役控件 '+id)
    // WM_INITDIALOG has returned. Let the guest accept input as soon as
    // the button is visible and enabled, with a timeout for unavailable items.
    const deadline=session.now()+1500
    pending=()=>{
      if (!control.visible || control.style&0x8000000) {
        if (session.now()<deadline) return
        throw Error('无法选择任务 '+mission)
      }
      const dx=control.w>>1,dy=control.h>>1
      const x=session.mouseX=box.x+control.x+dx
      const y=session.mouseY=box.y+control.y+dy
      const parent=emblemMessage(box,control)
      for (const msg of [0x200,0x201,0x202])
        post(parent?box.hwnd:control.hwnd,msg,Number(msg===0x201),parent?y<<16|x:dy<<16|dx)
      route.shift()
      pending=null
      session.event?.('press:'+id)
      if (!route.length) {
        done?.()
        session.onDialog=onDialog
        session.campaignPoll=null
      }
    }
  }
  session.campaignPoll=()=>pending?.()
}
