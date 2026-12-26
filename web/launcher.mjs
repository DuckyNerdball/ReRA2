import {hotkeys,virtualKey,modifier,upgrade} from './hotkeys.mjs'
import {mountMods,modProfile} from './mods.mjs'
import {Files, key, preferences, sessionFiles} from './files.mjs'
import {Saves} from './saves.mjs'
import {rangeMounts,warmCampaign} from './ranges.mjs'

export const titles = {ra2:'RA2', yuri:'Yuri', 'mental-omega':'Mental Omega'}
export const resolutions = ['800x600','1024x768','1280x720','1920x1080']
export const defaults = {
  language:'en',resolution:'800x600', fullscreen:false, scale:'aspect', music:70, effects:80,
  speed:4, scroll:3, keys:hotkeys
}

export function validate(value) {
  const settings = {...defaults, ...value}
  if (!['zh-CN','en'].includes(settings.language)) throw Error('Unsupported interface language')
  const en=settings.language==='en'
  if (!resolutions.includes(settings.resolution) || typeof settings.fullscreen !== 'boolean' ||
      !['aspect','integer','stretch'].includes(settings.scale)) throw Error(en?'Invalid display settings':'显示设置无效')
  for (const field of ['music','effects','speed','scroll']) {
    const n = settings[field]
    if (!Number.isInteger(n) || n < 0 || n > (['speed','scroll'].includes(field)?6:100))
      throw Error(en?'Invalid slider value':'滑块数值无效')
  }
  settings.keys=upgrade(settings.keys)
  const used = new Set()
  for (const action of Object.keys(defaults.keys)) {
    const k = settings.keys?.[action]
    if (!virtualKey(k) || (k==='F10' && defaults.keys[action]!==k) || modifier(k)!==modifier(defaults.keys[action]) || used.has(k))
      throw Error(en?'Choose a distinct key for each command.':'请为每条命令选择不同的按键')
    used.add(k)
  }
  return structuredClone(settings)
}

export function runtimeOptions(value, {supported=resolutions, roomSpeed}={}) {
  const settings = validate(value)
  let warning = ''
  if (!supported.includes(settings.resolution)) {
    if (!supported.length) throw Error('没有可用的分辨率')
    warning = settings.language==='en'?settings.resolution+' is unavailable. Using '+supported[0]+'.':'当前版本暂不支持 '+settings.resolution+'，本次使用 '+supported[0]
    settings.resolution = supported[0]
  }
  settings.speed = roomSpeed ?? settings.speed
  return {settings, warning}
}

// A download host supplies a pinned list of {path,digest} per release.
// Only manifest entries can enter the virtual installation.
export class Installations {
  constructor(index) {
    this.index = index
    this.roots = new Map()
  }
  async select(id, dir) {
    const files = new Map()
    for await (const handle of dir.values()) {
      if (handle.kind !== 'file') continue
      const path = key(handle.name)
      if (files.has(path)) throw Error('重名文件 '+path)
      files.set(path,handle)
    }
    const root = {id,files}
    this.roots.set(id,root)
    // A combined install can satisfy unassigned entries, never replace a separate selection.
    if (id !== 'mental-omega') {
      const other = id==='ra2'?'yuri':'ra2'
      if (this.roots.get(other)?.id===id) this.roots.delete(other)
      if (!this.roots.has(other) && this.index[other]?.required?.every(f=>files.has(f.path)))
        this.roots.set(other,root)
    }
  }
  handle(id, item) {
    return this.roots.get(id)?.files.get(item.path) ??
      (id==='mental-omega' && item.base ? this.roots.get('yuri')?.files.get(item.path) : undefined)
  }
  missing(id) {
    return this.index[id]?.required?.filter(f=>!this.handle(id,f)).map(f=>f.path) ?? []
  }
  async mount(id, signal) {
    const entries = [], objects = new Map()
    for (const item of this.index[id].required) {
      signal.throwIfAborted()
      const handle = this.handle(id,item)
      if (!handle) throw Error('缺少 '+item.path)
      let file
      try { file = await handle.getFile() }
      catch { throw Error('无法读取 '+item.path+'，请重新选择安装目录') }
      const hash = await crypto.subtle.digest('SHA-256',await file.arrayBuffer())
      const digest = Array.from(new Uint8Array(hash),b=>b.toString(16).padStart(2,'0')).join('')
      if (digest !== item.digest) throw Error('版本不匹配 '+item.path)
      if (!objects.has(digest)) objects.set(digest,file)
      entries.push([item.path,objects.get(digest)])
    }
    return entries
  }
}

