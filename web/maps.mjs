// User maps are ordinary loose files. The guest keeps its own MIX / PKT catalog.
import {modes} from './battle-maps.mjs'
import {unpackMaps} from './map-pack.mjs'
const extensions={ra2:'.mpr',yuri:'.yrm',mo:'.map'}
export function extension(id) {
  if (!Object.hasOwn(extensions,id)) throw Error('未知版本')
  return extensions[id]
}
// Store one canonical loose file per map, never a package or campaign override.
export function importExtensions(id) {
  if(id==='ra2')return ['.mpr','.map','.mmx']
  if(id==='yuri')return ['.yrm','.mpr','.map','.mmx','.yro']
  return [extension(id)]
}
export function customModes(game,info){
  if(info.error || info.requiresYuri)return []
  if(game==='mental-omega')return info.tags.includes('standard')?['Standard']:[]
  return modes.filter(([mode,,,tag])=>info.tags.includes(tag) && (mode!==9 || game==='yuri')).map(([mode])=>mode)
}
function requireMap(ok) {
  if (!ok) throw Error('地图数据损坏或不完整')
}

// Decode one independently framed LZO1X block. Copies may overlap.
function unpack(src,out) {
  let i=0,j=0,state=0
  function byte() {
    requireMap(i<src.length)
    return src[i++]
  }
  function literals(n) {
    requireMap(i+n<=src.length && j+n<=out.length)
    out.set(src.subarray(i,i+n),j)
    i+=n
    j+=n
    state=Math.min(n,4)
  }
  function length(n,mask) {
    if (n) return n
    let b
    while (!(b=byte())) n+=255
    return n+mask+b
  }
  if (src[0]>17) literals(byte()-17)
  while (true) {
    const op=byte()
    let distance,count,tail
    if (op<16 && !state) {
      literals(length(op,15)+3)
      continue
    }
    if (op>=64) {
      distance=1+((op>>2)&7)+(byte()<<3)
      count=(op>>5)+1
      tail=op&3
    } else if (op>=16) {
      const mask=op>=32?31:7
      count=length(op&mask,mask)+2
      const pair=byte()+(byte()<<8)
      tail=pair&3
      distance=pair>>2
      if (op>=32) distance++
      else {
        distance+=(op&8)<<11
        if (!distance) {
          requireMap(count===3 && i===src.length && j===out.length)
          return
        }
        distance+=16384
      }
    } else {
      distance=1+(op>>2)+(byte()<<2)+(state===4?2048:0)
      count=state===4?3:2
      tail=op&3
    }
    requireMap(distance<=j && j+count<=out.length)
    while (count--) { out[j]=out[j-distance]; j++ }
    literals(tail)
  }
}

function blocks(section,size,keep=false) {
  requireMap(section?.size)
  const parts=[]
  for (let i=1;i<=section.size;i++) {
    const part=section.get(String(i))
    requireMap(part)
    parts.push(part)
  }
  const bytes=Uint8Array.from(atob(parts.join('')),c=>c.charCodeAt(0))
  const view=new DataView(bytes.buffer)
  const result=new Uint8Array(size)
  let i=0,j=0
  while (i<bytes.length) {
    requireMap(i+4<=bytes.length)
    const n=view.getUint16(i,true),m=view.getUint16(i+2,true)
    i+=4
    requireMap(m>0 && m<=8192 && j+m<=size && i+n<=bytes.length)
    unpack(bytes.subarray(i,i+n),result.subarray(j,j+m))
    i+=n
    j+=m
  }
  if (keep) requireMap(j===size)
  else requireMap(j>=11 && (j%11===0 || j%11===4))
  return result
}

function dimensions(section) {
  const values=section?.get('size')?.split(',').map(Number)
  requireMap(values?.length===4 && values.every(Number.isInteger))
  const [x,y,w,h]=values
  requireMap(!x && !y && w>0 && h>0 && w<=1024 && h<=1024)
  return [w,h]
}

