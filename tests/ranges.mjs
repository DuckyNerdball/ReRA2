import assert from 'node:assert/strict'
import {Worker, isMainThread, parentPort} from 'node:worker_threads'
import {mkdtemp, rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {localStore} from '../tools/local-store.mjs'
import {rangeIndex} from '../tools/range-index.mjs'
import {Files} from '../web/files.mjs'
import {rangeMounts,warmCampaign} from '../web/ranges.mjs'

async function game() {
  // (import "io" "read" (func (result i32)))
  // (func (export "run") (result i32) call 0 i32.const 1 i32.add)
  const wasm = Buffer.from('0061736d010000000105016000017f020b0102696f04726561640000030201000707010372756e00010a09010700100041016a0b','hex')
  const {instance} = await WebAssembly.instantiate(wasm, {io:{read() {
    for (let attempt = 0; attempt < 2; attempt++) {
      // Separate mailbox per attempt prevents a late result satisfying the retry.
      const box = new Int32Array(new SharedArrayBuffer(8))
      parentPort.postMessage(box)
      if (Atomics.wait(box,0,0,5000) !== 'timed-out' && Atomics.load(box,0) === 1)
        return box[1]
    }
    throw Error('read failed')
  }}})
  parentPort.postMessage(instance.exports.run())
}

async function resume(view, expected) {
  const worker = new Worker(new URL(import.meta.url))
  let attempts = 0, result
  worker.on('message', async box => {
    if (typeof box === 'number') { result = box; return }
    attempts++
    try {
      box[1] = new Uint8Array(await view.arrayBuffer())[0]
      Atomics.store(box,0,1)
    } catch {
      Atomics.store(box,0,-1)
    }
    Atomics.notify(box,0)
  })
  await new Promise((resolve,reject) => {
    worker.once('error',reject)
    worker.once('exit',resolve)
  })
  assert.equal(attempts,2)
  assert.equal(result,expected+1)
}

async function check(blockSize, cache) {
  const boundary = 1<<20, size = (4<<20)+17
  const bytes = Uint8Array.from({length:size}, (_,i) => (i + (i>>>16)*29)%251)
  const file = new Blob([bytes])
  const index = JSON.parse(JSON.stringify(await rangeIndex([['a',file],['b',file]],blockSize)))
  const [digest] = Object.keys(index.objects)
  assert.equal(Object.keys(index.objects).length,1)
  let fault = ''
  const calls = []
  async function request(key,start,count) {
    assert.equal(key,'objects/sha256/'+digest.slice(0,2)+'/'+digest)
    calls.push([start,count])
    const mode = fault
    fault = ''
    if (mode === 'timeout') throw Error('timeout')
    if (mode === 'whole') return new Response(file)
    const part = bytes.slice(start,start+count)
    if (mode === 'corrupt') part[0] ^= 1
    return new Response(part,{status:206, headers:{'Content-Range':`bytes ${start}-${start+count-1}/${size}`}})
  }
  const open = () => rangeMounts(index,cache,request)
  let gets = 0
  const [[,a],[,b]] = rangeMounts(index, {
    get(key) { gets++; return cache.get(key) },
    put:(key,value)=>cache.put(key,value)
  },request)
  const inner = a.subrange(7,size-7).subrange(11,size-18)
  for (const args of [[-1,1],[0,-1],[1.5,1],[0,size-17],[size-18,1],[1,Number.MAX_SAFE_INTEGER]])
    assert.throws(() => inner.subrange(...args),RangeError)
  assert.equal((await inner.subrange(size-18,0).arrayBuffer()).byteLength,0)
  assert.deepEqual(calls,[])
  const [left,right] = await Promise.all([
    inner.subrange(boundary-21,7).arrayBuffer(), b.subrange(boundary+2,6).arrayBuffer()
  ])
  assert.deepEqual(new Uint8Array(left),bytes.slice(boundary-3,boundary+4))
  assert.deepEqual(new Uint8Array(right),bytes.slice(boundary+2,boundary+8))
  const before = gets
  new Uint8Array(left).fill(0)
  const repeated = await b.subrange(boundary-3,7).arrayBuffer()
  assert.deepEqual(new Uint8Array(repeated),bytes.slice(boundary-3,boundary+4))
  assert.equal(gets,before)
  const handle = await new Files('ra2',open(),cache).open('a')
  handle.seek(size-21)
  assert.deepEqual(await handle.read(30),bytes.slice(-21))
  assert.deepEqual(calls,[[boundary-blockSize,2*blockSize],[size-17-blockSize,blockSize+17]])
  const cold = calls.splice(0).reduce((n,[,count]) => n+count,0)
  await open()[0][1].subrange(boundary-3,7).arrayBuffer()
  await open()[1][1].subrange(size-21,21).arrayBuffer()
  assert.equal(calls.length,0)
  console.log(blockSize, 'cold bytes',cold,'warm requests',calls.length)

  await cache.put('blocks/'+index.objects[digest].blocks[0],new Blob([new Uint8Array(blockSize)]))
  const first = open()[0][1].subrange(4,1)
  fault = 'whole'
  await assert.rejects(first.arrayBuffer(),/unexpected range/)
  fault = 'corrupt'
  await assert.rejects(first.arrayBuffer(),/digest mismatch/)
  fault = 'timeout'
  await resume(first,bytes[4])
  assert.equal(calls.length,4)
}

async function hints() {
  const reads=[]
  const menu={blockSize:4,mounts:[{path:'ra2.mix',digest:'a'},{path:'theme.mix',digest:'b'}]}
  const entries=menu.mounts.map(({path})=>[path,{size:37,slice:(start,end)=>({
    arrayBuffer:async()=>reads.push([path,start,end])
  })}])
  const controller=new AbortController()
  const warm=ranges=>warmCampaign(menu,entries,{ranges},controller.signal)
  await warm([['a',1,4]])
  await warm([['a',0,40]])
  await warm([['b',0,4],['unknown',0,4]])
  assert.deepEqual(reads,[])
  await warm([['a',0,37]])
  controller.abort()
  await warm([['a',0,4]])
  assert.deepEqual(reads,[['ra2.mix',0,32],['ra2.mix',32,37]])
}

if (isMainThread) {
  await hints()
  const temp = await mkdtemp(join(tmpdir(),'h1-'))
  try {
    for (const kib of [64,256,1024])
      await check(kib<<10,await localStore(join(temp,String(kib))))
  } finally { await rm(temp,{recursive:true,force:true}) }
  console.log('H1 PASS')
} else await game()
