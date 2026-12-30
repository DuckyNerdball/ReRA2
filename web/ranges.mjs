// One reader per pinned manifest. Supply browserStore() for OPFS and a
// transport returning an untransformed HTTP Response for the requested range.
async function verified(blob, length, digest) {
  if (blob?.size !== length) return false
  const data = await blob.arrayBuffer()
  const hash = await crypto.subtle.digest('SHA-256', data)
  return Array.from(new Uint8Array(hash), b => b.toString(16).padStart(2,'0')).join('') === digest && new Uint8Array(data)
}

const reserveSpeech = new WeakMap()

export function rangeMounts({blockSize, objects, mounts}, cache, request, prefetch=false) {
  if (!Number.isSafeInteger(blockSize) || blockSize <= 0) throw RangeError('block size')
  const pending = new Map()
  // Session-local immutable snapshots. Cache hits avoid both OPFS and hashing.
  const recent = new Map()
  const reserved = new Set()
  let resident = 0
  function retain(key, data) {
    if (recent.has(key)) {
      resident -= recent.get(key).length
      recent.delete(key)
    }
    recent.set(key, data)
    resident += data.length
    while (resident > (prefetch?96:32) * 1024 * 1024) {
      // At most 6 MiB of the 96 MiB budget can be reserved.
      const keys = recent.keys()
      let oldest = keys.next().value
      while (reserved.has(oldest)) oldest = keys.next().value
      resident -= recent.get(oldest).length
      recent.delete(oldest)
    }
    return data
  }
  function mount({path, digest, size}) {
    const object = objects[digest]
    if (!/^[0-9a-f]{64}$/.test(digest) || !Number.isSafeInteger(size) || size < 0 ||
        object?.size !== size || object.blocks.length !== Math.ceil(size / blockSize))
      throw Error('invalid mount')
    const key = 'objects/sha256/' + digest.slice(0,2) + '/' + digest
    const end = i => Math.min(size, (i+1)*blockSize)
    const length = i => end(i) - i*blockSize
    const id = i => 'blocks/' + object.blocks[i]

    async function load(indices) {
      const missing = []
      const blocks = new Map()
      for (const i of indices) {
        const key = id(i)
        const data = recent.get(key) ?? await verified(await cache.get(key), length(i), object.blocks[i])
        if (data && data.length === length(i)) blocks.set(i, retain(key, data))
        else missing.push(i)
      }
      for (let p = 0; p < missing.length;) {
        const first = missing[p++]
        let last = first
        while (missing[p] === last+1) last = missing[p++]
        const start = first*blockSize, stop = end(last)
        const response = await request(key, start, stop-start)
        if (response.status !== 206 ||
            response.headers.get('Content-Range') !== `bytes ${start}-${stop-1}/${size}` ||
            response.headers.has('Content-Encoding') ||
            (response.headers.has('Content-Length') && Number(response.headers.get('Content-Length')) !== stop-start)) {
          await response.body?.cancel()
          throw Error('unexpected range response')
        }
        const body = await response.blob()
        if (body.size !== stop-start) throw Error('wrong range length')
        for (let i = first; i <= last; i++) {
          const blob = body.slice(i*blockSize-start, end(i)-start)
          const data = await verified(blob, length(i), object.blocks[i])
          if (!data) throw Error('block digest mismatch')
          await cache.put(id(i), blob)
          blocks.set(i, retain(id(i), data))
        }
      }
      return blocks
    }

    async function read(start, stop) {
      if (start === stop) return new ArrayBuffer(0)
      const reads = [], needed = []
      for (let i = Math.floor(start/blockSize); i*blockSize < stop; i++) {
        const tag = digest + '/' + i
        if (!pending.has(tag)) needed.push(i)
        reads.push({tag, i})
      }
      if (needed.length) {
        const job = load(needed).finally(() => {
          for (const i of needed) pending.delete(digest + '/' + i)
        })
        for (const i of needed) pending.set(digest + '/' + i, job)
      }
      const parts = await Promise.all(reads.map(({tag,i}) => pending.get(tag).then(blocks => blocks.get(i))))
      const result = new Uint8Array(stop-start)
      let offset = 0, skip = start%blockSize
      for (const data of parts) {
        const part = data.subarray(skip, skip + result.length-offset)
        result.set(part, offset)
        offset += part.length
        skip = 0
      }
      return result.buffer
    }

    // Only direct byte mappings can be nested. Files.read uses Blob-style EOF clamping.
    function view(base, size) {
      return {
        size,
        slice(start = 0, stop = size) {
          if (![start,stop].every(Number.isSafeInteger) || start < 0 || stop < start)
            throw RangeError('slice')
          return view(base+Math.min(start,size), Math.max(0,Math.min(stop,size)-start))
        },
        subrange(offset, count) {
          if (![offset,count].every(Number.isSafeInteger) || offset < 0 || count < 0 || count > size-offset)
            throw RangeError('outside object')
          return view(base+offset,count)
        },
        // Win32 ReadFile can use verified resident blocks synchronously.
        // Check the whole span before touching the destination on a miss.
        copyCached(start,target,offset,count) {
          if (!(target instanceof Uint8Array) || !Number.isSafeInteger(start) || start<0 ||
              !Number.isSafeInteger(offset) || offset<0 || !Number.isSafeInteger(count) ||
              count<0 || count>size-start || count>target.length-offset) return false
          const from=base+start, to=from+count, first=Math.floor(from/blockSize)
          for (let i=first;i*blockSize<to;i++) {
            if (recent.get(id(i))?.length!==length(i)) return false
          }
          for (let i=first;i*blockSize<to;i++) {
            const key=id(i), data=retain(key,recent.get(key))
            const skip=Math.max(0,from-i*blockSize)
            target.set(data.subarray(skip,to-i*blockSize),offset+Math.max(0,i*blockSize-from))
          }
          return true
        },
        arrayBuffer: () => read(base,base+size)
      }
    }
    const root = view(0,size)
    if (prefetch && blockSize===262144 && speechHints.some(h=>h.digest===digest && h.size===size))
      reserveSpeech.set(root, (first,end) => {
        for (let i=first;i<end && reserved.size<24;i++) reserved.add(id(i))
      })
    return [path, root]
  }
  return mounts.map(mount)
}

