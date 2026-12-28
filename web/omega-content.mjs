// Local 3.3.0 + 3.3.6 content only. No Windows clients, plugins, or personal
// configuration files enter the virtual filesystem. The caller supplies Ares.
import {Files, key, sessionFiles} from './files.mjs'
import {mapAction} from './maps.mjs'

const game='mental-omega'
const inherited=['ra2.tlb','blowfish.tlb','language.mix','langmd.mix','ra2.mix','ra2md.mix']
const archives=['expandmo95.mix','expandmo96.mix','expandmo97.mix','expandmo99.mix',
  'mapsmo03.mix','movmo03.mix','multimo.mix']
const allowed=/^(?:version|resources\/gameoptions\.ini|ini\/(?:battleclient|mentalomegamaps)\.ini|ini\/(?:game options|map code)\/[\w -]+\.ini|mapsmo\/[\w -]+\/[\w -]+\.map)$/
const csv=value=>value.split(',').map(v=>v.trim())
const enabled=v=>/^(?:yes|true|1)$/i.test(v)
const integer=(value,max)=>{
  if(!Number.isInteger(value)||value<0||value>max)throw Error('Invalid Mental Omega configuration')
  return value
}

export async function collect(source,signal,onlyYuri=false){
  const result=new Map()
  async function add(path,file){
    signal?.throwIfAborted()
    if(path.split(/[\\/]/).includes('..'))throw Error('Invalid installation path')
    const name=key(path)
    if(onlyYuri?!inherited.includes(name):!archives.includes(name)&&!allowed.test(name))return
    if(result.has(name))throw Error('Duplicate installation file '+name)
    result.set(name,file)
  }
  async function scan(dir,prefix=''){
    for await(const entry of dir.values()){
      signal?.throwIfAborted()
      const path=prefix+entry.name
      if(entry.kind==='file')await add(path,entry)
      else if(!onlyYuri && /^(?:resources|ini|ini\/(?:game options|map code)|mapsmo(?:\/[\w -]+)?)$/i.test(path))
        await scan(entry,path+'/')
    }
  }
  if(source?.kind==='directory')await scan(source)
  else for await(const [path,file] of source)await add(path,file)
  return result
}

async function read(files,path,signal){
  signal?.throwIfAborted()
  const entry=files.get(key(path))
  const file=entry?.getFile?await entry.getFile():entry
  if(!file?.size||!file.slice)throw Error('Missing Mental Omega resource '+path)
  return file
}

// Preserve original code page, comments, duplicate keys and numbered map packs.
// Parse control INIs separately from payloads. Never decode then UTF-8 encode maps.
async function text(file){
  if(file.size>16*1024*1024)throw Error('Oversized Mental Omega INI')
  const bytes=new Uint8Array(await file.arrayBuffer())
  let raw=''
  for(let i=0;i<bytes.length;i+=8192)raw+=String.fromCharCode(...bytes.subarray(i,i+8192))
  return raw
}
function sections(raw){
  const result=new Map()
  let current
  for(const line of raw.split(/\r?\n/)){
    const s=line.split(';',1)[0].trim(),heading=/^\[([^\]]+)\]/.exec(s)
    if(heading){
      const name=heading[1].toUpperCase()
      current=result.get(name)??Object.create(null)
      result.set(name,current)
    }else if(current && s.includes('=')){
      const at=s.indexOf('=')
      current[s.slice(0,at).trim()]=s.slice(at+1).trim()
    }
  }
  return result
}
function ini(rows){
  return new Blob([Object.entries(rows).map(([name,values])=>'['+name+']\r\n'+
    Object.entries(values).map(([k,v])=>k+'='+v+'\r\n').join('')).join('\r\n')])
}

function mergeMap(raw,overrides){
  const result=[]
  let fields
  function flush(){
    if(fields)for(const [name,value] of fields.values())result.push(name+'='+value)
  }
  for(const line of raw.split(/\r?\n/)){
    const section=/^\s*\[([^\]]+)\]/.exec(line)
    if(section){
      flush()
      const name=section[1].toUpperCase()
      fields=overrides.get(name)
      overrides.delete(name)
    }
    if(!fields || !line.includes('=') || !fields.has(line.split('=',1)[0].trim().toLowerCase()))result.push(line)
  }
  flush()
  for(const [name,values] of overrides){
    result.push('['+name+']')
    fields=values
    flush()
  }
  const merged=result.join('\r\n'),bytes=new Uint8Array(merged.length)
  for(let i=0;i<merged.length;i++)bytes[i]=merged.charCodeAt(i)
  return new Blob([bytes])
}

