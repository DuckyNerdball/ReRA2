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
  x.initializeData?null:read('data.bin'),{}, {named:new Map(),desktops:new Map(),now:()=>0})
if(x.initializeData){
  // This isolated extension test skips attachOmega. Bind its imports only
  // after installing the extension region, just like the combined host.
  assert(x.initializeData(2))
  for(const slot of Object.keys(meta.imports))host.put(+slot,+slot)
}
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
  if (x.runBatch) {
    // A single return into another import must charge one scheduler tick,
    // even at 32-bit overflow. Stop before the next call at the limit.
    const cell=stack-1024,rect=cell+16
    const surface=x.ddCreate(0x40000,8,8,16)
    assert.ok(surface)
    const words=[0x7e11c8,surface,0x7e11cc,cell,0x7e14b4,cell,0x20500,rect,-1,-2,10,14]
    for(let limit=0;limit<=4;limit++){
      x.enterGuest(0x21160,words.length)
      words.forEach((word,i)=>host.put(x.stack()+4*i,word))
      host.put(cell,0xffffffff)
      assert.equal(x.runBatch(0,limit),[0x21160,0x7e11c8,0x7e11cc,0x7e14b4,0x20500][limit])
      assert.equal(x.batchCount(),limit)
      assert.equal(host.get(cell),limit===2?0:0xffffffff)
      assert.equal(x.runBatch(0,31),0x20500)
      assert.equal(x.batchCount(),4-limit)
      assert.equal(x.retval(),1)
      assert.equal(x.stack(),stack)
      assert.deepEqual([0,4,8,12].map(i=>host.get(rect+i)|0),[-1,-2,10,14])
    }
    const enter=0x7e11e8,leave=0x7e11ec,lock=stack-2048
    // Import ranges still report unknown addresses to the host. In
    // particular an unrecognized PC must never count as a successful call.
    for (const pc of [0x21000,0x22fff,0x7e1000,0x7e1fff]){
      x.enterGuest(pc,1)
      host.put(x.stack(),0x20500)
      assert.equal(x.runBatch(0,31),pc)
      assert.equal(x.batchCount(),0)
      assert.equal(x.stack(),stack-4)
      x.reply(0,0)
    }
    const call=(pc,...args)=>{
      const before=x.stack()
      x.enterGuest(pc,args.length+1)
      host.put(x.stack(),0x20500)
      args.forEach((v,i)=>host.put(x.stack()+4*(i+1),v))
      assert.equal(x.runBatch(0,31),0x20500)
      assert.equal(x.batchCount(),1)
      assert.equal(x.stack(),before)
      return x.retval()
    }
    const fields=()=>[4,8,12].map(i=>host.get(lock+i)>>>0)
    host.put(lock+4,-1)
    host.put(lock+8,0)
    host.put(lock+12,0)
    for (const [pc,depth] of [[enter,1],[enter,2],[leave,1],[leave,0]]) {
      assert.equal(call(pc,lock),0)
      assert.deepEqual(fields(),[(depth-1)>>>0,depth,depth?1:0])
    }
    // A reused slot can have a different ID. The stored owner follows
    // spawnThread even if the guest later changes its copy in the TEB.
    x.spawnThread(1,19,0x20500,0,host.mem.length-65536,host.mem.length-64)
    x.selectThread(1)
    host.put(0x11024,31)
    assert.equal(call(enter,lock),0)
    assert.deepEqual(fields(),[0,1,19])
    assert.equal(call(leave,lock),0)
    x.selectThread(0)
    // Stop before unlocking if the scheduler is due to rotate threads.
    x.enterGuest(enter,4)
    const pair=[leave,lock,0x20500,lock]
    pair.forEach((word,i)=>host.put(x.stack()+4*i,word))
    assert.equal(x.runBatch(0,1),leave)
    assert.equal(x.batchCount(),1)
    assert.deepEqual(fields(),[0,1,1])
    assert.equal(x.runBatch(0,1),0x20500)
    assert.equal(x.batchCount(),1)
    assert.deepEqual(fields(),[0xffffffff,0,0])
    assert.equal(x.stack(),stack)
    // A rejected operation must reach JS with the original stack and lock.
    for (const [pc,depth,owner] of [[enter,1,2],[leave,1,2],[leave,0,0],[enter,0xffffffff,1]]) {
      host.put(lock+4,depth-1)
      host.put(lock+8,depth)
      host.put(lock+12,owner)
      const original=fields()
      x.enterGuest(pc,2)
      host.put(x.stack(),0x20500)
      host.put(x.stack()+4,lock)
      assert.equal(x.runBatch(0,31),pc)
      assert.equal(x.batchCount(),0)
      assert.equal(x.stack(),stack-8)
      assert.equal(host.arg(0),lock)
      assert.deepEqual(fields(),original)
      x.reply(0,1)
    }
    for(const [addr,len,bad] of [[0,0,0],[0,1,1],[65536,4,0],[0xffffffff,5,1],
                               [host.mem.length-4,4,0],[host.mem.length-4,5,1]]){
      assert.equal(call(0x7e115c,addr,len),bad)
    }
    for (const pc of [0x21160,0x7e11c8,0x7e11cc,0x7e14b4,enter,leave]){
      x.enterGuest(pc,2)
      host.put(x.stack(),0x20500)
      host.put(x.stack()+4,0xffffffff)
      assert.equal(x.runBatch(0,31),pc)
      assert.equal(x.batchCount(),0)
      assert.equal(x.stack(),stack-8)
      x.reply(0,1)
    }
  }
  x.enterGuest(0x62fe43,1)
  host.put(x.stack(),0x20500)
  assert.equal(x.run(0),0x20500,'Foehn conditional resume')
  assert.equal(x.stack(),stack)
  // The two renderer banks at 0x846840 share slots. An empty span
  // exercises each indirect entry without reading any art or palette.
  const span=stack-1024
  host.mem.fill(0,span,span+64)
  for(const pc of [0x756dd0,0x756f80,0x757120,0x757360,0x7575a0,0x757790,
                   0x757980,0x757bf0,0x757e70,0x758030,0x7581f0,0x758430]){
    x.enterGuest(pc,2)
    host.put(x.stack(),0x20500)
    host.put(x.stack()+4,span)
    assert.equal(x.run(0),0x20500,'renderer '+pc.toString(16))
    x.reply(0,0) // caller pops the span argument
    assert.equal(x.stack(),stack)
  }
  for(const pc of [0x40d260,0x50ff40,0x6f25d0]){
    x.enterGuest(pc,1)
    host.put(x.stack(),0x20500)
    assert.equal(x.run(0),0x20500,'destructor '+pc.toString(16))
    assert.equal(x.stack(),stack)
  }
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