// Dialogue and unit speech used after the opening working set ends.
// Apply only to the matching retail archive and 256 KiB block layout.
const speechHints=[
  {mission:'sov01t.map', size:52913656,
    digest:'870c3bcc596e8690c55077a4c651f88d0dbc35f2a786c6c4891df8ffdb9ce192',
    runs:[[2,3],[4,6],[39,40],[77,80],[81,82],[87,88],[92,94],[103,104],
          [108,109],[118,119],[120,121],[123,125],[129,131],[133,136],[139,140],[142,143]]},
  // WITHERSHINS uses the same retail speech archive. These 14 blocks
  // fill the remaining 3.5 MiB of the 64 MiB MO launch budget.
  {mission:'AWITHER', size:84643142,
    digest:'a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789',
    runs:[[15,16],[19,20],[25,26],[145,146],[149,150],[155,157],[161,163],
          [166,167],[172,173],[179,181],[238,239]]},
  {mission:'sov04dmd.map', size:84643142,
    digest:'a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789',
    runs:[[11,12],[177,178],[181,183],[283,285]]}
]

// Hints share validated, deduplicated reads with the demand path. Only
// prefetch selected gameplay archives, never media or custom installations.
export async function warmCampaign(menu,entries,scene,signal) {
  const {mounts,blockSize}=menu
  const allowed=new Map()
  for (const [i,m] of mounts.entries()) {
    if (/^(?:ra2(?:md)?|expandmd\d\d|maps(?:md)?\d\d|language|langmd)\.mix$/i.test(m.path))
      allowed.set(m.digest,entries[i][1])
  }
  const jobs=[]
  let total=0
  for (const [digest,start,size] of scene.ranges) {
    const view=allowed.get(digest)
    if (!view) continue
    if (![start,size].every(Number.isSafeInteger) || start<0 || size<=0 ||
        start%blockSize || size>view.size-start || (size%blockSize && start+size!==view.size)) return
    total+=size
    if (total>64*1024*1024) return
    for (let pos=start;pos<start+size;pos+=blockSize*8)
      jobs.push(view.slice(pos,Math.min(start+size,pos+blockSize*8)))
  }
  const hint=speechHints.find(h=>h.mission===scene.mission && allowed.get(h.digest)?.size===h.size)
  if(hint && blockSize===262144){
    const view=allowed.get(hint.digest)
    for(const [first,end] of hint.runs){
      total+=(end-first)*blockSize
      if(total>64*1024*1024)break
      reserveSpeech.get(view)?.(first,end)
      jobs.push(view.slice(first*blockSize,end*blockSize))
    }
  }
  let cursor=0
  async function worker() {
    while (!signal.aborted && cursor<jobs.length) await jobs[cursor++].arrayBuffer()
  }
  await Promise.all([worker(),worker()])
}
