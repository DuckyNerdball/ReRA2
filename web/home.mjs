import {saveUI} from './save-ui.mjs'
import {campaignUI} from './campaign-ui.mjs'
import {mapButton} from './map-dialog.mjs'
import {preferences} from './files.mjs'
import {titles, defaults, validate, runtimeOptions, resolutions, Installations, launch} from './launcher.mjs'

export async function home({index,store,run,chooseDirectory}) {
  const local = chooseDirectory && new Installations(index)
  const get = selector=>document.querySelector(selector)
  const dialog = get('dialog'), form = get('form'), controls = form.elements
  const status = get('[role=status]')
  get('header').append(mapButton(store))
  let settings = validate(await preferences(store))
  let active,screenWarning=''
  async function fullscreen(enabled) {
    screenWarning=''
    document.documentElement.classList.remove('window-fill')
    try {
      if (enabled && !document.fullscreenElement) await document.documentElement.requestFullscreen()
      if (!enabled && document.fullscreenElement===document.documentElement) await document.exitFullscreen()
    } catch {
      if(enabled) document.documentElement.classList.add('window-fill')
      screenWarning=enabled?'浏览器未允许全屏，已铺满当前窗口，按 Esc 退出':'浏览器未允许退出全屏，请按 Esc'
    }
  }
  function preview(values) {
    active?.container.dispatchEvent(new CustomEvent('volume',{detail:values}))
  }
  for (const name of ['music','effects']) controls[name].oninput=()=>preview({
    music:controls.music.valueAsNumber,effects:controls.effects.valueAsNumber
  })
  dialog.onclose=()=>preview(settings)
  for (const size of resolutions) controls.resolution.add(new Option(size,size))
  for (const [id,title] of Object.entries({stop:'停止',guard:'警戒',deploy:'部署',selectType:'选择同类',home:'返回基地'})) {
    const label = document.createElement('label')
    const input = document.createElement('input')
    label.textContent = title
    Object.assign(input,{name:id,size:2,maxLength:1})
    label.append(input)
    get('details').append(label)
  }
  function fill(values) {
    get('output').textContent = ''
    for (const [name,value] of Object.entries({...values,...values.keys})) {
      if (name==='fullscreen') controls.fullscreen.checked = value
      else if (controls.namedItem(name)) controls.namedItem(name).value = value
    }
  }
  function options() {
    fill(settings)
    dialog.showModal()
  }
  get('#options').onclick = options
  get('#defaults').onclick = ()=>{fill(defaults);preview(defaults)}
  document.addEventListener('keydown',event=>{
    if(event.key==='Escape' && !dialog.open && document.documentElement.classList.contains('window-fill')) {
      event.preventDefault()
      event.stopPropagation()
      document.documentElement.classList.remove('window-fill')
      if(status.textContent===screenWarning) status.textContent=''
      screenWarning=''
      window.dispatchEvent(new Event('resize'))
    }
    if(event.key==='F10' && !dialog.open) {
      event.preventDefault()
      event.stopPropagation()
      options()
    }
  },true)
  get('#cancel').onclick = ()=>dialog.close()
  form.onsubmit = async event=>{
    event.preventDefault()
    try {
      const next = {keys:{}}
      for (const field of ['music','effects','speed','scroll']) next[field] = controls[field].valueAsNumber
      for (const field of ['resolution','scale']) next[field] = controls[field].value
      next.fullscreen = controls.fullscreen.checked
      for (const action of Object.keys(defaults.keys)) next.keys[action] = controls[action].value.toUpperCase()
      const valid=validate(next)
      // Fullscreen requires the submit gesture, before asynchronous storage.
      const screen=fullscreen(valid.fullscreen)
      settings = await preferences(store,valid)
      await screen
      status.textContent=screenWarning
      dialog.close()
      if (active?.config) apply(active)
    } catch(e) { get('output').textContent = e.message }
  }
  function apply(session) {
    const current = runtimeOptions(settings,session.config)
    status.textContent = [current.warning,screenWarning].filter(Boolean).join('。')
    session.container.dispatchEvent(new CustomEvent('settings',{detail:current.settings}))
  }
  async function start(id,campaign) {
    const screen=fullscreen(settings.fullscreen)
    active?.controller.abort()
    const session = active = {controller:new AbortController(),container:document.createElement('div')}
    const signal = session.controller.signal
    session.container.addEventListener('saveerror',e=>{
      status.textContent='存档写入失败，已保留原档。'+e.detail
    },{signal})
    get('main').replaceChildren(session.container)
    status.textContent = '正在加载 '+titles[id]
    try {
      session.config = await launch({id,campaign,index,store,installations:local,signal,run,
        options:()=>{if (!signal.aborted) options()},container:session.container})
      await screen
      if (!signal.aborted) apply(session)
    } catch(e) {
      if (!signal.aborted) {
        status.textContent = e.message
        session.controller.abort()
        session.container.remove()
      }
    }
  }
  function render() {
    get('nav').replaceChildren()
    for (const [id,title] of Object.entries(titles)) {
      const card = document.createElement('section')
      const heading = document.createElement('h2'), info = document.createElement('p')
      heading.textContent = title
      const missing = local?.missing(id)
      const error = index[id]?.reason || (!index[id]?.config?'版本未部署':
        missing?.length?'缺少 '+missing.join('、'):!run?'缺少启动模块':'')
      info.textContent = error || (local?'启动时校验版本':'可用')
      const button = document.createElement('button')
      button.textContent = '开始游戏'
      button.disabled = !!error
      button.onclick = ()=>start(id)
      card.append(heading,info,button)
      if (!error) campaignUI(card,id,index[id].campaign,start)
      if (!error && index[id].saves) saveUI(card,id,index[id],store,start)
      if (local) {
        const pick = document.createElement('button')
        pick.textContent = '选择安装目录'
        pick.onclick = async ()=>{
          try {
            await local.select(id,await chooseDirectory(id))
            render()
          } catch(e) { if (e.name!=='AbortError') info.textContent = e.message }
        }
        card.append(pick)
      }
      get('nav').append(card)
    }
  }
  render()
}
