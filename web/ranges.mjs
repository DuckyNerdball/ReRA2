// One reader per pinned manifest. Supply browserStore() for OPFS and a
// transport returning an untransformed HTTP Response for the requested range.
async function verified(blob, length, digest) {
  if (blob?.size !== length) return false
  const hash = await crypto.subtle.digest('SHA-256', await blob.arrayBuffer())
  return Array.from(new Uint8Array(hash), b => b.toString(16).padStart(2,'0')).join('') === digest
}

export function rangeMounts({blockSize, objects, mounts}, cache, request) {
  if (!Number.isSafeInteger(blockSize) || blockSize <= 0) throw RangeError('block size')
  const pending = new Map()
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
        const blob = await cache.get(id(i))
        if (await verified(blob, length(i), object.blocks[i])) blocks.set(i, blob)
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
          if (!await verified(blob, length(i), object.blocks[i])) throw Error('block digest mismatch')
          await cache.put(id(i), blob)
          blocks.set(i, blob)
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
      return new Blob(parts).slice(start%blockSize, start%blockSize + stop-start).arrayBuffer()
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
        arrayBuffer: () => read(base,base+size)
      }
    }
    return [path, view(0,size)]
  }
  return mounts.map(mount)
}
