// Compare the CPU conversion stage only. No canvas or refresh-rate assumptions.
import {readFileSync} from 'node:fs'
import {simdSurface} from '../web/rgb565.mjs'
import assert from 'node:assert/strict'
const w=1920,h=1080,pitch=2*w
function prepare(path){
  const module=new WebAssembly.Module(readFileSync(path))
  const imports={}
  for(const {module:mod,name} of WebAssembly.Module.imports(module))
    (imports[mod]??={})[name]=()=>{throw Error(name)}
  const x=new WebAssembly.Instance(module,imports).exports
  x._initialize?.()
  const offset=(x.initGuest?.(0,320)??0)+0x4000000
  const a=new Uint8Array(x.memory.buffer,offset,pitch*h)
  const b=new Uint8Array(x.memory.buffer,offset+a.length,a.length)
  for(let i=0;i<a.length;i++){
    a[i]=(i*37)^(i>>9)
    b[i]=a[i]^255
  }
  const sparse=new Uint8Array(x.memory.buffer,offset+2*a.length,a.length)
  sparse.set(a)
  for(let i=0;i<sparse.length;i+=128)sparse[i]^=255
  const {update,data}=simdSurface(x,w,h)
  return {data,run(n,area,name){
    const alternate=name==='static'?a:name==='sparse'?sparse:b
    const start=performance.now()
    for(let i=0;i<n;i++)update(i&1?alternate:a,pitch,area)
    return (performance.now()-start)/n
  }}
}
const hosts=process.argv.slice(2).map(prepare)
assert.equal(hosts.length,2)
for(const [name,n,area] of [['full',48],['strip',320,[0,0,128,h]],['cursor',30000,[3,11,35,43]],['sparse',80],['static',160]]){
  const samples=[[],[]]
  for(let round=0;round<8;round++){
    for(let j=0;j<2;j++){
      const i=j^(round&1)
      const ms=hosts[i].run(n,area,name)
      if(round>=2)samples[i].push(ms)
    }
    assert.deepEqual(hosts[0].data,hosts[1].data)
  }
  console.log(name,...samples.map(a=>{a.sort((a,b)=>a-b);return ((a[2]+a[3])/2).toFixed(6)}))
}
