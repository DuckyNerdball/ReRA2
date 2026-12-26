import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {downloadBlocks} from '../web/offline.mjs'

const hash=bytes=>createHash('sha256').update(bytes).digest('hex')
const bytes=Buffer.from(Array.from({length:81},(_,i)=>i))
const digest=hash(bytes)
const blocks=Array.from({length:21},(_,i)=>hash(bytes.subarray(i*4,i*4+4)))
const menu={blockSize:4,objects:{[digest]:{size:81,blocks}},
  mounts:['rules','duplicate'].map(path=>({path,digest,size:81}))}
const store=new Map([['settings.json',new Blob(['prefs'])],['saves/old',new Blob(['saved'])]])
const cache={get:k=>store.get(k),put:(k,v)=>store.set(k,v)}
const reads=[]
function request(url,start,size) {
  reads.push([start,size])
  return new Response(bytes.subarray(start,start+size),{status:206,headers:{
    'Content-Range':'bytes '+start+'-'+(start+size-1)+'/81'
  }})
}
const first=new AbortController()
await assert.rejects(downloadBlocks(menu,cache,request,first.signal,()=>first.abort()),{name:'AbortError'})
const {signal}=new AbortController()
await downloadBlocks(menu,cache,request,signal,()=>{})
assert.deepEqual(reads,[[0,32],[32,32],[64,17]])
store.set('blocks/'+blocks[2],new Blob(['oops']))
reads.length=0
await downloadBlocks(menu,cache,request,signal,()=>{})
assert.deepEqual(reads,[[8,4]])
assert.equal(await store.get('settings.json').text(),'prefs')
assert.equal(await store.get('saves/old').text(),'saved')
console.log('Offline resume, deduplication and single-block repair OK')