// Check object identifiers only where a map actually places objects. Names
// in comments, display strings and unused rules overrides are not dependencies.
const yuriObjects={
  units:new Set(`AMBU BCAB BFRT BSUB CAOS CBLC CIVP DDBX DISK DOLY FTRK JEEP MIND
    PCV ROBO SCHD SCHP SMIN SMON TELE UTNK YCAB YDUM YHVR YTNK`.split(/\s+/)),
  infantry:new Set(`ARND BORIS BRUTE CAML CLNT DNOA DNOB EINS GGI INIT LUNR MUMY RMNV
    SLAV STLN VIRUS WWLF YADOG YDOG YENGINEER`.split(/\s+/)),
  structures:new Set(`CABARR01 CABARR02 CABUNK03 CABUNK04 CAEAST01 CAEAST02 CAEGYP01 CAEGYP02 CAEGYP03 CAEGYP04 CAEGYP05 CAEGYP06 CALA01
    CALA02 CALA03 CALA04 CALA05 CALA06 CALA07 CALA08 CALA09 CALA10 CALA11 CALA12 CALA13 CALA14
    CALA15 CALOND01 CALOND02 CALOND03 CALOND04 CALOND05 CALOND06 CALUNR01 CALUNR02 CAMACH CAMOON01 CAMORR01 CAMORR02
    CAMORR03 CAMORR04 CAMORR05 CAMORR06 CAMORR07 CAMORR08 CAMORR09 CAMORR10 CAPARK04 CAPARK05 CAPARK06 CAPOWR CASANF01
    CASANF02 CASANF03 CASANF04 CASANF05 CASANF06 CASANF07 CASANF08 CASANF09 CASANF10 CASANF11 CASANF12 CASANF13 CASANF14
    CASANF15 CASANF16 CASANF17 CASANF18 CASEAT01 CASEAT02 CASIN03E CASIN03S CASLAB CASYDN01 CASYDN02 CASYDN03 CATIME
    CATIME01 CATIME02 CATRAN01 CATRAN02 CATRAN03 CAURB01 CAURB02 CAURB03 GAFWLL GAROBO NABNKR NAINDP
    NATBNK YABRCK YACNST YACOMD YADEPT YAGGUN YAGNTC YAGRND YAPOWR YAPPET YAPPPT YAPSYT YAREFN
    YAROCK YATECH YAWEAP YAYARD`.split(/\s+/)),
  aircraft:new Set(`BPLN CMISL SPYP`.split(/\s+/))
}
const retailHouses=new Set('AMERICANS ALLIANCE FRENCH GERMANS BRITISH AFRICANS ARABS CONFEDERATION RUSSIANS YURICOUNTRY'.split(' '))
const omegaHouses=new Set('UNITEDSTATES EUROPEANS PACIFIC USSR LATIN CHINESE PSICORPS SCORPIONCELL HEADQUATERS GUILD1 GUILD2 GUILD3'.split(' '))
const omegaObjects=new Set('FACNST FAPOWR FABARR FAWEAP FAREFN FAYARD FATECH FABTRC FABLST FAFILD FAINHI YARAIL YAHADE YAVULT'.split(' '))

