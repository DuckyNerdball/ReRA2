// Exercise translated Ares code without loading a native library or publishing it.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {startup} from '../web/startup.mjs'
const root=process.argv[2]
const read=name=>readFileSync(root+'/'+name)
const meta=JSON.parse(read('meta.json'))
const module=new WebAssembly.Module(read('debug.wasm'))
const invoke=(i,...args)=>x.__indirect_function_table.get(i)(...args)
const env={invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
  _emscripten_throw_longjmp(){throw Error('unsupported longjmp')}}
const x=new WebAssembly.Instance(module,{env,wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}}).exports
x._initialize?.()
const find=name=>meta.bindings.find(row=>row[2]===name)[3]
const host=startup(x,{...meta,executable:'Ares.dll',launcher:true,entry:find('Ares_AllowSinglePlay')},
  read('data.bin'),{}, {named:new Map(),desktops:new Map(),now:()=>0})
x.enterGuest(find("Ares_AllowSinglePlay"),2)
host.put(x.stack(),0x20500)
host.put(x.stack()+4,0)
assert.equal(x.run(0),0x20500)
assert.equal(x.retval(),0x6ad2ba)
console.log('Ares_AllowSinglePlay passed')
if(process.argv.includes('--attach')){
  // FNOBODY can resume at the RET after POP ESI. Entering the previous
  // block would pop a second word and lose the caller's return address.
  const stack=x.stack()
  x.enterGuest(0x62fe43,1)
  host.put(x.stack(),0x20500)
  assert.equal(x.run(0),0x20500,'Foehn conditional resume')
  assert.equal(x.stack(),stack)
  x.attach(meta.entry,meta.base)
  for(let i=0;i<100000;i++){
    const pc=x.run(i)
    if(pc===0x20200){
      assert.notEqual(x.retval(),0)
      console.log('Ares initialized',i)
      break
    }
    const name=meta.imports[pc]
    assert(name,'Missing '+x.last().toString(16)+' -> '+pc.toString(16))
    await host.invoke(name)
    assert(i<99999,'Ares initialization timed out')
  }
}
