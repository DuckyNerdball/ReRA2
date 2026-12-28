import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {view,packed} from '../tools/pages/packed.mjs'

const hash=data=>createHash('sha256').update(data).digest('hex')
const one=new Uint8Array([0,1,2,3]),two=new Uint8Array([4,5,6])
const files={a:{offset:0,size:7,parts:[hash(one),hash(two)]},
             b:{offset:1,size:2,parts:[hash(one)]}}
const manifest={files,chunkSize:4,blocks:Object.fromEntries([one,two].map(data=>
  [hash(data),{digest:hash(data),size:data.length}]))}
const cache=new Map()
const store={get:async k=>cache.get(k),put:async (k,v)=>cache.set(k,v)}
const index={ra2:{required:[{path:'map',digest:'a'},{path:'ini',digest:'b'}]}}
const abort=new AbortController()
const bytes=async file=>[...new Uint8Array(await file.arrayBuffer())]
const saved=globalThis.fetch
let requests=0
try {
  globalThis.fetch=async url=>{
    requests++
    return new Response(url.pathname.includes(hash(one))?one:two)
  }
  const mount=()=>packed(index,manifest,store,x=>x).mount('ra2',abort.signal).map(pair=>pair[1])
  const [a,b]=mount()
  assert.equal(requests,0)
  assert.deepEqual(await Promise.all([bytes(a.slice(2,6)),bytes(b)]),[[2,3,4,5],[1,2]])
  assert.equal(requests,2)
  assert.deepEqual(await bytes(mount()[0].slice(2).slice(1,20)),[3,4,5,6])
  assert.equal(requests,2)
  cache.set('pages/'+hash(two),new Blob(['bad']))
  assert.deepEqual(await bytes(mount()[0].slice(4)),[4,5,6])
  assert.equal(requests,3)
  cache.clear()
  globalThis.fetch=async()=>new Response(two)
  await assert.rejects(bytes(mount()[1]),/Invalid download/)
  assert.equal(cache.size,0)
  assert.deepEqual(await bytes(a.slice(7,20)),[])
  abort.abort()
  await assert.rejects(bytes(a),{name:'AbortError'})
  await assert.rejects(bytes(view(files.a,4,()=>new ArrayBuffer(1))),/Incomplete/)
} finally {globalThis.fetch=saved}
console.log('Pages block reads, caching, integrity and cancellation OK')
