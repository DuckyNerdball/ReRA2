import {preferences} from './files.mjs'
import {titles, defaults, validate, runtimeOptions, resolutions, Installations, launch} from './launcher.mjs'

export async function home({index,store,run,chooseDirectory}) {
  const local = chooseDirectory && new Installations(index)
  const get = selector=>document.querySelector(selector)
  const dialog = get('dialog'), form = get('form'), controls = form.elements
  const status = get('[role=status]')
  let settings = validate(await preferences(store))
  let active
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
  get('#defaults').onclick = ()=>fill(defaults)
  get('#cancel').onclick = ()=>dialog.close()
  form.onsubmit = async event=>{
    event.preventDefault()
    try {
      const next = {keys:{}}
      for (const field of ['music','effects','speed','scroll']) next[field] = controls[field].valueAsNumber
      for (const field of ['resolution','scale']) next[field] = controls[field].value
      next.fullscreen = controls.fullscreen.checked
      for (const action of Object.keys(defaults.keys)) next.keys[action] = controls[action].value.toUpperCase()
      settings = await preferences(store,validate(next))
      dialog.close()
      if (active?.config) apply(active)
    } catch(e) { get('output').textContent = e.message }
  }
  function apply(session) {
    const current = runtimeOptions(settings,session.config)
    status.textContent = current.warning
    session.container.dispatchEvent(new CustomEvent('settings',{detail:current.settings}))
  }
  async function start(id) {
    active?.controller.abort()
    const session = active = {controller:new AbortController(),container:document.createElement('div')}
    const signal = session.controller.signal
    get('main').replaceChildren(session.container)
    status.textContent = '正在加载 '+titles[id]
    try {
      session.config = await launch({id,index,store,installations:local,signal,run,
        options:()=>{if (!signal.aborted) options()},container:session.container})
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
