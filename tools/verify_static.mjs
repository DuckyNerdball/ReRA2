// Verify the translated ABI without loading the original files or game assets.
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {existsSync,readFileSync,writeFileSync} from 'node:fs'
import {join} from 'node:path'
import {fileURLToPath} from 'node:url'

const [output, ...options]=process.argv.slice(2)
if (!output || options.some(o=>o!=='--pin')) throw Error('Usage: node tools/verify_static.mjs OUTPUT [--pin]')
const project=fileURLToPath(new URL('../',import.meta.url))
const root=existsSync(join(project,'generated'))?join(project,'generated'):project
const read=(dir,path)=>readFileSync(join(dir,path))
const json=(dir,path)=>JSON.parse(read(dir,path))
const hash=bytes=>createHash('sha256').update(bytes).digest('hex')
const {modules,regions}=json(root,'static/layout.json')
const manifest=json(output,'manifest.json')
const checks=json(output,'checksums.json')
const targets=json(root,'targets.json')
const names=Object.keys(targets).sort()
assert.deepEqual(Object.keys(modules).sort(),names)
assert.deepEqual(manifest,{version:1,modules})
assert.deepEqual(Object.keys(checks).sort(),['manifest.json',...names.map(n=>n+'.wasm')].sort())
assert.equal(checks['manifest.json'],hash(read(output,'manifest.json')))
const verified=new Set()
for (const name of names) {
  const {file,regions:ids}=modules[name]
  assert.equal(file,name+'.wasm')
  const bytes=read(output,file)
  const digest=hash(bytes)
  assert.equal(checks[file],digest,file)
  if(!options.includes('--pin'))assert.equal(digest,targets[name],file)
  const wasm=new WebAssembly.Module(bytes)
  const imports={}
  for(const entry of WebAssembly.Module.imports(wasm)){
    assert.equal(entry.kind,'function')
    ;(imports[entry.module]??={})[entry.name]=()=>{throw Error('Unexpected import '+entry.name)}
  }
  const x=new WebAssembly.Instance(wasm,imports).exports
  x._initialize?.()
  const meta=modules[ids[0]].meta
  const offset=x.initGuest(meta.entry,meta.launcher ? 224 : 320)
  const mem=new Uint8Array(x.memory.buffer,offset,x.guestCapacity())
  for(const [i,id] of ids.entries()){
    const {base,size,sha256}=regions[id]
    const record=id==='server'?meta.server:modules[id].meta
    assert.equal(base,record.base)
    assert.equal(x.regionSize(i),size)
    const block=mem.subarray(base,base+size)
    assert.equal(block.length,size)
    // Verify reset as well as construction from a zeroed guest.
    block.fill(0xa5)
    assert.equal(x.initializeData(i),size)
    assert.equal(hash(block),sha256,name+' '+id)
    verified.add(id)
  }
  assert.equal(x.regionSize(ids.length),0)
  assert.equal(x.initializeData(ids.length),0)
  for(const id of ids){
    const {base,size,sha256}=regions[id]
    assert.equal(hash(mem.subarray(base,base+size)),sha256,'overlap '+id)
  }
  targets[name]=digest
  console.log(name,ids.join(' + '),'verified')
}
assert.deepEqual([...verified].sort(),Object.keys(regions).sort())
if(options.includes('--pin'))writeFileSync(join(root,'targets.json'),JSON.stringify(targets,null,2)+'\n')
