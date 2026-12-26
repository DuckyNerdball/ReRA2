import {parseCompound} from './compound.mjs'
import {listMaps} from './maps.mjs'

const validName=name=>typeof name==='string' && /^[a-z0-9_-]{1,64}\.sav$/.test(name)
const maxSize=64<<20
const format='ReRA2-save-1'
async function digest(blob) {
  const bytes=await crypto.subtle.digest('SHA-256',await blob.arrayBuffer())
  return Array.from(new Uint8Array(bytes),x=>x.toString(16).padStart(2,'0')).join('')
}

// A preview is never proof that IPersistStream can restore a game.
export function preview(bytes) {
  const {streams}=parseCompound(bytes)
  function number(key) {
    const b=streams.get(key)?.data
    if (b?.length!==4) throw Error('缺少存档字段 '+key)
    return new DataView(b.buffer,b.byteOffset,4).getUint32(0,true)
  }
  const description=streams.get('Scenario Description')?.data
  const title=description && new TextDecoder('utf-16le').decode(description.subarray(0,512)).split('\0')[0]
  if (!streams.get('CONTENTS')?.size) throw Error('存档缺少游戏数据')
  return {title:title||'未知',mode:number('GameType')===0?'campaign':'skirmish',
    scenario:number('Scenario Number'),engine:number('Internal Version')}
}

// One atomic store.put publishes the manifest with the unmodified guest bytes.
// Length-prefixed UTF-8 avoids base64 expansion. The trailer covers both parts.
async function pack(meta,raw) {
  const header=new TextEncoder().encode(JSON.stringify(meta))
  if (header.length>16384) throw Error('存档清单过大')
  const length=new DataView(new ArrayBuffer(4))
  length.setUint32(0,header.length,true)
  const body=new Blob([length,header,raw])
  return new Blob([body,await digest(body)])
}

async function unpack(file) {
  if (!file || file.size<69 || file.size>maxSize+16452) throw Error('存档包大小无效')
  const body=file.slice(0,-64)
  if (await digest(body)!==await file.slice(-64).text()) throw Error('存档包校验失败')
  const n=new DataView(await body.slice(0,4).arrayBuffer()).getUint32(0,true)
  if (n>16384 || n+4>=body.size) throw Error('存档清单无效')
  const meta=JSON.parse(await body.slice(4,4+n).text())
  const raw=body.slice(4+n)
  if (meta?.format!==format || !validName(meta.name) || !Number.isSafeInteger(meta.saved) ||
      !Number.isFinite(new Date(meta.saved).getTime()) || meta.size!==raw.size ||
      raw.size>maxSize || meta.sha256!==await digest(raw)) throw Error('存档清单校验失败')
  const fields=preview(new Uint8Array(await raw.arrayBuffer()))
  for (const [field,value] of Object.entries(fields))
    if (meta[field]!==value) throw Error('存档信息不匹配')
  return {meta,raw}
}

const pending=new Map()
function exclusive(id,fn) {
  if (globalThis.navigator?.locks) return navigator.locks.request(id,fn)
  const task=(pending.get(id)??Promise.resolve()).then(fn)
  pending.set(id,task.catch(()=>{}))
  return task
}

export class Saves {
  constructor(store,game,{release,saves}) {
    if (!['ra2','yuri'].includes(game) || !release || !/^[a-f0-9]{64}$/.test(saves?.build) ||
        !/^[a-f0-9]{64}$/.test(saves.content)) throw Error('缺少存档版本标识')
    this.store=store
    this.engine=saves.engine
    this.info={game,release,build:saves.build,content:saves.content,mod:saves.mod??null}
    this.prefix='saves/'+game+'/'+saves.build+'/'
  }

  async check(meta) {
    const {game,release,build,content,mod}=this.info
    if (meta.game!==game) throw Error('存档入口不匹配，请切换游戏')
    if (this.engine!==undefined && meta.engine!==this.engine) throw Error('存档引擎版本不匹配')
    if (meta.mod!==mod) throw Error('请安装匹配版本的 Mod')
    if (meta.release!==release || meta.build!==build || meta.content!==content)
      throw Error('游戏版本或资源不匹配')
    if (meta.map) {
      const {path,sha256}=meta.map
      if (typeof path!=='string' || !/^[a-z0-9_-]{1,64}\.(mpr|yrm)$/.test(path) ||
          !path.endsWith(game==='ra2'?'.mpr':'.yrm')) throw Error('地图名称无效')
      const file=await this.store.get(game+'/'+path)
      if (!file || await digest(file)!==sha256) throw Error('请先导入匹配的地图 '+path)
    }
  }

  async read(name) {
    if (!validName(name)) throw Error('无效存档名')
    const file=await this.store.get(this.prefix+name)
    if (!file) throw Error('file missing')
    const {meta,raw}=await unpack(file)
    if (meta.name!==name) throw Error('存档名不匹配')
    await this.check(meta)
    return {meta,raw,file}
  }

