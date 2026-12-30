// Win32 paths relative to a mounted installation. Host paths never come from the guest.
export function key(path, root = 'C:/Game', pattern = false) {
  path = path.replaceAll('\\','/').toLowerCase()
  root = root.replaceAll('\\','/').toLowerCase()
  if (path.startsWith(root + '/')) path = path.slice(root.length + 1)
  if (!path || path.startsWith('/')) throw Error('outside mount')
  const parts = []
  for (const part of path.split('/')) {
    if (!part || part === '.') continue
    if (part === '..') {
      if (!parts.pop()) throw Error('outside mount')
      continue
    }
    if (/[:<>"|\x00-\x1f]|[. ]$/.test(part) || (!pattern && /[*?]/.test(part)))
      throw Error('invalid path')
    parts.push(part)
  }
  if (!parts.length) throw Error('empty path')
  return parts.join('/')
}

// Keep a verified local speech archive only while its File snapshot is
// mounted. Key by identity so mods and replacement files never share bytes.
const speech=new WeakMap()
export function retainSpeech(file,buffer){
  if(buffer.byteLength===file.size && file.size<=96*1024*1024)
    speech.set(file,new Uint8Array(buffer))
}

export class Files {
  constructor(game, entries, store, root) {
    if (!['ra2','yuri','mo'].includes(game)) throw Error('unknown profile')
    this.prefix = game + '/'
    this.store = store
    this.root = root
    this.base = new Map()
    for (const [path, file] of entries) {
      const k = key(path, root)
      if (this.base.has(k)) throw Error('duplicate ' + k)
      this.base.set(k, file)
    }
  }

  async find(pattern) {
    const glob = key(pattern, this.root, true)
    const slash = glob.lastIndexOf('/') + 1
    const dir = glob.slice(0, slash)
    const mask = glob.slice(slash) === '*.*' ? '*' : glob.slice(slash)
    const re = new RegExp('^' + mask.replace(/[.+^${}()|[\]\\]/g, '\\$&')
      .replaceAll('*','.*').replaceAll('?','.') + '$')
    const names = new Set(this.base.keys())
    for (const k of await this.store.keys())
      if (k.startsWith(this.prefix)) names.add(k.slice(this.prefix.length))
    if (this.saves) {
      for (const k of names) if (k.endsWith('.sav')) names.delete(k)
      if (!dir && (mask.endsWith('.sav') || re.test('save.sav'))) {
        if (this.loadSlot) names.add(this.loadSlot)
        else for (const row of await this.saves.list()) if (!row.error) names.add(row.name)
      }
    }
    return [...names].filter(k => k.slice(0,k.lastIndexOf('/')+1) === dir &&
      re.test(k.slice(slash))).sort()
  }

  // A structured storage commit must not truncate the old file before writing.
  async commitSave(path,bytes) {
    const name=key(path,this.root)
    if (!name.endsWith('.sav') || bytes.length>64<<20) throw Error('invalid save')
    if (this.saves) return this.saves.commit(name,bytes)
    await this.store.put(this.prefix+name,new Blob([bytes]))
  }

  async open(path, mode = 'r') {
    const k = key(path, this.root)
    const id = this.prefix + k
    if (!['r','r+','w'].includes(mode)) throw Error('invalid mode')
    if (mode !== 'r' && !/\.(ini|sav)$/.test(k)) throw Error('read only')
    if(this.modPaths?.has(k) && mode!=='r') throw Error('read only')
    const managed=this.saves && k.endsWith('.sav')
    if (managed && mode!=='r') throw Error('read only')
    const snapshot=managed ? (await this.saves.read(k)).raw : null
    if (mode === 'w') await this.store.put(id, new Blob())
    const store = this.store
    const current = async () => this.modPaths?.has(k) ? this.base.get(k) : snapshot ?? (await store.get(id)) ?? this.base.get(k)
    const initial = await current()
    if (!initial) throw Error('file missing')
    const stable = !/\.(ini|sav)$/.test(k)
    let start=0,cache=speech.get(initial) ?? new Uint8Array(0)
    let pos = 0
    function check(n) {
      if (!Number.isSafeInteger(n) || n < 0) throw RangeError('offset')
    }
    return {
      async size() { return stable ? initial.size : (await current()).size },
      // For Win32 ReadFile only. Return a view into the caller's own
      // destination, never into our immutable read-ahead buffer.
      readCached(target, offset, count) {
        check(count)
        if (!stable) return
        const n=Math.max(0,Math.min(count,initial.size-pos))
        if (n && pos>=start && pos+n<=start+cache.length)
          target.set(cache.subarray(pos-start,pos-start+n),offset)
        else if (n && !initial.copyCached?.(pos,target,offset,n)) return
        pos+=n
        return target.subarray(offset,offset+n)
      },
      tell() { return pos },
      seek(n) { check(n); pos = n },
      async read(n) {
        check(n)
        if (!n) return new Uint8Array(0)
        if (stable && n<=4096) {
          if (pos>=initial.size) return new Uint8Array(0)
          if (pos<start || Math.min(pos+n,initial.size)>start+cache.length) {
            start=pos
            cache=new Uint8Array(await initial.slice(pos,pos+(initial.readAhead??65536)).arrayBuffer())
          }
          const bytes=cache.slice(pos-start,pos-start+n)
          pos+=bytes.length
          return bytes
        }
        const file=stable?initial:await current()
        const bytes = new Uint8Array(await file.slice(pos, pos+n).arrayBuffer())
        pos += bytes.length
        return bytes
      },
      async write(bytes) {
        if (mode === 'r') throw Error('read only')
        if (!(bytes instanceof Uint8Array)) throw TypeError('bytes')
        if (!bytes.length) return
        const file = await current()
        const end = pos + bytes.length
        if (end > 64*1024*1024) throw RangeError('user file limit')
        await store.put(id, new Blob([file.slice(0,pos), new Uint8Array(Math.max(0,pos-file.size)),
          bytes, file.slice(end)]))
        pos = end
      }
    }
  }
}

// A game session mounts the set of installation overrides present at launch.
// Do not enumerate every OPFS cache block for each FindFirstFile, or probe a
// missing override for each MIX read. Map imports take effect on next launch.
// Save management retains its own live index. Never cache mutable file bytes.
export async function sessionFiles(store,game) {
  const prefix=game+'/'
  const names=new Set((await store.keys()).filter(k=>k.startsWith(prefix)))
  return {
    keys:()=>Array.from(names),
    get(k) {
      if (k.startsWith(prefix) && !names.has(k) && !/\.(ini|sav)$/i.test(k)) return
      return store.get(k)
    },
    async put(k,file) {
      await store.put(k,file)
      if (k.startsWith(prefix)) names.add(k)
    },
    async remove(k) {
      await store.remove(k)
      names.delete(k)
    }
  }
}

export async function preferences(store, value) {
  if (value !== undefined) await store.put('settings.json', new Blob([JSON.stringify(value)]))
  return JSON.parse(await (await store.get('settings.json'))?.text() ?? '{}')
}

export async function browserStore(dir = navigator.storage.getDirectory()) {
  const root = await (await dir).getDirectoryHandle('rera2', {create:true})
  return {
    async remove(k) { await root.removeEntry(encodeURIComponent(k)) },
    async keys() { return (await Array.fromAsync(root.keys())).map(decodeURIComponent) },
    async get(k) {
      try { return await (await root.getFileHandle(encodeURIComponent(k))).getFile() }
      catch (e) { if (e.name !== 'NotFoundError') throw e }
    },
    async put(k, file) {
      const handle = await root.getFileHandle(encodeURIComponent(k), {create:true})
      await file.stream().pipeTo(await handle.createWritable())
    }
  }
}
