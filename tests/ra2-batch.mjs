// Check the production module with real RA2 import slots, without game data.
import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'

const module=new WebAssembly.Module(readFileSync(process.argv[2]??'build/engines/ra2.wasm'))
const imports={}
for(const {module:mod,name} of WebAssembly.Module.imports(module))
  (imports[mod]??={})[name]=()=>{throw Error(name)}
const x=new WebAssembly.Instance(module,imports).exports
x._initialize?.()
const base=x.initGuest(0,320)
const mem=new DataView(x.memory.buffer,base)
const put=(p,n)=>mem.setUint32(p,n,true)
const get=p=>mem.getUint32(p,true)
const sp=x.stack(),p=sp-1024,lock=p+32,rect=p+64
const surface=x.ddCreate(0x40000,8,8,16)
assert.ok(surface)
const chain=[
  [0x21160,surface],[0x79a1bc,p],[0x79a1c0,p],[0x79a1dc,lock],[0x79a1e0,lock],
  [0x79a158,p,4],[0x79a4a8,rect,-1,2,3,4],[0x20500]
]
for(let n=0;n<chain.length;n++){
  const words=chain.slice(0,-1).flatMap(([, ...args],i)=>[chain[i+1][0],...args])
  put(p,0xffffffff)
  put(lock+8,0)
  x.enterGuest(chain[0][0],words.length)
  words.forEach((v,i)=>put(x.stack()+4*i,v))
  assert.equal(x.runBatch(0,n),chain[n][0])
  assert.equal(x.batchCount(),n)
  assert.equal(get(p),n===2?0:0xffffffff)
  assert.equal(get(lock+8),n===4?1:0)
  assert.equal(x.runBatch(0,31),0x20500)
  assert.equal(x.stack(),sp)
  assert.deepEqual([0,4,8,12].map(o=>get(rect+o)|0),[-1,2,3,4])
}
put(lock+8,1)
put(lock+12,2)
for(const [pc,arg] of [[0x79a1dc,lock],[0x79a1e0,lock],[0x21160,0],[0x79a1bc,x.guestCapacity()]]){
  x.enterGuest(pc,2)
  put(sp-8,0x20500)
  put(sp-4,arg)
  assert.equal(x.runBatch(0,31),pc)
  assert.equal(x.batchCount(),0)
  assert.equal(x.stack(),sp-8)
  x.reply(0,1)
}
console.log('RA2 import batches, limits, contention and invalid handles OK')
