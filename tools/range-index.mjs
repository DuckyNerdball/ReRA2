import {createHash} from 'node:crypto'

// Offline pass over [logical path, Blob] pairs in mount order.
export async function rangeIndex(entries, blockSize = 256 << 10) {
  if (!Number.isSafeInteger(blockSize) || blockSize <= 0) throw RangeError('block size')
  const objects = {}, mounts = []
  for (const [path, file] of entries) {
    const hash = createHash('sha256'), blocks = []
    for (let pos = 0; pos < file.size; pos += blockSize) {
      const bytes = new Uint8Array(await file.slice(pos, pos + blockSize).arrayBuffer())
      hash.update(bytes)
      blocks.push(createHash('sha256').update(bytes).digest('hex'))
    }
    const digest = hash.digest('hex')
    objects[digest] ??= {size:file.size, blocks}
    mounts.push({path, digest, size:file.size})
  }
  return {blockSize, objects, mounts}
}
