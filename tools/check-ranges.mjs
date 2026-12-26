// Read-only end-to-end check for the same-origin object route. Never sends the inventory.
import {readFileSync} from 'node:fs'
import {createHash} from 'node:crypto'
import assert from 'node:assert/strict'

const [inventory,site]=process.argv.slice(2)
const url=new URL(site)
assert((url.protocol==='https:' || (url.protocol==='http:' && url.hostname==='127.0.0.1')) &&
  url.pathname==='/' && !url.search && !url.hash && !url.username && !url.password,'expected site origin')
const {version,entries,bytes}=JSON.parse(readFileSync(inventory))
assert.equal(version,1)
const seen=new Set()
let requests=0,total=0
for(const {key,size,sha256} of entries) {
  assert(/^[a-f0-9]{64}$/.test(sha256))
  assert.equal(key,'objects/sha256/'+sha256.slice(0,2)+'/'+sha256)
  assert(!seen.has(key) && Number.isSafeInteger(size) && size>0)
  seen.add(key)
  const hash=createHash('sha256')
  // Split small files too so a server ignoring nonzero offsets fails.
  const step=Math.min(4*1024*1024,Math.ceil(size/2))
  for(let offset=0;offset<size;offset+=step) {
    const end=Math.min(size,offset+step)-1
    const range='bytes='+offset+'-'+end
    const response=await fetch(new URL(key,url),{headers:{Range:range,'Accept-Encoding':'identity'},
      redirect:'error',signal:AbortSignal.timeout(30000)})
    const label=key+' '+range
    assert.equal(response.status,206,label)
    assert.equal(response.headers.get('Content-Range'),'bytes '+offset+'-'+end+'/'+size,label)
    assert(!response.headers.has('Content-Encoding'),label)
    if(response.headers.has('Content-Length'))assert.equal(Number(response.headers.get('Content-Length')),end-offset+1,label)
    let received=0
    for await(const chunk of response.body) {
      received+=chunk.length
      assert(received<=end-offset+1,label)
      hash.update(chunk)
    }
    assert.equal(received,end-offset+1,label)
    total+=received
    requests++
  }
  assert.equal(hash.digest('hex'),sha256,key)
}
assert.equal(total,bytes)
assert(seen.size>0)
console.log({objects:seen.size,requests,bytes:total})