async function request(url,signal) {
  const response = await fetch(url,{signal})
  if (!response.ok) throw Error('无法读取 '+url)
  return response
}

// A compatible opening module need not cover the guest load path.
// Only opt in after a separate restore test against this build.
export async function campaignModule(config,campaign,library) {
  const modules=config.campaignModules
  if(!modules || campaign?.game!==config.profile)return config.wasm
  let mission
  if(campaign.kind==='new')mission=campaign.mission
  if(campaign.kind==='load' && library && config.resumeMissions?.length){
    const {meta}=await library.read(campaign.save)
    if(meta.mode==='campaign' && config.resumeMissions.includes(meta.mission))mission=meta.mission
  }
  return mission && Object.hasOwn(modules,mission) ? modules[mission] : config.wasm
}

export async function launch({id,index,store,installations,signal,run,options,container,campaign,mods}) {
  const profile = index[id]
  if (!Object.hasOwn(titles,id) || !profile || profile.reason) throw Error(profile?.reason || '未部署')
  const audioContext = run.prepareAudio?.(signal)
  const config = await (await request(profile.config,signal)).json()
  signal.throwIfAborted()
  if (config.profile !== id || config.release !== profile.release) throw Error('版本索引不匹配')
  const prefetch=!installations && profile.workingSet && campaign?.kind==='new' && campaign.game===id &&
      profile.campaign?.includes(campaign.mission) && !navigator.connection?.saveData &&
      !(navigator.deviceMemory<8)
  const readRange=(url,start,size)=>fetch(url,{
    signal,headers:{Range:'bytes='+start+'-'+(start+size-1)}
  })
  const resources = installations ? installations.mount(id,signal) :
    rangeMounts(config.menu,store,readRange,prefetch)
  if (prefetch) {
    const url=new URL('campaign/'+campaign.mission+'.json',new URL(profile.config,document.baseURI))
    request(url,signal).then(r=>r.json()).then(scene=>{
      if (scene.mission===campaign.mission && scene.wasm===profile.workingSet)
        return warmCampaign(config.menu,resources,scene,signal)
    }).catch(()=>{}) // Optional hints. Normal demand reads report errors.
  }
  const game=id==='mental-omega'?'mo':id
  let library
  if (profile.saves) {
    if (config.saves?.build!==profile.saves.build || config.saves.content!==profile.saves.content ||
        config.saves.engine!==profile.saves.engine || config.saves.mod!==profile.saves.mod)
      throw Error('存档版本索引不匹配')
    library=new Saves(store,id,mods?await modProfile(profile,mods):profile)
  }
  const baseGame=!mods?.packs.some(p=>p.enabled) && !installations
  const opening=baseGame && campaign?.kind==='new' && campaign.game===id
  const wasm=baseGame ? await campaignModule(config,campaign,library) : config.wasm
  signal.throwIfAborted()
  const [module,entries,overlay,settings] = await Promise.all([
    request(wasm,signal).then(async response=>{
      const mime=response.headers.get('Content-Type')?.split(';')[0].trim()
      return mime==='application/wasm' && WebAssembly.compileStreaming ?
        WebAssembly.compileStreaming(response) : WebAssembly.compile(await response.arrayBuffer())
    }),
    resources,sessionFiles(store,game),preferences(store)
  ])
  if(opening && config.briefingMedia?.mission===campaign.mission) {
    const {archive}=config.briefingMedia
    entries.push(...rangeMounts(archive,store,readRange))
  } else delete config.briefingMedia
  const files = new Files(game,entries,overlay)
  if (mods) await mountMods(files,store,id,mods)
  if (library) {
    files.saves=library
    files.onSaveError=e=>{
      if (!signal.aborted) container.dispatchEvent(new CustomEvent('saveerror',{detail:e.message}))
    }
  }
  const current = runtimeOptions(settings,config)
  signal.throwIfAborted()
  await run({id,config,audioContext,module,files,signal,container,options,campaign,...current})
  return config
}
