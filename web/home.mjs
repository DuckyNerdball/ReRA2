import {loading} from './loading.mjs'
import {keyboardEditor} from './keyboard-ui.mjs'
import {menuSource} from './bink.mjs'
import {openMods} from './mod-ui.mjs'
import {applyMods,readMods,modProfile} from './mods.mjs'
import {openSkirmish} from './skirmish-ui.mjs'
import {duelStore} from './online-duel.mjs'
import {mountInternet} from './internet.mjs'
import {openLobby} from './lobby.mjs'
import {saveUI} from './save-ui.mjs'
import {campaignUI} from './campaign-ui.mjs'
import {mapButton} from './map-dialog.mjs'
import {preferences} from './files.mjs'
import {titles, defaults, validate, runtimeOptions, resolutions, Installations, launch} from './launcher.mjs'

// Keep the original menu available to the engine smoke test.
export let launchOriginal

// Opt in with #net or Ctrl+Shift+F9. Never send diagnostic data.
function showNetwork(container,sync,signal,text){
  const label=document.createElement('div')
  label.className='net-stats'
  let last,timer
  function toggle(){
    if(label.isConnected){
      clearTimeout(timer)
      label.remove()
      last=undefined
      return
    }
    container.append(label)
    timer=setTimeout(sample,1000)
  }
  if(location.hash==='#net')toggle()
  for(const type of ['keydown','keyup'])document.addEventListener(type,event=>{
    if(event.code!=='F9'||!event.ctrlKey||!event.shiftKey)return
    event.preventDefault()
    event.stopPropagation()
    if(type==='keydown'&&!event.repeat)toggle()
  },{capture:true,signal})
  async function sample(){
    if(signal.aborted)return
    if(!sync.loading){
      const peak=Math.round(sync.takePeakWait())
      const now=performance.now(),frame=sync.frame,wait=sync.waitMs
      if(last){
        const previous=last
        const seconds=(now-last.now)/1000
        const rate=((frame-last.frame)/seconds).toFixed(1)
        const blocked=Math.min(100,Math.round((wait-last.wait)/(10*seconds)))
        let paths=[]
        try{paths=await sync.paths()}catch{}
        if(!label.isConnected||last!==previous)return
        const route=paths.map(p=>{
          if(!p?.localType||!p?.remoteType)return '—'
          if(p.localType==='tab')return text('同浏览器','Local tab')
          const name=[p.localType,p.remoteType].includes('relay')?'TURN':text('直连','Direct')
          return name+(p.rttMs===undefined?'':' '+p.rttMs+' ms')
        })
        label.textContent=[...route,rate+text(' 步/秒',' ticks/s'),text('提前 ','Ahead ')+sync.ahead,
          text('等待 ','Wait ')+blocked+'%',text('最长等待 ','Peak ')+peak+' ms',
          ...(sync.interval?[text('调速目标 ','Pace ')+Math.round(1000/sync.interval)+text(' 步/秒',' ticks/s')]:[])].join(' · ')
      }
      last={now,frame,wait}
    }
    if(!signal.aborted)timer=setTimeout(sample,1000)
  }
  signal.addEventListener('abort',()=>{clearTimeout(timer);label.remove()},{once:true})
}