async function skirmish(data,modes,options,map,mode,choice,speed,signal){
  if(!map?.modes.includes(mode))throw Error('Unsupported Mental Omega map or mode')
  const rules=modes.get(mode.toUpperCase()),info=map.file?{MinPlayers:map.min}:modes.get(map.id)
  if((enabled(rules.MultiplayerOnly)||enabled(info.MultiplayerOnly)) && !choice.online)throw Error('Multiplayer only')
  const scripted=enabled(info.IsCoopMission)
  const roster=choice.players??[{country:0,color:6},{country:3,color:1,ai:1}]
  const minimum=Math.max(scripted||map.file||choice.online?1:2,+info.MinPlayers,+(rules.MinPlayersOverride??0))
  if(!Array.isArray(roster)||roster.length<minimum || roster.length>map.capacity)throw Error('Invalid player count')
  const players=roster.map(({country,color,ai,team=-1,position=-1})=>({country,color,ai,team,position}))
  if(scripted){
    const allowed=(max,exclude)=>Array.from({length:max},(_,i)=>i).filter(i=>!csv(exclude??'').includes(String(i)))
    const sides=allowed(12,info.DisallowedPlayerSides),colors=allowed(13,info.DisallowedPlayerColors)
    const used=new Set()
    for(const [i,p] of players.entries()){
      if(!sides.includes(p.country))p.country=sides[0]
      if(!colors.includes(p.color)||used.has(p.color))p.color=colors.find(c=>!used.has(c))
      used.add(p.color)
      p.team=0
      p.position=i
    }
    for(let i=0;info['EnemyHouse'+i];i++){
      const [country,color,position]=csv(info['EnemyHouse'+i]).map(Number)
      players.push({country,color,position,team:1,ai:integer(+rules.CoopDifficultyLevel,2)})
    }
    if(players.length===roster.length || players.length>8)throw Error('Invalid scripted houses')
  }
  const colors=new Set()
  const settings={Scenario:'spawnmap.ini',SinglePlayerMode:'No',AIPlayers:players.length-1,
    ...options.get('FORCEDSPAWNINIOPTIONS')}
  const rows={Settings:settings,HouseCountries:{},HouseColors:{},HouseHandicaps:{}}
  for(const [i,player] of players.entries()){
    if(i<roster.length && colors.has(player.color))throw Error('Duplicate player color')
    colors.add(player.color)
    rows.HouseCountries['Multi'+(i+1)]=integer(player.country,11)
    rows.HouseColors['Multi'+(i+1)]=integer(player.color,12)
    if(i)rows.HouseHandicaps['Multi'+(i+1)]=integer(player.ai,2)
    else Object.assign(settings,{Side:player.country,Color:player.color})
  }
  const forced={...modes.get(rules.ForcedOptions?.toUpperCase()),...modes.get(info.ForcedOptions?.toUpperCase())}
  const code=['ini/map code/'+mode+'.ini']
  const lobby=options.get('SKIRMISHLOBBY')
  const switches={ShortGame:choice.shortGame,Crates:choice.crates,MCVRedeploy:choice.redeploy}
  for(const name of csv(lobby.CheckBoxes)){
    const field=options.get(name.toUpperCase())
    const checked=enabled(forced[name]??switches[field.SpawnIniOption]??field.Checked)
    settings[field.SpawnIniOption]=checked?'Yes':'No'
    if(checked && field.CustomIniPath)code.push(field.CustomIniPath)
  }
  for(const name of csv(lobby.DropDowns)){
    const field=options.get(name.toUpperCase()),items=csv(field.Items)
    const value={UnitCount:choice.units,Credits:choice.credits}[field.SpawnIniOption]
    if(value!==undefined && !Object.hasOwn(forced,name)){
      settings[field.SpawnIniOption]=integer(value,field.SpawnIniOption==='Credits'?50000:50)
      continue
    }
    const selected=field.SpawnIniOption==='GameSpeed'?6-speed:
      name==='cmbSuperweapons'&&choice.superWeapons!==undefined?(choice.superWeapons?0:2):field.DefaultIndex
    const index=integer(+(forced[name]??selected),items.length-1)
    if(field.DataWriteMode==='MapCode')code.push(items[index])
    else settings[field.SpawnIniOption]=field.DataWriteMode==='Index'?index:items[index]
  }
  Object.assign(settings,modes.get(mode.toUpperCase()+'FORCEDSPAWNINIOPTIONS'))
  const overrides=new Map()
  for(const path of code){
    if(!/^ini[\\/](?:map code|game options)[\\/][\w -]+\.ini$/i.test(path))throw Error('Invalid MO map code')
    for(const [name,values] of sections(await text(await read(data,path,signal)))){
      const fields=overrides.get(name)??new Map()
      for(const entry of Object.entries(values))fields.set(entry[0].toLowerCase(),entry)
      overrides.set(name,fields)
    }
  }
  const original=map.file??await read(data,map.path,signal)
  const effective={players,credits:+settings.Credits,units:+(info.UnitCount??settings.UnitCount),
    shortGame:enabled(settings.ShortGame),redeploy:enabled(settings.MCVRedeploy),crates:enabled(settings.Crates),
    superWeapons:!code.some(path=>/SWNone\.ini$/i.test(path))}
  if(!Number.isInteger(effective.credits)||!Number.isInteger(effective.units))throw Error('Invalid starting resources')
  const raw=await text(original)
  if(!/^\[Map\]/im.test(raw)||!/^\[Basic\]/im.test(raw))throw Error('Invalid Mental Omega map')
  return {mounts:[['spawnmap.ini',mergeMap(raw,overrides)],['spawn.ini',ini(rows)]],effective}
}

