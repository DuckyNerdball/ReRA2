// Enter alternating ordinary and inline return blocks in a synthetic
// guest stack. Include a return to the host exactly on the slice boundary.
import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'
const module=new WebAssembly.Module(readFileSync(process.argv[2]??'build/engines/omega.wasm'))
const x=new WebAssembly.Instance(module).exports
x._initialize()
const base=x.initGuest(0,320)
const memory=new DataView(x.memory.buffer,base)
const top=x.stack()
const put=(p,n)=>memory.setUint32(p,n,true)
for(const n of [1,2,3,8191,8192,8193,16384,16391]){
  const entries=[],offsets=[0]
  for(let i=0;i<n;i++){
    // The last two RET instructions also update EAX.
    const [pc,words]=i%71===7?[0x5657d5,2]:i%3===0?[0x5f527a,3]:
      i%3===1?[0x459ec0,1]:[0x7cdad0,1]
    entries.push(pc)
    offsets.push(offsets.at(-1)+4*words)
  }
  x.enterGuest(entries[0],offsets.at(-1)/4)
  const sp=x.stack()
  assert.equal(sp+offsets.at(-1),top)
  for(let i=0;i<n;i++)put(sp+offsets[i],entries[i+1]??0x20500)
  for(let end=8192;end<=n;end+=8192){
    assert.equal(x.run(0),0x20504)
    assert.equal(x.stack(),sp+offsets[end])
    assert.equal(x.last(),entries[end-1])
  }
  assert.equal(x.run(0),0x20500)
  assert.equal(x.stack(),top)
  assert.equal(x.last(),entries.at(-1))
}
console.log('MO ordinary returns, inline dispatcher and 8192-block boundaries OK')

// Let three guest threads produce distinct flags, then suspend each one.
// MOV/RET leaves every flag alone. At the exact boundary the real Ares
// trampoline will have saved EFLAGS, without running its handler yet.
const hook=0x7177c0,leaf=0x4010b5
for(const [slot,entry] of [[1,leaf],[2,0x4010b2],[3,0x4015f2]]){
  const end=top-slot*0x20000
  x.spawnThread(slot,slot+1,entry,0,end-0x10000,end)
  x.selectThread(slot)
  // OR EAX,-1 also pops ESI before RET. Put a dummy word above the
  // initial return address supplied by spawnThread.
  if(slot===3)x.enterGuest(entry,1)
  assert.equal(x.run(0),0x20500)
}
for(const [slot,expected] of [[2,0x46],[3,0x86],[1,0x02]]){
  x.selectThread(slot)
  const end=x.stack()
  x.enterGuest(leaf,8191)
  for(let p=x.stack();p<end-4;p+=4)put(p,leaf)
  put(end-4,hook)
  assert.equal(x.run(0),0x20504)
  assert.equal(x.last(),hook)
  assert.equal(x.stack(),end-52)
  assert.equal(memory.getUint32(end-40,true),hook)
  assert.equal(memory.getUint32(end-36,true),expected)
}
console.log('MO thread flags and Ares EFLAGS snapshots OK')

// Interrupt each path of the eligibility check at every block, including
// the common return reached by testing either of two object bytes.
const entry=0x50b730,ret=0x50b752
for(const [global,bytes,result,path] of [
  [0x123400,0x0302,0x123402,[entry,ret]],
  [0,0x0002,1,[entry,0x50b73f,0x50b750]],
  [0,0x0300,1,[entry,0x50b73f,0x50b743,0x50b750]],
  [0,0,0,[entry,0x50b73f,0x50b743,0x50b74d]]
]){
  put(0xa8b238,global)
  put(0x1ec,bytes)
  for(const remaining of [0,1,2,3,4,5,8192]){
    const prefix=8192-remaining,end=top-0x100000
    x.spawnThread(4,5,prefix?ret:entry,0,end-0x10000,end)
    x.selectThread(4)
    if(prefix){
      x.enterGuest(ret,prefix)
      for(let p=x.stack();p<end-12;p+=4)put(p,ret)
      put(end-12,entry)
    }
    if(remaining<=path.length){
      assert.equal(x.run(0),0x20504)
      assert.equal(x.last(),remaining?path[remaining-1]:ret)
      assert.equal(x.stack(),remaining===path.length?end-4:end-8)
    }
    assert.equal(x.run(0),0x20500)
    assert.equal(x.last(),path.at(-1))
    assert.equal(x.stack(),end-4)
    assert.equal(x.retval(),result)
  }
}
console.log('MO eligibility branches, shared return and partial slices OK')

// Interrupt both redraw passes just before and after the virtual type
// query. Include an unpredicted guest function with the same result.
for(const [start,compare] of [[0x6d9816,0x6d982a],[0x6d981a,0x6d982a],
                               [0x6d9968,0x6d997c],[0x6d996c,0x6d997c]]){
  const saved=start===0x6d9816 || start===0x6d9968
  const end=top-0x180000,sp=end-80,zero=0x4010b2
  const list=0x300000,obj=0x310000,vt=0x320000
  put(0x8a0394,list);put(0x8a03a0,1);put(list,obj);put(obj,vt)
  memory.setUint8(obj+0x6e7,1);memory.setUint8(0xa8ed6b,0)
  for(const [getter,kind] of [[0x459ec0,6],[0x426580,4],[0x746e20,1],[0x523340,15],[leaf,1]]){
    put(vt+0x2c,getter)
    for(let left=0;left<=3;left++){
      const prefix=8192-left,base=sp+(saved?16:0)
      x.spawnThread(5,6,zero,0,end-65536,end)
      x.selectThread(5)
      x.enterGuest(zero,prefix+(x.stack()-base)/4)
      for(let p=x.stack();p<base-4;p+=4)put(p,zero)
      put(base-4,start);put(sp+64,0x20500);put(sp+72,0)
      assert.equal(x.run(0),0x20504)
      assert.equal(x.last(),[zero,start,getter,compare][left])
      assert.equal(x.stack(),[base,sp-4,sp,sp][left])
      if(left>=2)assert.equal(x.retval(),kind)
      assert.equal(x.run(0),0x20500)
      assert.equal(x.stack(),end)
    }
  }
}
console.log('MO redraw type queries, virtual fallback and slice boundaries OK')
