import {virtualKey} from './hotkeys.mjs'
import {defaults} from './launcher.mjs'

// Preserve arbitrary bytes in legacy Chinese INIs. Only ASCII settings change.
export function engineIni(bytes,{speed,scroll,resolution}) {
  const [ScreenWidth,ScreenHeight]=resolution.split('x')
  // Westwood delay indices run from fastest (0) to slowest (6).
  const GameSpeed=6-speed
  const sections={
    options:{GameSpeed,ScrollRate:6-scroll},
    skirmish:{GameSpeed},
    video:{ScreenWidth,ScreenHeight},
    // Apply the user's gains once, downstream of per-sound attenuation.
    audio:{SoundVolume:'1.000000',VoiceVolume:'1.000000',ScoreVolume:'1.000000',InGameMusic:'yes'}
  }
  let text=''
  for(let i=0;i<bytes.length;i+=8192) text+=String.fromCharCode(...bytes.subarray(i,i+8192))
  const lines=text.split(/\r?\n/)
  for(const [section,values] of Object.entries(sections)) {
    let start=lines.findIndex(line=>line.trim().toLowerCase()==='['+section+']')
    if(start<0) start=lines.push('['+section+']')-1
    let end=start+1
    while(end<lines.length && !/^\s*\[/.test(lines[end])) end++
    for(const [name,value] of Object.entries(values)) {
      let found=false
      for(let i=start+1;i<end;i++) {
        if(lines[i].split('=',1)[0].trim().toLowerCase()!==name.toLowerCase()) continue
        lines[i]=name+'='+value
        found=true
      }
      if(!found) lines.splice(end++,0,name+'='+value)
    }
  }
  if(lines.at(-1)) lines.push('')
  return Uint8Array.from(lines.join('\r\n'),ch=>ch.charCodeAt(0))
}

export async function prepareEngine(files,settings,signal) {
  // Only the per-launch mount changes. The pinned loose strings are English,
  // and the retail language archives contain the Traditional Chinese tables.
  if (settings.language==='zh-CN') {
    if (files.prefix==='ra2/' && !files.modPaths?.has('ra2.csf') && files.base.has('language.mix')) files.base.delete('ra2.csf')
    if (files.prefix==='yuri/' && !files.modPaths?.has('ra2md.csf') && files.base.has('langmd.mix')) files.base.delete('ra2md.csf')
  }
  const path=files.prefix==='ra2/'?'ra2.ini':'ra2md.ini'
  const key=files.prefix+path
  const file=await files.store.get(key) ?? files.base.get(path)
  if(file && file.size>1024*1024) throw Error('游戏配置文件过大')
  // A staged package excludes personal settings. Supply a clean first-run profile.
  const bytes=file ? new Uint8Array(await file.arrayBuffer()) : new TextEncoder().encode(
    '[Intro]\r\nPlay=no\r\n[Options]\r\n[Video]\r\nVideoBackBuffer=no\r\n[Audio]\r\n[MultiPlayer]\r\nWOLLimitResolution=no\r\n[Skirmish]\r\n')
  signal.throwIfAborted()
  await files.store.put(key,new Blob([engineIni(bytes,settings)]))
}

// Complete the permutation so a displaced shortcut stays accessible on
// the vacated key. Keep modifiers intact and never translate dialog text.
export function keyMap(keys) {
  const map=new Map()
  for(const [action,key] of Object.entries(defaults.keys))
    if(keys[action]!==key)map.set(virtualKey(keys[action]),virtualKey(key))
  const targets=new Set(map.values())
  for(const code of Array.from(map.keys())) {
    if(targets.has(code)) continue
    let end=code
    while(map.has(end)) end=map.get(end)
    map.set(end,code)
  }
  return map
}

// The mixer uses identical looping DirectSound buffers for effects and
// music. Track the first data read after a theme WAV header per file.
// Streaming refills must not label an unrelated sound as music.
export function themeRead(file,data,thread) {
  if(data.length>=12 && String.fromCharCode(...data.subarray(0,4))==='RIFF' &&
      String.fromCharCode(...data.subarray(8,12))==='WAVE') file.themeHeader=true
  if(file.themeHeader && data.length>256) {
    file.themeHeader=false
    thread.themePending=true
  }
}
