import {menuSource} from './bink.mjs'
import {openMods} from './mod-ui.mjs'
import {applyMods,readMods,modProfile} from './mods.mjs'
import {openSkirmish} from './skirmish-ui.mjs'
import {openLobby} from './lobby.mjs'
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
  let selectedLanguage
  const text=(zh,en)=>settings.language==='en'?en:zh
  let settings = validate(await preferences(store))
  const mods={},profiles={},modErrors={}
  async function refreshMods(id,state) {
    mods[id]=state
    try {
      profiles[id]=await modProfile(index[id],state)
      delete modErrors[id]
    } catch(e) {modErrors[id]=e.message}
  }
  for(const id of ['ra2','yuri']) if(index[id]?.config && index[id].saves)
    await refreshMods(id,await readMods(store,id))
  let active,screenWarning=''
  async function fullscreen(enabled,language=settings.language) {
    screenWarning=''
    document.documentElement.classList.remove('window-fill')
    try {
      if (enabled && !document.fullscreenElement) await document.documentElement.requestFullscreen()
      if (!enabled && document.fullscreenElement===document.documentElement) await document.exitFullscreen()
    } catch {
      if(enabled) document.documentElement.classList.add('window-fill')
      screenWarning=language==='en'?
        (enabled?'Fullscreen unavailable. Press Esc to exit window fill.':'Press Esc to exit fullscreen.'):
        (enabled?'浏览器未允许全屏，已铺满当前窗口，按 Esc 退出':'浏览器未允许退出全屏，请按 Esc')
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
    const caption=document.createElement('span')
    caption.textContent=title
    caption.dataset.en={stop:'Stop',guard:'Guard',deploy:'Deploy',selectType:'Select same type',home:'Go to base'}[id]
    label.append(caption)
    Object.assign(input,{name:id,size:2,maxLength:1})
    label.append(input)
    get('details').append(label)
  }
  const captions=[...form.querySelectorAll('[data-en]')].map(el=>[el,el.textContent])
  const languages=[...form.querySelectorAll('[data-lang]')]
  function chooseLanguage(language) {
    selectedLanguage=language
    form.lang=language
    for (const [el,zh] of captions) el.textContent=language==='en'?el.dataset.en:zh
    for (const button of languages) button.setAttribute('aria-pressed',String(button.dataset.lang===language))
    get('output').textContent=''
  }
  for (const button of languages) button.onclick=()=>chooseLanguage(button.dataset.lang)
  controls.speed.oninput=()=>{get('#speedValue').textContent=controls.speed.value}
  function fill(values) {
    chooseLanguage(values.language)
    get('output').textContent = ''
    for (const [name,value] of Object.entries({...values,...values.keys})) {
      if (name==='fullscreen') controls.fullscreen.checked = value
      else if (controls.namedItem(name)) controls.namedItem(name).value = value
    }
    controls.speed.oninput()
  }
  function options() {
    get("#leave").hidden=!active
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
      const next = {keys:{},language:selectedLanguage}
      for (const field of ['music','effects','speed','scroll']) next[field] = controls[field].valueAsNumber
      for (const field of ['resolution','scale']) next[field] = controls[field].value
      next.fullscreen = controls.fullscreen.checked
      for (const action of Object.keys(defaults.keys)) next.keys[action] = controls[action].value.toUpperCase()
      const valid=validate(next)
      // Fullscreen requires the submit gesture, before asynchronous storage.
      const changed=settings.language!==valid.language
      const screen=fullscreen(valid.fullscreen,valid.language)
      settings = await preferences(store,valid)
      await screen
      if(changed) render()
      status.textContent=screenWarning
      dialog.close()
      if (active?.config) apply(active)
    } catch(e) { get('output').textContent = e.message }
  }
  function apply(session) {
    const current = runtimeOptions(settings,session.config)
    status.textContent = [current.warning,screenWarning].filter(Boolean).join(text('。',' '))
    session.container.dispatchEvent(new CustomEvent('settings',{detail:current.settings}))
  }
  async function start(id,campaign) {
    if(modErrors[id]) {status.textContent=modErrors[id];return}
    const screen=fullscreen(settings.fullscreen)
    radar?.abort()
    active?.controller.abort()
    const session = active = {controller:new AbortController(),container:document.createElement('div')}
    const signal = session.controller.signal
    session.container.addEventListener('saveerror',e=>{
      status.textContent=text('存档写入失败，已保留原档。','Save failed. The previous save was preserved. ')+e.detail
    },{signal})
    document.body.classList.add('playing')
    session.container.addEventListener('gameexit',leave,{signal})
    get('main').replaceChildren(session.container)
    if (campaign?.kind==='new' || campaign?.kind==='skirmish') {
      session.container.dataset.game=id
      session.container.dataset.loading=text('正在载入战场','Loading battlefield')+' · '+names[id]
    } else status.textContent = text('正在加载 ','Loading ')+titles[id]
    try {
      session.config = await launch({id,campaign,index,store,mods:mods[id],installations:local,signal,run,
        options:()=>{if (!signal.aborted) options()},container:session.container})
      await screen
      if (!signal.aborted) apply(session)
    } catch(e) {
      if (!signal.aborted) {
        leave()
        status.textContent = e.message
      }
    }
  }
  function leave() {
    active?.controller.abort()
    active=undefined
    get('main').replaceChildren()
    document.body.classList.remove('playing')
    status.textContent=''
    fullscreen(false)
    showGame(selectedGame)
  }
  get('#leave').onclick=()=>{
    if (confirm(text('返回启动页？未保存的进度将丢失。','Return to the launcher? Unsaved progress will be lost.'))) {
      dialog.close()
      leave()
    }
  }
  const names={ra2:'Red Alert 2',yuri:"Yuri’s Revenge",'mental-omega':'Mental Omega'}
  let selectedGame,radar
  async function showRadar(art,signal) {
    const response=await fetch(index.yuri.config,{signal,mode:'same-origin',redirect:'error'})
    const {menuClip}=await response.json()
    if (!menuClip) return
    const src=await menuSource(menuClip,signal)
    signal.throwIfAborted()
    const film=document.createElement('video')
    film.muted=film.loop=film.playsInline=true
    film.setAttribute('aria-hidden','true')
    function restore() {
      film.pause()
      film.remove()
      art.classList.remove('radar')
    }
    signal.addEventListener('abort',restore,{once:true})
    film.onerror=restore
    film.src=src
    await film.play()
    signal.throwIfAborted()
    if (film.videoWidth!==632 || film.videoHeight!==570) return restore()
    art.append(film)
    art.classList.add('radar')
    if(matchMedia('(prefers-reduced-motion: reduce)').matches) film.pause()
  }
  function showGame(id) {
    radar?.abort()
    selectedGame=id
    if(id==='yuri' && !active && index.yuri?.config) {
      radar=new AbortController()
      // Keep the cover for packages without the optional local clip.
      showRadar(get('nav section[data-game=yuri] .poster'),radar.signal).catch(()=>{})
    }
    get('#back').hidden=!id
    for (const el of get('nav').children)
      el.hidden=el.matches('section') ? el.dataset.game!==id : !!id
    status.textContent=''
    window.scrollTo(0,0)
  }
  get('#back').onclick=()=>showGame()
  function render() {
    document.documentElement.lang=settings.language
    get('#options').textContent=text('选项','Options')
    get('#back').textContent=text('返回','Back')
    const nav=get('nav')
    const selected=new Map([...nav.querySelectorAll('section')].map(card=>[card.dataset.game,card.querySelector('label select')?.value]))
    const expanded=nav.querySelector('.missions:not([hidden])')?.closest('section').dataset.game
    nav.replaceChildren()
    function element(tag,cls,caption) {
      const el=document.createElement(tag)
      el.className=cls
      if(caption) el.textContent=caption
      return el
    }
    for (const id of Object.keys(titles)) {
      const title=names[id]
      const cover=element('button','poster')
      cover.dataset.game=id
      const img=document.createElement('img')
      img.src='./cover-'+id+'.png'
      img.alt=title
      cover.append(img)
      cover.onclick=()=>{
        const snapshot=index[id]?.snapshot
        if(snapshot && /^[a-f0-9]{64}$/.test(snapshot) && Object.values(index).some(v=>v.installed))
          location.assign(new URL('../../'+id+'/'+snapshot+'/',document.baseURI))
        else showGame(id)
      }
      const card=element('section','game')
      card.dataset.game=id
      const art=element('div','poster')
      art.append(img.cloneNode())
      const panel=element('div','panel')
      panel.append(element('h2','',title))
      const missing=local?.missing(id)
      const mo=id==='mental-omega' && index[id]?.inspection
      const diagnosis=mo && text(
        `已检测到 ${mo.version}。已校验 ${mo.verified} 项，另有 ${mo.sizeOnly} 项仅核对大小。网页版暂不支持 Ares，无法启动对局。`,
        `${mo.version} detected. ${mo.verified} files verified, ${mo.sizeOnly} checked by size only. Matches require Ares, which is unavailable in the web player.`)
      const error=diagnosis || index[id]?.reason || (!index[id]?.config?text('版本未部署','Not installed'):
        missing?.length?text('缺少 ','Missing ')+missing.join(text('、',', ')):!run?text('缺少启动模块','Launch module unavailable'):'')
      const info=element('p','',error)
      if(error) panel.append(info)
      function action(parent,cls,caption,onclick,disabled=!!error) {
        const button=element('button',cls,caption)
        button.disabled=disabled
        button.onclick=onclick
        parent.append(button)
        return button
      }
      const missions=element('div','missions')
      const {campaign=[],previousOpenings}=index[id]??{}
      const available=[...campaign,...(previousOpenings?.missions??[])]
      if (!error) {
        campaignUI(missions,id,available,start,settings.language)
        if(profiles[id]?.saves && !modErrors[id]) saveUI(missions,id,profiles[id],store,start,settings.language)
      }
      const select=missions.querySelector('select')
      if(select && selected.get(id)) select.value=selected.get(id)
      missions.hidden=expanded!==id
      const campaignButton=action(panel,'mode campaign',text('战役','Campaign'),()=>{
        missions.hidden=!missions.hidden
        campaignButton.setAttribute('aria-expanded',String(!missions.hidden))
      },!!error || !select)
      campaignButton.setAttribute('aria-expanded',String(!missions.hidden))
      panel.append(missions)
      action(panel,'mode skirmish',text('遭遇战','Skirmish'),()=>openSkirmish(id,settings.language,settings.speed,start),!!error || id==='mental-omega')
      const lan=action(panel,'mode lan',text('局域网','LAN'),()=>openLobby(id,settings.language),false)
      lan.setAttribute('aria-haspopup','dialog')
      const extras=element('div','extras')
      if(!error) {
        action(extras,'play',text('原版菜单','Game menu'),()=>start(id))
        if(id!=='mental-omega') {
          if(mods[id]) {
            const count=mods[id].packs.filter(p=>p.enabled).length
            action(extras,'mods',text('模组','Mods')+(count?' · '+count:''),()=>{
              openMods(id,settings.language,mods[id],async(next,blobs)=>{
                await refreshMods(id,await applyMods(store,id,index[id],next,blobs))
                render()
              })
            })
            if(modErrors[id]) panel.append(element('p','',modErrors[id]))
          }
          const maps=mapButton(store,settings.language)
          if(id!=='ra2') maps.id='maps-'+id
          extras.append(maps)
        }
      }
      if(local) action(extras,'pick',text('选择安装目录','Select installation folder'),async()=>{
        try {
          await local.select(id,await chooseDirectory(id))
          render()
        } catch(e) { if(e.name!=='AbortError') status.textContent=e.message }
      },false)
      panel.append(extras)
      if(!local && index[id]?.offline && !error)
        import('./offline.mjs').then(m=>m.offlineControl(panel,id,index[id],store,settings.language))
          .catch(e=>{
            if(panel.isConnected) panel.append(element('small','',e.message))
          })
      if(index[id]?.installed) panel.append(element('small','',text('正在使用离线版本','Playing offline')))
      card.append(art,panel)
      nav.append(cover,card)
    }
    showGame(selectedGame)
  }
  render()
}
