// Exercise the generated Worker and an ephemeral R2 binding on loopback.
import assert from 'node:assert/strict'
import {createRequire} from 'node:module'
import {readFileSync,createReadStream} from 'node:fs'
import {join,resolve} from 'node:path'
import {execFile} from 'node:child_process'
import {promisify} from 'node:util'

const {Miniflare}=createRequire(import.meta.url)('miniflare')
const root=resolve(process.argv[2]??'build/cloudflare')
const manifest=join(root,'inventory.json')
const {entries}=JSON.parse(readFileSync(manifest))
const worker=join(root,'worker')
assert.deepEqual((await import(join(worker,'sizes.mjs'))).default,
  Object.fromEntries(entries.map(e=>[e.key,e.size])))
const mf=new Miniflare({
  cf:false,host:'127.0.0.1',port:0,compatibilityDate:'2025-09-01',
  modulesRoot:worker,modules:[{type:'ESModule',path:join(worker,'objects.mjs')},
    {type:'ESModule',path:join(worker,'sizes.mjs')}],
  r2Buckets:['GAME_DATA'],r2Persist:false,
  outboundService(){throw Error('unexpected external request')}
})

try {
  const url=await mf.ready
  const bucket=await mf.getR2Bucket('GAME_DATA')
  const sample=entries.find(e=>e.size>10 && e.size<1024*1024)
  const {key,size}=sample
  const check=async(status,headers={},path=key,method='GET')=>{
    const r=await fetch(new URL(path,url),{headers,method})
    assert.equal(r.status,status,[method,path,JSON.stringify(headers)].join(' '))
    return r
  }
  const range={Range:'bytes=1-4'}
  await check(404,range)
  await check(405,{},key,'PUT')
  await check(403,{...range,Origin:'https://other.invalid'})
  for(const Range of ['', 'bytes=-1','bytes=0-','bytes=1-0','bytes=0-2,4-5','bytes=0-'+size]){
    const r=await check(416,{Range})
    assert.equal(r.headers.get('Content-Range'),'bytes */'+size)
  }
  const unknown='objects/sha256/00/'+'0'.repeat(64)
  await bucket.put(unknown,'not in this release')
  for(const path of [unknown,'campaign-media/clip.bin',key+'?extra=1'])await check(404,range,path)
  await bucket.put(key,'incorrect size')
  await check(502,range)
  const data=readFileSync(join(root,'site',key))
  await bucket.put(key,new Uint8Array(data))
  const full=await check(206,{Range:'bytes=0-'+(size-1)})
  assert.deepEqual(Buffer.from(await full.arrayBuffer()),data)
  console.log('Range validation, missing and mismatched objects, full span OK')

  // Keep the large fixture out of the worker heap.
  const partSize=8*1024*1024
  for(const entry of entries){
    const path=join(root,'site',entry.key)
    if(entry.size<=partSize){
      await bucket.put(entry.key,new Uint8Array(readFileSync(path)))
      continue
    }
    const upload=await bucket.createMultipartUpload(entry.key)
    const parts=[]
    for await(const chunk of createReadStream(path,{highWaterMark:partSize}))
      parts.push(await upload.uploadPart(parts.length+1,new Uint8Array(chunk)))
    await upload.complete(parts)
  }
  const result=await promisify(execFile)(process.execPath,['tools/check-ranges.mjs',manifest,url.origin+'/'])
  console.log(result.stdout.trim())
} finally {
  await mf.dispose()
}
