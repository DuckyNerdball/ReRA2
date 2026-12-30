import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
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
  const files=new Files('ra2',[['inner',inner],['rules.ini',inner],['test.sav',inner]],cache)
  const nested=await files.open('inner'), target=new Uint8Array(12).fill(255)
  nested.seek(boundary-21)
  assert.equal(nested.readCached(target,2,7),undefined)
  assert.equal(nested.tell(),boundary-21)
  assert(target.every(n=>n===255))
  const [left,right] = await Promise.all([
    inner.subrange(boundary-21,7).arrayBuffer(), b.subrange(boundary+2,6).arrayBuffer()
  ])
  assert.deepEqual(new Uint8Array(left),bytes.slice(boundary-3,boundary+4))
  assert.deepEqual(new Uint8Array(right),bytes.slice(boundary+2,boundary+8))
  const before = gets
  for (const name of ['rules.ini','test.sav']) {
    const mutable=await files.open(name)
    mutable.seek(boundary-21)
    assert.equal(mutable.readCached(target,2,7),undefined)
    assert.equal(mutable.tell(),boundary-21)
  }
  assert.deepEqual(nested.readCached(target,2,7),bytes.slice(boundary-3,boundary+4))
  assert.equal(nested.tell(),boundary-14)
  assert.equal(target[1],255)
  assert.equal(target[9],255)
  target.fill(255)
  nested.seek(boundary+blockSize-21)
  assert.equal(nested.readCached(target,2,7),undefined)
  assert.equal(nested.tell(),boundary+blockSize-21)
  assert(target.every(n=>n===255))
  const short=await new Files('ra2',[['short',inner.subrange(boundary-21,5)]],cache).open('short')
  assert.deepEqual(short.readCached(target,2,7),bytes.slice(boundary-3,boundary+2))
  assert.equal(short.tell(),5)
  assert.equal(short.readCached(target,2,7).length,0)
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
  const digest='870c3bcc596e8690c55077a4c651f88d0dbc35f2a786c6c4891df8ffdb9ce192'
  const language={blockSize:262144,mounts:[{digest,path:'language.mix'}]}
  const pages=new Set()
  const speech=[['language.mix',{size:52913656,slice:(a,b)=>({arrayBuffer:async()=>{
    for(let i=a;i<b;i+=262144)pages.add(i/262144)
  }})}]]
  const prime=mission=>warmCampaign(language,speech,{mission,ranges:[]},new AbortController().signal)
  await prime('other.map')
  assert.equal(pages.size,0)
  await prime('sov01t.map')
  for(const offset of [24373528,24373528+8191,30964290,1294022,20312870,20684746,10229398,32447346,34177908,36538398])assert(pages.has(offset>>>18))
  assert(pages.size<=24)

  const langmd={blockSize:262144,mounts:[{path:'langmd.mix',
    digest:'a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789'}]}
  const extra=[]
  const yr=[['langmd.mix',{size:84643142,slice:(a,b)=>({arrayBuffer:async()=>extra.push([a>>>18,b>>>18])})}]]
  const warmYR=mission=>warmCampaign(langmd,yr,{mission,ranges:[]},new AbortController().signal)
  await warmYR('sov01t.map')
  assert.equal(extra.length,0)
  await warmYR('sov04dmd.map')
  assert.deepEqual(extra,[[11,12],[177,178],[181,183],[283,285]])
  const {omegaWorkingSet}=await import('../web/omega-runtime.mjs')
  const {ranges}=omegaWorkingSet(langmd.blockSize)
  await warmYR('AWITHER')
  const blocks=extra.slice(4).flatMap(([a,b])=>Array.from({length:b-a},(_,i)=>a+i))
  assert.deepEqual(blocks,[15,19,25,145,149,155,156,161,162,166,172,179,180,238])
  assert(ranges.reduce((n,row)=>n+row[2],blocks.length*langmd.blockSize)<=64*1024*1024)
  extra.length=4
  langmd.mounts[0].digest=digest
  await warmYR('AWITHER')
  await warmYR('sov04dmd.map')
  assert.equal(extra.length,4)

  // Push 96 MiB of unrelated, verified ranges through the same cache.
  // The speech block must survive while the first ordinary block expires.
  const blockSize=language.blockSize,size=52913656,other='b'.repeat(64)
  const sizes=[size,384*blockSize],objects={},seeds=new Map()
  const mounts=[{path:'language.mix',digest,size},{path:'maps.mix',digest:other,size:sizes[1]}]
  function block(seed,length){
    const bytes=Buffer.alloc(length)
    bytes.writeUInt32LE(seed)
    return bytes
  }
  for(const mount of mounts){
    const blocks=[]
    for(let i=0;i<mount.size;i+=blockSize){
      const seed=seeds.size,length=Math.min(mount.size-i,blockSize)
      const key=createHash('sha256').update(block(seed,length)).digest('hex')
      blocks.push(key)
      seeds.set('blocks/'+key,[seed,length])
    }
    objects[mount.digest]={size:mount.size,blocks}
  }
  let gets=0
  const cache={get(key){gets++;return new Blob([block(...seeds.get(key))])}}
  const index={blockSize,mounts,objects}
  const mounted=rangeMounts(index,cache,()=>assert.fail('unexpected request'),true)
  await warmCampaign(index,mounted,{mission:'sov01t.map',ranges:[]},new AbortController().signal)
  for(let i=0;i<sizes[1];i+=8*blockSize)
    await mounted[1][1].slice(i,i+8*blockSize).arrayBuffer()
  const before=gets
  for(const page of pages)await mounted[0][1].slice(page*blockSize,page*blockSize+1).arrayBuffer()
  assert.equal(gets,before)
  await mounted[1][1].slice(0,1).arrayBuffer()
  assert.equal(gets,before+1)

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