// The engine opens the same archive under two names, with independent
// handles. Share immutable pages across seeks instead of sending each small
// read through the browser's Blob IPC. Network range mounts already cache.
export function archiveReader(signal) {
  const pages=new Map(), block=128*1024
  // One LRU across archives and handles. Keep a smaller budget on phones.
  const limit=(globalThis.navigator?.deviceMemory<8 ? 96 : 192)*1024*1024/block
  return (name,file)=>{
    if(!name.endsWith('.mix') || !(file instanceof Blob))return file
    function page(at){
      const id=name+'/'+at
      let job=pages.get(id)
      if(job)pages.delete(id)
      else job=file.slice(at,at+block).arrayBuffer().then(bytes=>new Uint8Array(bytes))
      pages.set(id,job)
      if(pages.size>limit)pages.delete(pages.keys().next().value)
      return job
    }
    return {size:file.size,slice(start=0,end=file.size){
      const stop=Math.min(end,file.size)
      if(stop-start>block*2)return file.slice(start,stop)
      return {size:Math.max(0,stop-start),async arrayBuffer(){
        signal?.throwIfAborted()
        const bytes=new Uint8Array(this.size)
        for(let pos=start;pos<stop;){
          const at=pos-pos%block
          const part=await page(at)
          if(part.length!==Math.min(block,file.size-at))throw Error('Incomplete MO archive')
          bytes.set(part.subarray(pos-at,stop-at),pos-start)
          pos=at+block
        }
        return bytes.buffer
      }}
    }}
  }
}

