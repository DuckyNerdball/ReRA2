// node tests/omega-pixel-speed.mjs old/omega.wasm new/omega.wasm
// Both Yuri and MO use this depth-tested sprite row. Include rows crossing
// an 8192-block slice and verify their actual RGB565 output before timing.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'

const width=1920
function prepare(path){
  const module=new WebAssembly.Module(readFileSync(path))
  const imports={}
  for(const {module:mod,name} of WebAssembly.Module.imports(module))
    (imports[mod]??={})[name]=()=>{throw Error(name)}
  const x=new WebAssembly.Instance(module,imports).exports
  x._initialize?.()
  const base=x.initGuest(0,320)
  const mem=new DataView(x.memory.buffer,base)
  const put=(p,v)=>mem.setUint32(p,v,true)
  const top=0xf00000,src=0x110000,dst=0x120000,z=0x130000,light=0x140000
  // spawnThread starts ECX at zero. Use guest offsets 4 and 8 for
  // the two lookup tables of this isolated synthetic receiver.
  put(4,0x150000)
  put(8,0x160000)
  for(const [global,plane] of [[0x887644,z],[0x87e8a4,light]]){
    put(global,plane-256)
    put(plane-256+28,plane+2*width)
    put(plane-256+32,2*width)
  }
  const expected=new Uint16Array(width)
  for(let n=0;n<256;n++){
    mem.setUint16(0x160000+2*n,(n&1)<<8,true)
    for(let shade=0;shade<2;shade++)mem.setUint16(0x150000+512*shade+2*n,n+shade*1024,true)
  }
  for(let i=0;i<width;i++){
    const index=i%7?i%256:0
    mem.setUint8(src+i,index)
    mem.setUint16(z+2*i,i%5?2:1,true)
    mem.setUint16(light+2*i,i%256,true)
    if(i%5 && index)expected[i]=index+(i&1)*1024
  }
  const args=[0x20500,dst,src,width,1,z,light,0,0]
  function row(){
    x.spawnThread(1,2,0x494b60,0,top-65536,top)
    x.selectThread(1)
    const sp=top-args.length*4
    x.enterGuest(0x494b60,args.length-2)
    for(let i=0;i<args.length;i++)put(sp+i*4,args[i])
    const first=x.run(0)
    if(first!==0x20504 || x.run(0)!==0x20500 || x.stack()!==top)throw Error('Wrong row exit')
  }
  row()
  assert.deepEqual(new Uint16Array(x.memory.buffer,base+dst,width),expected)
  return row
}

const hosts=process.argv.slice(2).map(prepare)
assert.equal(hosts.length,2)
const times=[[],[]]
for(let round=0;round<14;round++){
  for(let j=0;j<2;j++){
    const i=j^(round&1),run=hosts[i]
    const start=performance.now()
    for(let line=0;line<1080;line++)run()
    if(round>=4)times[i].push(performance.now()-start)
  }
}
console.log('Median ms per 1080 rows',...times.map(t=>{
  t.sort((a,b)=>a-b)
  return ((t[4]+t[5])/2).toFixed(3)
}))