export async function home({index,store,run,chooseDirectory,installations}) {
  const local = installations ?? (chooseDirectory && new Installations(index))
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
  const editor=keyboardEditor(form)
  const sliders=['speed','scroll','music','effects']
  for(const name of sliders) controls[name].oninput=()=>{
    get('#'+name+'Value').textContent=controls[name].value
    if(name==='music'||name==='effects') preview({
      music:controls.music.valueAsNumber,effects:controls.effects.valueAsNumber
    })
  }
  dialog.onclose=()=>preview(settings)
  for (const size of resolutions) controls.resolution.add(new Option(size.replace('x',' × '),size))
  const captions=[...form.querySelectorAll('[data-en]')].map(el=>[el,el.textContent])
  const languages=[...form.querySelectorAll('[data-lang]')]
  function chooseLanguage(language) {
    selectedLanguage=language
    editor.language(language)
    form.lang=language
    for (const [el,zh] of captions) el.textContent=language==='en'?el.dataset.en:zh
    for (const button of languages) button.setAttribute('aria-pressed',String(button.dataset.lang===language))
    form.querySelector('output').textContent=''
  }
  for (const button of languages) button.onclick=()=>chooseLanguage(button.dataset.lang)
  function fill(values) {
    chooseLanguage(values.language)
    form.querySelector('output').textContent = ''
    for (const [name,value] of Object.entries(values)) {
      if (name==='fullscreen') controls.fullscreen.checked = value
      else if (controls.namedItem(name)) controls.namedItem(name).value = value
    }
    for(const name of sliders)get('#'+name+'Value').textContent=controls[name].value
    editor.reset(values.keys)
  }
  function options() {
    // F10 can open settings before the game's input handlers are installed.
    if(active && !active.config && active.container.contains(document.pointerLockElement))
      document.exitPointerLock()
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
    if(!get('#keyPage').hidden)return
    try {
      const next = {keys:{},language:selectedLanguage}
      for (const field of ['music','effects','speed','scroll']) next[field] = controls[field].valueAsNumber
      for (const field of ['resolution','scale']) next[field] = controls[field].value
      next.fullscreen = controls.fullscreen.checked
      next.keys=editor.values()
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
    } catch(e) { form.querySelector('output').textContent = e.message }
  }
  function apply(session) {
    const current = runtimeOptions(settings,session.config)
    status.textContent = [current.warning,screenWarning].filter(Boolean).join(text('。',' '))
    session.container.dispatchEvent(new CustomEvent('settings',{detail:current.settings}))
  }
  async function start(id,campaign,{bind,restore,capture}={}) {
    if(modErrors[id]) {status.textContent=modErrors[id];return}
    const missions=get('.missions[open]')
    if(missions){
      const mission=missions.querySelector('[name=mission]').value
      const difficulty=missions.querySelector('[name=difficulty]').value
      missions.close()
      // Settings can rebuild the launcher while a game is running.
      restore=()=>{
        const page=get(`.missions[data-game="${id}"]`)
        if(!page)return
        const list=page.querySelector('[name=mission]')
        list.value=mission
        if(list.selectedIndex>=0)list.onchange()
        page.querySelector('[name=difficulty]').value=difficulty
        page.showModal()
        list.focus()
        if(campaign.kind==='load')page.querySelector('.saved-games')?.click()
      }
    }
    radar?.abort()
    active?.controller.abort()
    const session = active = {restore,controller:new AbortController(),container:document.createElement('div')}
    const signal = session.controller.signal
    session.container.addEventListener('saveerror',e=>{
      status.textContent=text('存档写入失败，已保留原档。','Save failed. The previous save was preserved. ')+e.detail
    },{signal})
    document.body.classList.add('playing')
    session.container.addEventListener('gameexit',e=>{
      leave()
      if(e.detail?.error)status.textContent=e.detail.error
    },{signal})
    get('main').replaceChildren(session.container)
    // Both APIs need the Start gesture. Fullscreen can consume it.
    if(capture)run.preparePointer?.(session.container,signal)
    const screen=fullscreen(settings.fullscreen)
    let progress
    if (campaign?.kind==='new' || campaign?.kind==='skirmish') {
      const title=missions?.querySelector('[name=mission]')?.selectedOptions[0]?.textContent
      progress=loading(session.container,id,names[id],campaign,title,settings.language,signal)
    } else status.textContent = text('正在加载 ','Loading ')+titles[id]
    try {
      const sync=bind?.(signal,progress)
      if(sync)showNetwork(session.container,sync,signal,text)
      const play=sync?Object.assign(opts=>run({...opts,sync}),{prepareAudio:run.prepareAudio}):run
      session.config = await launch({id,campaign,index,progress,store:sync?duelStore(store,campaign):store,mods:sync?undefined:mods[id],installations:local,signal,run:play,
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
    const restore=active?.restore
    const controller=active?.controller
    active=undefined
    controller?.abort()
    get('main').replaceChildren()
    document.body.classList.remove('playing')
    status.textContent=''
    fullscreen(false)
    showGame(selectedGame)
    restore?.()
  }
  get('#leave').onclick=()=>{
    if (confirm(text('返回启动页？未保存的进度将丢失。','Return to the launcher? Unsaved progress will be lost.'))) {
      dialog.close()
      leave()
    }
  }
  const names={ra2:'Red Alert 2',yuri:"Yuri’s Revenge",'mental-omega':'Mental Omega'}
  let selectedGame,radar
  async function showRadar(id,signal) {
    const art=get(`nav section[data-game="${id}"] .poster`)
    const response=await fetch(index[id].config,{signal,mode:'same-origin',redirect:'error'})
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
    if((id==='ra2' || id==='yuri') && !active && index[id]?.config) {
      radar=new AbortController()
      // Keep the cover for packages without the optional local clip.
      showRadar(id,radar.signal).catch(()=>{})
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
    nav.replaceChildren()
    function element(tag,cls,caption) {
      const el=document.createElement(tag)
      el.className=cls
      if(caption) el.textContent=caption
      return el
    }
    let playYuri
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
      const missing=local?.missing?.(id)
      const playable=id==='mental-omega' && index[id]?.omega && !missing?.length
      const mo=id==='mental-omega' && !index[id]?.omega && index[id]?.inspection
      const diagnosis=mo && text(
        `心灵终结 ${mo.version} 仅供浏览。此版本未包含 Ares 扩展，无法运行战役或遭遇战。重新导入地图无法解决。`,
        `Mental Omega ${mo.version} is available for preview only. This build does not include the Ares extension required for campaign and skirmish. Importing maps cannot enable it.`)
      const error=playable?'':diagnosis || index[id]?.reason || (!index[id]?.config && !index[id]?.omega?text('版本未部署','Not installed'):
        missing?.length?(!local.roots.has(id)?text('请选择游戏的安装目录。','Select your game installation folder.'):
        text('缺少 '+missing.length+' 个文件','Missing '+missing.length+' files')):!run?text('缺少启动模块','Launch module unavailable'):'')
      const info=element('p','',error)
      if(error) panel.append(info)
      if(id==='mental-omega' && missing?.length && index[id]?.omega)
        panel.append(element('p','',text('先选择尤里的复仇目录，再选择已安装 3.3.6 补丁的心灵终结目录。','Select your Yuri installation first, then the patched Mental Omega 3.3.6 folder.')))
      if(missing?.length && local.roots.has(id)){
        const details=element('details','missing')
        details.append(element('summary','',text('查看缺失文件','Show missing files')),
          element('p','',missing.join(text('、',', '))))
        panel.append(details)
      }
      function action(parent,cls,caption,onclick,disabled=!!error) {
        const button=element('button',cls,caption)
        button.disabled=disabled
        button.onclick=onclick
        parent.append(button)
        return button
      }
      const {campaign=[],previousOpenings,catalog}=index[id]??{}
      const available=[...campaign,...(previousOpenings?.missions??[])]
      const screen=campaignUI(id,title,index[id],available,start,settings.language,error)
      if(screen) {
        const {dialog,tools,list}=screen
        if(!error && profiles[id]?.saves && !modErrors[id])saveUI(tools,id,profiles[id],store,start,settings.language)
        if(selected.get(id)){list.value=selected.get(id);list.onchange()}
        panel.append(dialog)
      }
      action(panel,'mode campaign',mo?text('战役简报','Mission briefings'):text('战役','Campaign'),()=>{
        screen.dialog.showModal()
        screen.list.focus()
      },!screen)
      const battle=(rows,selected)=>openSkirmish(id,settings.language,settings.speed,error?null:start,catalog,error,local,
        !error?{store,rows,selected}:null)
      action(panel,'mode skirmish',mo?text('遭遇战地图','Skirmish maps'):text('遭遇战','Skirmish'),()=>{
        battle()
      },id==='mental-omega'?!catalog?.maps?.length:!!error)
      const startMatch=(campaign,bind)=>{
        start(id,campaign,{bind})
        const match=active
        return ()=>{
          if(match && active===match){
            leave()
            status.textContent=text('联机已中断。','Match disconnected.')
          }
        }
      }
      const multiplayer=action(panel,'mode multiplayer',text('多人游戏','Multiplayer'),()=>{
        const profile=playable?{...index[id],local,saves:index.yuri.saves,onlineOrigin:index.yuri.onlineOrigin}:index[id]
        const unavailable=error || modErrors[id] || (!profile?.saves?text('联机版本不可用。','Multiplayer build unavailable.'):
          mods[id]?.packs.some(p=>p.enabled)?text('请先禁用模组再联机。','Disable mods to play online.'):'')
        openLobby(id,settings.language,{
          profile:unavailable?null:{...profile,mapStore:store},startMatch,mountInternet,unavailable,
          assist:!chooseDirectory && !index[id]?.installed
        })
      },false)
      multiplayer.setAttribute('aria-haspopup','dialog')
      const extras=element('div','extras')
      if(!error && id!=='mental-omega' && mods[id]) {
        const count=mods[id].packs.filter(p=>p.enabled).length
        action(extras,'mods',text('模组','Mods')+(count?' · '+count:''),()=>{
          openMods(id,settings.language,mods[id],async(next,blobs)=>{
            await refreshMods(id,await applyMods(store,id,index[id],next,blobs))
            render()
          })
        })
        if(modErrors[id]) panel.append(element('p','',modErrors[id]))
      }
      if(id==='yuri' && !error)playYuri=(rows,selected)=>{
        showGame('yuri')
        battle(rows,selected)
      }
      extras.append(mapButton(store,id,settings.language,error?null:battle,error,id==='mental-omega'?playYuri:null))
      if(chooseDirectory && index[id]?.required) action(missing.length?panel:extras,'pick',text('选择安装目录','Select installation folder'),async()=>{
        try {
          const dir=await chooseDirectory(id)
          await local.select(id,dir)
          await chooseDirectory.remember?.(id,dir)
          render()
        } catch(e) { if(e.name!=='AbortError') status.textContent=e.message }
      },false)
      panel.append(extras)
      if(index[id]?.installed) panel.append(element('small','',text('正在使用离线版本','Playing offline')))
      card.append(art,panel)
      nav.append(cover,card)
    }
    showGame(selectedGame)
  }
  render()
  launchOriginal=id=>start(id)
}