export async function omegaContent({base,patch,yuri,signal,merged=false}){
  const [original,update,retail]=await Promise.all([
    collect(base,signal),collect(patch,signal),collect(yuri,signal,true)])
  async function parse(files,path){return sections(await text(await read(files,path,signal)))}
  if((!merged && (await parse(original,'version')).get('DTA')?.Version!=='MO 3.3.0')||
     (await parse(update,'version')).get('DTA')?.Version!=='3.3.6')throw Error('Expected MO 3.3.0 and 3.3.6 patch')
  const data=new Map([...original,...update])
  const cached=archiveReader(signal)
  const mounts=await Promise.all([...inherited,...archives].map(async path=>{
    const source=inherited.includes(path)?retail:['expandmo97.mix','expandmo99.mix'].includes(path)?update:data
    const file=await read(source,path,signal)
    return [path,source===retail?file:cached(path,file)]
  }))
  for(const [name,file] of [...mounts]){
    if(archives.includes(name))mounts.push([name.replace("mo","md"),file])
  }
  const battle=await parse(update,'ini/battleclient.ini')
  const catalog=await parse(update,'ini/mentalomegamaps.ini')
  const options=await parse(update,'resources/gameoptions.ini')
  const missions=[]
  for(const name of Object.values(battle.get('BATTLES'))){
    const id=name.toUpperCase(),entry=battle.get(id)
    if(!entry?.Scenario)continue
    if(!/^[\w-]+\.map$/i.test(entry.Scenario))throw Error('Invalid MO scenario')
    missions.push(Object.freeze({id,scenario:entry.Scenario.toLowerCase(),side:entry.SideName,
      name:entry.Description,act:+entry.Act}))
  }
  const modes=Object.freeze(Object.values(catalog.get('GAMEMODES')))
  const listed=new Set(Object.values(catalog.get('MULTIMAPS')).map(s=>s.toUpperCase()))
  // Preserve section order to match tools/briefings.py and the existing menu.
  const maps=[]
  for(const [id,row] of catalog){
    if(!listed.has(id))continue
    const path=key(id+'.map')
    if(!data.has(path))throw Error('Missing Mental Omega map '+path)
    maps.push(Object.freeze({id,path,name:row.Description,capacity:integer(+row.MaxPlayers,8),
      modes:Object.freeze(csv(row.GameModes))}))
  }
  if(maps.length!==listed.size || !missions.length)throw Error('Incomplete MO catalog')
  async function prepare(choice,store){
    signal?.throwIfAborted()
    const speed=integer(choice.speed??4,6)
    const campaign={game,kind:choice.kind,speed}
    let extra,scenario
    if(choice.kind==='new'){
      const entry=missions.find(m=>m.id===choice.mission || m.scenario===choice.mission)
      if(!entry)throw Error('Unknown Mental Omega mission')
      const row=battle.get(entry.id),difficulty=integer(choice.difficulty??1,2)
      scenario=entry.scenario
      Object.assign(campaign,{mission:scenario,side:entry.side,difficulty})
      const config=ini({Battles:{1:'ALL1'},ALL1:{CD:row.CD,Scenario:row.Scenario,
        FinalMovie:row.FinalMovie??'',Description:row.Summary,BuildOffAlly:row.BuildOffAlly}})
      extra=[['battlemd.ini',config],['battlemo.ini',config],['spawn.ini',ini({Settings:{
        SinglePlayerMode:'Yes',Scenario:row.Scenario,Side:row.Side,BuildOffAlly:row.BuildOffAlly,
        DifficultyModeHuman:difficulty,DifficultyModeComputer:2-difficulty,GameSpeed:6-speed}})]]
    }else if(choice.kind==='skirmish'){
      const mode=choice.mode??'Standard'
      let map
      if(choice.custom){
        if((choice.online && !choice.mapFile) || mode!=='Standard')throw Error('Custom MO maps require verified Standard skirmish')
        const {path,digest}=choice.custom
        const {file,min,max,requiresYuri,tags}=await mapAction(store,'mo',{path,digest})
        if(!tags.includes('standard'))throw Error('This map does not support Standard skirmish')
        if(requiresYuri)throw Error("This map uses a Yuri's Revenge trigger unavailable in Mental Omega")
        map={file,path,min,capacity:max,modes:['Standard']}
        campaign.custom={path,digest}
      }else{
        campaign.map=integer(choice.map,maps.length-1)
        map=maps[campaign.map]
      }
      scenario=map.path
      campaign.mode=mode
      const setup=await skirmish(data,catalog,options,map,mode,choice,speed,signal)
      extra=setup.mounts
      Object.assign(campaign,setup.effective)
    }else throw Error('Unsupported Mental Omega request')
    const files=new Files('mo',[...mounts,...extra],await sessionFiles(store,'mo'))
    files.modPaths=new Set(extra.map(([path])=>path))
    signal?.throwIfAborted()
    return {files,campaign,scenario}
  }
  return {missions:Object.freeze(missions),maps:Object.freeze(maps),modes,prepare}
}
