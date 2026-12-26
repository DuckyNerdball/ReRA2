// Test only: exercise the release mount table with a fresh in-memory block store.
// Log cold transfers by content hash without touching the source package.
import {openAsBlob,readFileSync,appendFileSync} from 'node:fs'
import {join} from 'node:path'
import {createHash} from 'node:crypto'
import assert from 'node:assert/strict'
import {rangeMounts} from '../web/ranges.mjs'
import {prepareEngine} from '../web/options.mjs'
import {defaults} from '../web/launcher.mjs'

export async function stageFiles(tree,root,game) {
  const read=name=>JSON.parse(readFileSync(join(tree,name)))
  const {config}=read('versions.json')[game]
  const {menu,profile,wasm,volume}=read(config)
  assert.equal(game,profile)
  const hash=path=>createHash('sha256').update(readFileSync(path)).digest('hex')
  assert.equal(hash(join(root,'debug.wasm')),hash(join(tree,wasm)))
  const cache=new Map()
  const mounts=rangeMounts(menu,{get:key=>cache.get(key),put:(key,data)=>cache.set(key,data)},
    async (key,start,size)=>{
      const blob=await openAsBlob(join(tree,key))
      const end=start+size
      appendFileSync(join(root,'ranges.jsonl'),JSON.stringify([key.split('/').at(-1),start,size])+'\n')
      return new Response(blob.slice(start,end),{status:206,headers:{'Content-Range':`bytes ${start}-${end-1}/${blob.size}`}})
    })
  // Map replays use the pinned 1024x768 battlefield coordinates.
  const settings=process.env.MAP_TEST?{...defaults,resolution:'1024x768'}:defaults
  return {mounts,volume,prepare:files=>prepareEngine(files,settings,new AbortController().signal)}
}
