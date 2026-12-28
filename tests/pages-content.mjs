// Run against a packaged site. Check the browser's reverse mapping, including
// every page of archives that a first-mission smoke test would never touch.
import {readFile} from 'node:fs/promises'
import {createHash} from 'node:crypto'
import {resolve} from 'node:path'
import {createRequire} from 'node:module'
import assert from 'node:assert/strict'
import {view} from '../tools/pages/packed.mjs'

const site=resolve(process.argv[2]??'build/pages')
const {XzReadableStream}=createRequire(import.meta.url)(site+'/xz-decompress.js')
const {files,chunkSize}=JSON.parse(await readFile(site+'/packed.json'))
let count=0
for(const [digest,file] of Object.entries(files)){
  if(!file.startup)continue
  const blocks=new Map()
  for(const key of file.parts){
    const bytes=await readFile(site+'/content/'+key+'.bin')
    const stream=new XzReadableStream(new Blob([bytes]).stream())
    blocks.set(key,await new Response(stream).arrayBuffer())
  }
  const source=view(file,chunkSize,key=>blocks.get(key))
  const hash=createHash('sha256')
  for(let i=0;i<file.size;i+=chunkSize)
    hash.update(new Uint8Array(await source.slice(i,i+chunkSize).arrayBuffer()))
  assert.equal(hash.digest('hex'),digest)
  count++
}
assert.ok(count)
console.log('Verified logical SHA-256 for',count,'reordered archives')
