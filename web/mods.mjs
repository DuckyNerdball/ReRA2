// Local loose files overlay one pinned game, in increasing priority order.
// The engine is still responsible for entries inside MIX archives.
const sha=/^[a-f0-9]{64}$/
const root=game=>'mods/'+game+'/'
async function hash(blob) {
  const bytes=await crypto.subtle.digest('SHA-256',await blob.arrayBuffer())
  return Array.from(new Uint8Array(bytes),n=>n.toString(16).padStart(2,'0')).join('')
}
const fingerprint=value=>hash(new Blob([JSON.stringify(value)]))

function resource(game,path,size) {
  if(!/^[a-z0-9_][a-z0-9_. -]{0,110}\.(ini|mix|shp|vxl|hva|pal|pcx|csf|tmp|sno|tem|urb|des|lun|ubn|vpl|fnt)$/.test(path) ||
     /^(ra2(md)?|battle(md)?|spawn|ddraw|ares|phobos)\.ini$|^expandmo\d+\.mix$|^(art|rules|sound)mo\.ini$/.test(path) ||
     (game==='ra2'?/^(rulesmd|artmd|soundmd|ra2md|langmd)\./:/^(rules|art|sound)\.ini$/).test(path) ||
     !Number.isSafeInteger(size) || size<=0 || size>512*1024*1024)
    throw Error('Unsupported resource · '+path)
}

async function describe(game,meta,files) {
  if(!['ra2','yuri'].includes(game) || meta?.game!==game) throw Error('Wrong game')
  const {name,version,release=null,content=null}=meta
  if(![name,version].every(s=>typeof s==='string' && s.trim() && s.length<=64 && !/[\x00-\x1f]/.test(s)) ||
     release!==null && (typeof release!=='string' || !/^[\w-]{1,64}$/.test(release)) ||
     content!==null && (typeof content!=='string' || !sha.test(content)) ||
     !Array.isArray(files) || !files.length || files.length>2048) throw Error('Invalid mod manifest')
  const paths=new Set()
  const sorted=files.map(({path,size,digest})=>{
    resource(game,path,size)
    if(paths.has(path) || !sha.test(digest)) throw Error('Invalid or duplicate file · '+path)
    paths.add(path)
    return {path,size,digest}
  }).sort((a,b)=>a.path<b.path?-1:1)
  const body={game,name,version,release,content,files:sorted}
  return {...body,id:await fingerprint(body)}
}

export async function importPack(game,input) {
  const files=[],blobs=new Map()
  let meta
  for(const file of input) {
    const path=file.name.toLowerCase()
    if(path==='mod.json') {
      if(meta!==undefined || file.size>16384) throw Error('Invalid mod.json')
      meta=JSON.parse(await file.text())
      if(!meta || Object.keys(meta).some(k=>!['game','name','version','release','content'].includes(k)))
        throw Error('Invalid mod.json')
      continue
    }
    resource(game,path,file.size)
    const digest=await hash(file)
    files.push({path,size:file.size,digest})
    blobs.set(digest,file)
  }
  const fallback={game,name:files.map(f=>f.path).sort()[0]?.slice(0,64),version:'local'}
  return {pack:{...await describe(game,meta??fallback,files),enabled:true},blobs}
}

async function checked(game,state) {
  const packs=[],seen=new Set()
  for(const pack of state.packs) {
    const info=await describe(game,pack,pack.files)
    if(info.id!==pack.id || seen.has(info.id) || typeof pack.enabled!=='boolean') throw Error('Invalid mod entry')
    seen.add(info.id)
    packs.push({...info,enabled:pack.enabled})
  }
  if(packs.length>32) throw Error('Maximum 32 mods')
  return {packs,revision:await fingerprint(packs)}
}

export async function readMods(store,game) {
  const file=await store.get(root(game)+'index')
  return checked(game,file?JSON.parse(await file.text()):{packs:[]})
}

export async function modProfile(profile,state) {
  const active=state.packs.filter(p=>p.enabled)
  if(!active.length) return profile
  for(const pack of active) {
    if(pack.release && pack.release!==profile.release || pack.content && pack.content!==profile.saves?.content)
      throw Error('Incompatible mod · '+pack.name+' '+pack.version)
  }
  const chain=active.map(p=>p.id)
  const mod=active.map(p=>p.name+' '+p.version).join(' + ')
  const {saves}=profile
  return {...profile,saves:{...saves,mod,build:await fingerprint([saves.build,chain]),
    content:await fingerprint([saves.content,chain])}}
}

async function verified(blob,file) {
  if(!blob || blob.size!==file.size || await hash(blob)!==file.digest)
    throw Error('Missing or modified resource · '+file.path)
  return blob
}

export async function applyMods(store,game,profile,next,blobs) {
  const prefix=root(game)
  async function commit() {
    const prior=await readMods(store,game)
    if(next.revision!==prior.revision) throw Error('Mods changed in another tab. Reload first.')
    const state=await checked(game,next)
    await modProfile(profile,state)
    const retained=new Set()
    for(const pack of state.packs) for(const file of pack.files) {
      const key=prefix+file.digest
      if(retained.has(key)) continue
      retained.add(key)
      if(blobs.has(file.digest)) {
        const blob=await verified(blobs.get(file.digest),file)
        await store.put(key,blob)
      }
    }
    await store.put(prefix+'index',new Blob([JSON.stringify(state)]))
    for(const key of await store.keys()) {
      if(key.startsWith(prefix) && sha.test(key.slice(prefix.length)) && !retained.has(key))
        await store.remove(key).catch(()=>{})
    }
    return state
  }
  return globalThis.navigator?.locks?navigator.locks.request(prefix,commit):commit()
}

export async function mountMods(files,store,game,state) {
  const layers=new Map()
  for(const pack of state.packs) if(pack.enabled)
    for(const file of pack.files) layers.set(file.path,file)
  for(const [path,file] of layers)
    files.base.set(path,await verified(await store.get(root(game)+file.digest),file))
  files.modPaths=new Set(layers.keys())
}
