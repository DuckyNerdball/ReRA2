import {readFile, writeFile, rename, readdir, mkdir, rm} from 'node:fs/promises'
import {join} from 'node:path'
import {randomUUID} from 'node:crypto'

export async function localStore(dir) {
  await mkdir(dir, {recursive:true})
  const path = k => join(dir, encodeURIComponent(k))
  return {
    async remove(k) { await rm(path(k)) },
    async keys() { return (await readdir(dir)).map(decodeURIComponent) },
    async get(k) {
      try { return new Blob([await readFile(path(k))]) }
      catch (e) { if (e.code !== 'ENOENT') throw e }
    },
    async put(k, file) {
      const tmp = join(dir, randomUUID())
      try {
        await writeFile(tmp, new Uint8Array(await file.arrayBuffer()))
        await rename(tmp, path(k))
      } finally { await rm(tmp, {force:true}) }
    }
  }
}