  async list() {
    const rows=[]
    for (const k of await this.store.keys()) {
      if (!k.startsWith(this.prefix)) continue
      const name=k.slice(this.prefix.length)
      try { rows.push((await this.read(name)).meta) }
      catch (e) { rows.push({name,error:e.message}) }
    }
    return rows.sort((a,b)=>(b.saved??0)-(a.saved??0))
  }

  async commit(name,bytes,map=null) {
    if (!validName(name)) throw Error('无效存档名')
    const fields=preview(bytes)
    if (fields.mode==='skirmish' && !map) {
      const maps=await listMaps(this.store,this.info.game)
      const matches=maps.filter(m=>!m.error && (m.name===fields.title || m.path===fields.title))
      if (matches.length>1) throw Error('存在同名地图，无法确定存档依赖')
      if (matches.length) map={path:matches[0].path,sha256:matches[0].digest}
    }
    const raw=new Blob([bytes])
    const mission=fields.mode==='campaign' && /^(all|sov|trn)\d{2}[a-z](md)?\.sav$/.test(name)
      ?name.slice(0,-4)+'.map':null
    const meta={format,...this.info,...fields,name,mission,saved:Date.now(),size:raw.size,sha256:await digest(raw),
      map:fields.mode==='skirmish'?map:null}
    await this.check(meta)
    const file=await pack(meta,raw)
    await exclusive(this.prefix,()=>this.store.put(this.prefix+name,file))
  }

  async import(file) {
    const {meta,raw}=await unpack(file)
    await this.check(meta)
    return exclusive(this.prefix,async()=>{
      let name=meta.name
      const names=new Set(await this.store.keys())
      for (let i=2;names.has(this.prefix+name);i++) name=meta.name.slice(0,-4).slice(0,54)+'_'+i+'.sav'
      await this.store.put(this.prefix+name,await pack({...meta,name},raw))
      return name
    })
  }

}

// Only stage.py release renames are migratable. The config directory pins
// the program files. saves.build binds that hash to the release and assets.
export async function migrateSaves(store,game,priorProfile,nextProfile) {
  const result={compatible:false,migrated:0,skipped:0,errors:[]}
  if (!['ra2','yuri'].includes(game)) return result
  function pinned(profile) {
    const {release,config,saves}=profile??{}
    const match=typeof config==='string' && /^\.\/profiles\/(ra2|yuri)\/([0-9a-f]{64})\/config\.json$/.exec(config)
    if (!match || match[1]!==game || typeof release!=='string' ||
        !/^[a-zA-Z0-9][a-zA-Z0-9_-]{0,63}$/.test(release) ||
        saves?.engine!==(game==='ra2'?166092:178328) ||
        typeof saves.content!=='string' || !/^[0-9a-f]{64}$/.test(saves.content) ||
        typeof saves.build!=='string' || !/^[0-9a-f]{64}$/.test(saves.build) ||
        (saves.mod!=null && typeof saves.mod!=='string')) return
    return {program:match[2],library:new Saves(store,game,profile)}
  }
  const before=pinned(priorProfile),after=pinned(nextProfile)
  if (!before || !after || before.program!==after.program) return result
  const prior=before.library,next=after.library
  if (prior.info.release===next.info.release || prior.info.content!==next.info.content ||
      prior.info.mod!==next.info.mod || prior.prefix===next.prefix) return result
  for (const {program,library:{info}} of [before,after]) {
    const signature=await digest(new Blob([game+'/'+info.release+'/'+program+'/'+info.content]))
    if (signature!==info.build) return result
  }

  result.compatible=true
  // Use the same locks as commit/import, in a stable order for rollback.
  const [first,second]=[prior.prefix,next.prefix].sort()
  return exclusive(first,()=>exclusive(second,async()=>{
    for (const key of await store.keys()) {
      if (!key.startsWith(prior.prefix)) continue
      const name=key.slice(prior.prefix.length)
      if (!validName(name)) {
        result.errors.push({name,error:'无效存档名'})
        continue
      }
      const target=next.prefix+name
      if (await store.get(target)) {
        result.skipped++
        continue
      }
      let source
      try {
        source=await prior.read(name)
      } catch (e) {
        result.errors.push({name,error:e.message})
        continue
      }
      const meta={...source.meta,...next.info}
      const file=await pack(meta,source.raw)
      try {
        await store.put(target,file)
        const copy=await next.read(name)
        // read() validates the guest bytes against the declared digest.
        // Compare the complete header too, including mission and map.
        if (JSON.stringify(copy.meta)!==JSON.stringify(meta))
          throw Error('存档迁移校验失败')
      } catch (e) {
        // OPFS may have created an empty file before a failed write.
        try { await store.remove(target) } catch {}
        throw e
      }
      result.migrated++
    }
    return result
  }))
}