export function parseMap(id,text,preview=false) {
  extension(id)
  requireMap(!text.includes('\0'))
  const sections=new Map()
  let current,section,requiresYuri=false
  for (const raw of text.split(/\r?\n/)) {
    const line=raw.split(';',1)[0].trim()
    if (line.startsWith('[')) {
      section=line.slice(1,-1).trim().toLowerCase()
      current=null
      if (!['basic','map','waypoints','isomappack5','preview','previewpack','digest'].includes(section)) continue
      requireMap(line.endsWith(']') && !sections.has(section))
      sections.set(section,current=new Map())
    } else if (line && /^(triggers|structures|units|infantry|aircraft)$/.test(section) && line.includes('=')) {
      const [owner,type]=line.slice(line.indexOf('=')+1).split(',',2).map(v=>v.trim().toUpperCase())
      const placed=section!=='triggers'
      if(id==='ra2' && (owner==='YURICOUNTRY' || (placed && yuriObjects[section].has(type))))
        throw Error('地图需要尤里的复仇')
      if(id!=='mo' && (omegaHouses.has(owner) || (placed && omegaObjects.has(type))))
        throw Error('地图需要心灵终结')
      // MO 3.3.6 aborts when resolving this retail trigger owner.
      if(id==='mo' && section==='triggers' && retailHouses.has(owner))requiresYuri=true
    } else if (line && current) {
      const pos=line.indexOf('=')
      const key=line.slice(0,pos).trim().toLowerCase()
      requireMap(pos>0 && !current.has(key))
      current.set(key,line.slice(pos+1).trim())
    }
  }
  const basic=sections.get('basic'),map=sections.get('map')
  if (!/^(1|yes|true)$/i.test(basic?.get('multiplayeronly'))) throw Error('需要多人遭遇战地图')
  const theater=map?.get('theater')?.toUpperCase()
  if (!['TEMPERATE','SNOW','URBAN',...(id!=='ra2'?['NEWURBAN','DESERT','LUNAR']:[])].includes(theater))
    throw Error('该版本不支持此地形')
  const [w,h]=dimensions(map)
  requireMap(w+h<=512)
  const starts=[],points=sections.get('waypoints')
  for (let i=0;i<8;i++) {
    const value=points?.get(String(i))
    if (value===undefined) continue
    const x=value%1000,y=Math.floor(value/1000)
    const u=x-y+w-1,v=x+y-w-1
    if (!/^\d+$/.test(value) || i!==starts.length || u<0 || u>=2*w || v<0 || v>=2*h ||
        starts.some(p=>p.u===u && p.v===v)) throw Error('出生点缺号、重叠或越界')
    starts.push({u,v})
  }
  function players(key,fallback) {
    const singular=basic.get(key),plural=basic.get(key+'s')
    if (singular!==undefined && plural!==undefined && Number(singular)!==Number(plural))
      throw Error('地图人数设置冲突')
    return Number(plural??singular??fallback)
  }
  const max=players('maxplayer',starts.length)
  const min=players('minplayer',2)
  if (!(Number.isInteger(max) && Number.isInteger(min) && min>=1 && max>=Math.max(2,min) &&
      max<=starts.length)) throw Error('人数与出生点不符')
  blocks(sections.get('isomappack5'),(2*w-1)*h*11+4)
  const tags=(basic.get('gamemode')||'standard').toLowerCase().split(',').map(tag=>tag.trim())
  const info={name:basic.get('name'),theater,w,h,starts:starts.slice(0,max),min,max,tags}
  if(requiresYuri)info.requiresYuri=true
  if (!sections.get('digest')?.get('1')) {
    info.warning=id==='ra2'?'缺少 Digest 段，游戏可能无法列出此地图':'缺少 Digest 段，游戏中可能显示为 No Name'
  }
  if (preview && sections.has('previewpack')) {
    const [width,height]=dimensions(sections.get('preview'))
    info.preview={width,height,rgb:blocks(sections.get('previewpack'),width*height*3,true)}
  }
  return info
}

export function checkPlayers(id,map,players) {
  extension(id)
  if (players.length<Math.max(2,map.min) || players.length>map.max) throw Error('人数超限')
  const taken=new Set()
  for (const {side,start} of players) {
    if (!['random','allies','soviet',...(id==='yuri'?['yuri']:id==='mo'?['epsilon','foehn']:[])].includes(side)) throw Error('阵营不兼容')
    if (start==null) continue
    if (!Number.isInteger(start) || start<0 || start>=map.max || taken.has(start)) throw Error('出生点无效')
    taken.add(start)
  }
}

