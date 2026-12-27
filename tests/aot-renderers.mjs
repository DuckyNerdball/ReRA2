// Exercise the actual table from the private site, including duplicated slots.
// The argument is a minimal empty 1×1×1 span. No user state, maps or art are needed.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {dirname,join} from 'node:path'
import {startup} from '../web/startup.mjs'

const root=process.argv[2]
const read=name=>readFileSync(join(root,name))
const json=name=>JSON.parse(read(name))
const versions=json('versions.json')
for(const target of ['yuri','ra2','omega']){
  if(target==='omega' && !versions['mental-omega']?.omega)continue
  const game=target==='omega'?'yuri':target
  const {wasm}=json(versions[game].config)
  const base=dirname(wasm)
  const meta=json(join(base,'meta.json'))
  const binary=read(target==='omega'?'omega/debug.wasm':wasm)
  const invoke=(i,...args)=>x.__indirect_function_table.get(i)(...args)
  const env={invoke_viij:invoke,invoke_ii:invoke,invoke_vi:invoke,invoke_vii:invoke,
    _emscripten_throw_longjmp(){throw Error('unexpected longjmp')}}
  const x=new WebAssembly.Instance(new WebAssembly.Module(binary),{env,
    wasi_snapshot_preview1:{fd_close:()=>8,fd_write:()=>8,fd_seek:()=>8}}).exports
  x._initialize?.()
  const host=startup(x,meta,read(join(base,'pe.bin')),{}, {server:read(join(base,'server.bin')),named:new Map(),desktops:new Map(),now:()=>0})
  const table=game==='ra2'?0x7f9de0:0x846840
  const stack=x.stack(), span=stack-1024
  const slots=Array.from({length:32},(_,i)=>host.get(table+4*i))
  if(game==='yuri')assert.equal(slots[6],0x757980)
  assert.equal(new Set(slots).size,18)
  for(const [index,pc] of [...slots.entries()].sort(([a],[b])=>(b===6)-(a===6))){
    host.mem.fill(0,span,span+128)
    host.mem.fill(1,span+0x30,span+0x33)
    host.put(span,span+128)
    host.put(span+4,span+128)
    host.put(span+128,0xffffffff)
    if(process.env.DEBUG)console.log(index,pc.toString(16))
    x.enterGuest(pc,2)
    host.put(x.stack(),0x20500)
    host.put(x.stack()+4,span)
    assert.equal(x.run(0),0x20500,target+' slot '+index+' -> 0x'+pc.toString(16))
    x.reply(0,0)
    assert.equal(x.stack(),stack)
  }
  console.log(target,'all 32 voxel renderer slots returned with a balanced stack')
}