// Only retain metadata. Reading the content hash before lookup also detects
// replacements made outside this tab. A reload discards all parser state.
const catalog=new Map()
export async function inspect(id,file,preview) {
  if (!file.size || file.size>8*1024*1024) throw Error('地图为空或超过 8 MiB')
  const data=await file.arrayBuffer()
  const digest=Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',data)),
    b=>b.toString(16).padStart(2,'0')).join('')
  const key=id+':1:'+digest
  if (!preview && catalog.has(key)) return structuredClone(catalog.get(key))
  const info=parseMap(id,new TextDecoder('windows-1252').decode(data),preview)
  const {preview:thumbnail,...metadata}=info
  if (catalog.size>=256) catalog.delete(catalog.keys().next().value)
  catalog.set(key,structuredClone({...metadata,digest}))
  return {...info,digest}
}

export async function listMaps(store,id) {
  const prefix=id+'/',ext=extension(id),rows=[]
  for (const k of (await store.keys()).sort()) {
    if (!k.startsWith(prefix) || !k.endsWith(ext)) continue
    const path=k.slice(prefix.length)
    if (path.includes('/')) continue
    try { rows.push({path,...await inspect(id,await store.get(k),false)}) }
    catch (e) { rows.push({path,error:e.message}) }
  }
  return rows
}

const pending=new Map()
function exclusive(id,fn) {
  const locks=globalThis.navigator?.locks
  if (locks) return locks.request('maps:'+id,fn)
  const task=(pending.get(id)??Promise.resolve()).then(fn)
  pending.set(id,task.catch(()=>{}))
  return task
}

export function importMaps(store,id,files) {
  const ext=extension(id)
  return exclusive(id,async()=>{
    const rows=await listMaps(store,id),results=[]
    async function add(file,stemName,name){
      try {
        const info=await inspect(id,file,true)
        const same=rows.find(row=>row.digest===info.digest)
        if (same) throw Error('已存在 '+same.path)
        const stem=stemName.toLowerCase().replace(/[^a-z0-9_-]+/g,'_').slice(0,36) || 'map'
        let path=stem+ext
        // The pinned YR installation contains game.yrm at its root.
        for (let i=2;path==='game.yrm' || rows.some(row=>row.path===path);i++) path=stem+'_'+i+ext
        const key=id+'/'+path
        try { await store.put(key,file) }
        catch (error) {
          // OPFS may leave a newly created empty entry when a write runs out of space.
          if ((await store.get(key))?.size===0) await store.remove(key)
          throw error
        }
        rows.push({path,digest:info.digest})
        results.push({name,path})
      } catch (e) { results.push({name,error:e.message}) }
    }
    for (const file of files) {
      const name=file.name
      try {
        const suffix=importExtensions(id).find(s=>name.toLowerCase().endsWith(s))
        if (!suffix || /[\\/]/.test(name)) throw Error('请选择 '+importExtensions(id).join(' / ')+' 地图')
        if(suffix==='.mmx'||suffix==='.yro'){
          for(const row of await unpackMaps(file)){
            const label=name+' / '+row.name
            if(row.error)results.push({name:label,error:row.error})
            else await add(row.file,row.name,label)
          }
        }else await add(file,name.slice(0,-suffix.length),name)
      }catch(e){results.push({name,error:e.message})}
    }
    return results
  })
}

export function mapAction(store,id,row,remove=false) {
  const ext=extension(id)
  if (!row.path.endsWith(ext) || /[\\/]/.test(row.path)) throw Error('无效地图路径')
  return exclusive(id,async()=>{
    const key=id+'/'+row.path
    const file=await store.get(key)
    if(!file)throw Error('地图已更改，请刷新')
    let info
    try { info=await inspect(id,file,!remove) }
    catch(e) {
      if (!file || !row.error || !remove || e.message!==row.error) throw e
    }
    if (info?.digest!==row.digest) throw Error('地图已更改，请刷新')
    // Launch from the same snapshot whose digest was checked above.
    if (!remove) return {...info,file}
    await store.remove(key)
  })
}
