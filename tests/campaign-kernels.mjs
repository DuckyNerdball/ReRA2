// node tests/campaign-kernels.mjs omega old/omega.wasm new/omega.wasm
// Synthetic guests compare the same amount of simulation work, without
// rendering, sleep, sound, map files or disk I/O.
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {join} from 'node:path'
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
  return scenarios[game].prepare(x,mem,put)
}

const top=0xf00000

// Start inside the search with ESI=0. The guest receiver is at offset 0.
// Stay within the map and traverse opposite empty edges for a full slice.
function search(x,mem,put){
  const sp=top-256,grid=0x100000,cell=0x300000
  put(0x21c,0x400000)
  put(0x8871e0,0x410000)
  put(0x87f7e8+0xf4,245);put(0x87f7e8+0xf8,245);put(0x87f7e8+0x13c,grid)
  new Uint32Array(mem.buffer,mem.byteOffset+grid,262144).fill(cell)
  return ()=>{
    x.spawnThread(1,2,0x6f93de,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(0x6f93de,62)
    new Uint32Array(mem.buffer,mem.byteOffset+sp,64).fill(0)
    put(sp+0x40,-100); put(sp+0x24,100); put(sp+0x54,-100)
    put(sp+0x62,-100);put(sp+0x58,240+240*65536);put(sp+0x3c,-1)
    const pc=x.run(0)
    const index=mem.getInt32(sp+0x40,true)
    if(pc!==0x20504||index<0||index>=100)throw Error(pc.toString(16)+' '+x.last().toString(16)+' '+index)
    return index+' '+x.last()
  }
}

// Test 746 offscreen references for each invalidated rectangle. Use the
// original virtual slots and return through the caller's ordinary epilogue.
function terrain(x,mem,put){
  const actor=0x100000,vt=0x101000,type=0x102000,vector=0x103000
  const camera=0x104000,house=0x105000,sprite=0x106000,rect=0x107000
  put(0x8525ac,vector);put(0x83996c,camera);put(0x8525b8,746)
  for(let j=0;j<746;j++)put(vector+4*j,actor)
  put(actor,vt);put(vt+0x2c,0x6e4b00);put(vt+0x44,0x5d4f10);put(vt+0x124,0x6e4910);put(vt+0x84,0x6e4900)
  mem.setUint8(actor+0x7d,1)
  put(actor+0xb0,house);put(house,type);put(type+0x9c,0x41c300);put(house+0xa4,sprite)
  put(actor+0xc0,900);put(actor+0xc4,50)
  put(sprite+2,13+30*65536);put(sprite+6,2)
  for(let i=0;i<2;i++)put(sprite+12+i*24,14+7*65536)
  put(rect+8,100);put(rect+12,100)
  // Interleave offscreen buildings with terrain. The established first
  // pass scans backwards. The following building pass scans forwards.
  const entry=game==='mixed'?0x6a9f60:0x6a9e10
  if(game==='mixed'){
    const building=0x110000,methods=0x112000
    put(building,methods)
    put(methods+0x2c,0x453c40)
    put(methods+0x124,0x450dd0)
    put(methods+0xa8,0x453c70)
    put(building+0x88,128)
    put(building+0x8c,128)
    put(building+0x50c,900)
    put(building+0x510,50)
    put(building+0x514,20)
    put(building+0x518,20)
    for(let j=0;j<746;j+=5)put(vector+4*j,building)
  }
  const args=[0x20500,0,rect,rect]
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,2)
    for(let i=0;i<4;i++)put(x.stack()+i*4,args[i])
    let n=0,pc
    while((pc=x.run(0))===0x20504)n++
    if(pc!==0x20500||x.stack()!==top||n<(game==='mixed'?0:2))throw Error(pc.toString(16)+' '+x.stack()+' '+n)
    return n
  }
}

// Traverse a vector of infantry while discarding an unrelated object.
// The guest epilogue at 725a97 restores registers and returns to the
// actual iteration head. Check a whole scheduler slice with all hooks.
function detach(x,mem,put){
  const actor=0x100000,vt=0x101000,refs=0x102000,target=0x103000,vector=0x104000
  put(actor,vt)
  put(vt+0x28,0x51aa10)
  put(vt+0xc4,0x41c010)
  put(actor+0x470,refs)
  put(refs+0x10,0x4e0550)
  put(0xb0f61c,vector)
  put(0xb0f628,256)
  for(let i=0;i<256;i++)put(vector+4*i,actor)
  const varied=game==='varied'
  const buildings=game==='buildings' || varied
  if(buildings){
    put(0xb0f5bc,vector);put(0xb0f5c8,256);put(vt+0x28,0x44e8f0)
    put(actor+0xe4,0x105000);put(actor+0xe8,1);put(actor+0x520,0x106000)
    put(actor+0x66c,0x108000);put(0x108010,0x45a610)
    put(target+4,0x109000);put(0x10900c,0x410210)
    put(target,0x10a000);put(0x10a02c,0x426580)
  }
  const mobile=game==='mobile' || varied
  if(mobile){
    put(0xb0f724,vector)
    put(0xb0f730,256)
  }
  if(varied){
    // Mix five virtual methods with both types of optional reference list.
    // A nonempty list also tests carry in the saved callback flags.
    const methods=[0x44e8f0,0x425150,0x7446e0,0x41b660,0x51aa10]
    for(let i=0;i<methods.length;i++){
      const obj=actor+i*0x20000,table=vt+i*0x20000
      put(obj,table);put(table+0x28,methods[i]);put(table+0xc4,0x41c010)
      put(obj+0x470,refs)
      if(i===1)continue
      const link=obj+0x10000
      const offset=i%2?0x28:0x3c
      put(obj+(i%2?0x2bc:0x2d0),link)
      put(link+offset,link+128);put(link+offset+12,1)
      put(link+128,link+132);put(link+132,target+i-1)
    }
    for(let i=0;i<256;i++)put(vector+4*i,actor+i%methods.length*0x20000)
  }
  const args=[1,target,0,0,0,mobile?0x725947:buildings?0x725a2e:0x725ac3]
  return ()=>{
    x.spawnThread(1,2,0x725a97,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(0x725a97,args.length-2)
    for(let i=0;i<args.length;i++)put(x.stack()+i*4,args[i])
    if(x.run(0)!==0x20504)throw Error('Unexpected detach exit')
    if(varied){
      // The mixed slice ends on the return from the mobile base class.
      if(x.last()!==0x4d9978 || x.stack()!==top-60 || x.retval()!==-1)
        throw Error('Unexpected mixed detach boundary')
      return [x.last(),x.stack(),x.retval(),...new Uint32Array(mem.buffer,mem.byteOffset+top-192,48)].join(' ')
    }
    // One entry block and 82 complete infantry misses leave 73 blocks
    // of the next iteration. Resume inside the base reference checks.
    if(mobile && (x.last()!==0x707bc0 || x.stack()!==top-104 || x.retval()!==0))
      throw Error('Unexpected mobile detach boundary')
    return x.last()+' '+x.stack()+' '+x.retval()
  }
}

// A long diagonal of ordinary tiles. Follow the x87 projection and the
// visibility checks, then compare the interruption within the next tile.
function tiles(x,mem,put){
  const entry=0x6a8477,sp=top-256,grid=0x100000,cell=0x300000
  put(0x8324e0+0xf0,400);put(0x8324e0+0xf4,160);put(0x8324e0+0x138,grid)
  new Uint32Array(mem.buffer,mem.byteOffset+grid,262144).fill(cell)
  put(0xabe568,1920);put(0xabe56c,1080);put(0x7d8964,0x37f)
  put(0xa40cd4,0x310000);put(0x310000,0x320000)
  if(game==='frames'){
    put(0x320000+0x2c0,3)
    put(0x320000,0x330000);put(0x330000+0x9c,0x5293d0)
    put(0x320000+0xa4,0x340000)
    put(0x340000,2);put(0x340004,3)
    put(cell+0x11a,13);put(0x340014,0x350000);put(0x350024,4)
  }
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,62)
    new Uint32Array(mem.buffer,mem.byteOffset+sp,64).fill(0)
    put(sp+0x60,56+378*65536);put(sp+0x10,360)
    const pc=x.run(0),left=mem.getUint32(sp+0x10,true)
    // The multi-frame case must take the virtual lookup and consume
    // more blocks per tile, even when both modules use the same compiler.
    if(pc!==0x20504 || left!==(game==='frames'?130:64) || x.last()!==(game==='frames'?0x5480a5:0x77f12b))
      throw Error(pc.toString(16)+' '+x.last().toString(16)+' '+left)
    return [left,x.last(),x.stack(),mem.getUint32(sp+0x60,true)].join(' ')
  }
}

// The first cell of each triple initializes EBP. The remaining two
// enter after the initializer. The last row restores the guest stack.
function neighbors(x,mem,put){
  const entry=0x6a862a,grid=0x100000,cell=0x300000
  put(0x8324e0+0xf0,64);put(0x8324e0+0xf4,100);put(0x8324e0+0x138,grid)
  new Uint32Array(mem.buffer,mem.byteOffset+grid,262144).fill(cell)
  put(cell+0x38,0xffff)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,22)
    const sp=x.stack()
    new Uint32Array(mem.buffer,mem.byteOffset+sp,24).fill(0)
    put(sp+0x1c,40);put(sp+0x20,39);put(sp+0x54,0x20500)
    if(x.run(0)!==0x20500 || x.stack()!==top || mem.getUint32(sp+0x1c,true)!==52)
      throw Error('Unexpected neighboring tile exit')
    return [x.last(),x.stack(),x.retval(),mem.getUint32(sp+0x30,true)].join(' ')
  }
}

// The guest epilogue supplies ECX and the row loop reads a pair of
// neighboring pixels for every nonempty index. Keep all scratch data
// within the same guest stack as the original function.
function samplePair(x,mem,put){
  const entry=0x725a97,surface=0x200000,vt=0x201000,pixels=0x202000
  put(surface,vt);put(surface+4,4);put(surface+0x10,game==='byte'?1:2);put(surface+0x14,pixels)
  put(vt+0x28,0x7bae60);put(vt+0x5c,0x4115f0);put(vt+0x60,0x411570)
  put(vt+0x70,0x411630);put(vt+0x74,0x411640);put(vt+0x7c,0x411540)
  put(pixels,game==='byte'?0x34:0x1234)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,62)
    const sp=x.stack()+24
    new Uint32Array(mem.buffer,mem.byteOffset+sp-24,64).fill(0)
    put(sp-8,surface);put(sp-4,0x7569f6)
    put(sp+0x1c,surface);put(sp+0x20,500);put(sp+0x48,0x204000)
    if(x.run(0)!==0x20504)throw Error('Unexpected pixel lookup exit')
    if(x.last()!==(game==='byte'?0x7bae9d:0x7bae8b) || x.stack()!==top-256)
      throw Error('Unexpected pixel pair boundary')
    const left=mem.getUint32(sp+0x20,true)
    if(left!==260 || mem.getUint16(0xb2ff78,true)!==0x100)throw Error('Unexpected sample '+left)
    return [left,x.last(),x.stack(),x.retval(),mem.getUint32(surface+12,true)].join(' ')
  }
}

// Alternate between distinct implementations of the same virtual getters.
// The entry expects ESI to point to a vector and EBX to be its end. Place
// the vector at guest address zero and interrupt before it wraps around.
function types(x,mem,put){
  const entry=0x31217d5,actor=0x110000,vt=0x120000,type=0x130000,methods=0x140000
  for(let i=0;i<2048;i++)put(i*4,actor+0x1000*(i%2))
  for(let i=0;i<2;i++){
    put(actor+i*0x1000,vt+i*0x100)
    put(vt+i*0x100+0x88,i?0x741490:0x41c200)
    put(actor+i*0x1000+0x6c4,type+i*0x1000)
    put(type+i*0x1000,methods+i*0x100)
    put(methods+i*0x100+0x40,i?0x465db0:0x748180)
  }
  put(0x31c1ad4,0x150000)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    if(x.run(0)!==0x20504)throw Error('Unexpected type scan exit')
    return [x.last(),x.stack(),x.retval()].join(' ')
  }
}

// Test three status bytes or a global and two eligibility bytes.
// Take four guest blocks 2048 times, including the final slice boundary.
function statusBytes(x,mem,put){
  const eligible=game==='eligibility',words=2048
  const entry=eligible?0x50b730:0x4010a0,last=eligible?0x50b74d:0x4010b2
  if(eligible){
    put(0xa8b238,0);put(0x1ec,0)
  }else for(const p of [0,0x28,0x50])put(p,0xfd)
  new Uint32Array(mem.buffer,mem.byteOffset+top-8-words*4,words).fill(entry)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,words)
    if(x.run(0)!==0x20504||x.last()!==last||x.stack()!==top-8||x.retval()!==0)
      throw Error('Unexpected status check exit')
    return x.last()
  }
}

// Compare two coordinate triples with the global defaults. After 1170
// equal cases (7 blocks each), only two blocks remain for the next one.
function triples(x,mem,put){
  const entry=0x4afb80,actor=0x120000,frames=new Uint32Array(1171*2)
  for(let i=0;i<frames.length;i+=2){frames[i]=entry;frames[i+1]=actor}
  for(let i=0;i<3;i++){
    put(0x8a0790+4*i,0x80000000+i)
    put(actor+0x30+4*i,0x80000000+i)
    put(actor+0x3c+4*i,0x80000000+i)
  }
  const stack=new Uint32Array(mem.buffer,mem.byteOffset+top-8-frames.byteLength,frames.length)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,frames.length)
    stack.set(frames)
    if(x.run(0)!==0x20504||x.last()!==0x4afb96||x.stack()!==top-36||x.retval()!==actor)
      throw Error('Coordinate comparison exited at '+x.last().toString(16))
    return x.last()
  }
}

// The real scoring epilogue leaves the secondary value in ECX. Make
// that the next receiver, and interrupt mid-call at the slice boundary.
function weapon(x,mem,put){
  const entry=0x57ba5c,obj=0x20000,vt=0x30000,type=0x40000,primary=0x50000,secondary=0x60000
  put(obj,vt);put(obj+0x6c4,type)
  put(vt+0x84,0x6f3270);put(vt+0x88,0x41c200);put(vt+0x3f8,0x70e140)
  put(type+0x898,primary);put(type+0x8b4,secondary)
  put(primary+0x98,150);put(primary+0xa4,100)
  put(secondary+0x98,obj);put(secondary+0xa4,250)
  put(0x7e37b4,0x3f800000)
  const args=new Uint32Array(256)
  args[0]=obj;args[1]=0x6f3970
  for(let i=2;i<args.length;i++)args[i]=i%2?-1:0x6f3970
  const stack=new Uint32Array(mem.buffer,mem.byteOffset+top-args.byteLength,args.length)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,args.length-2)
    stack.set(args)
    if(x.run(0)!==0x20504 || x.stack()<top-600)throw Error('Unexpected weapon scoring exit')
    return [x.last(),x.stack(),x.retval()].join(' ')
  }
}

// Use the original row prologue, depth test and palette. Interrupt a
// long row and compare every written byte as well as the resumed block.
function depth(x,mem,put){
  const ra2=game==='depth-ra2',entry=ra2?0x5de864:0x57ba5c
  const palette=0x100000,table=0x140000,buf=0x200000,vt=0x210000
  const source=0x220000,z=0x230000,light=0x240000,dst=0x250000
  put(ra2?0x839c6c:0x887644,buf);put(ra2?0x8315b4:0x87e8a4,buf)
  put(buf+28,dst);put(vt+4,palette);put(vt+8,table)
  for(let j=0;j<4096;j++){
    mem.setUint8(source+j,j%7?j:0)
    mem.setUint16(z+2*j,j%5?140:22,true)
    mem.setUint16(light+2*j,j%16,true)
    mem.setUint16(table+2*j,(j%16)<<8,true)
    mem.setUint16(palette+2*j,31*j,true)
  }
  const args=[vt,ra2?0x488870:0x494b60,0x20500,dst,source,4096,60,z,light,0,0]
  let first=true
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,args.length-2)
    for(let i=0;i<args.length;i++)put(x.stack()+i*4,args[i])
    if(x.run(0)!==0x20504)throw Error('Unexpected depth row exit')
    if(first){
      first=false
      const pixels=new Uint16Array(mem.buffer,mem.byteOffset+dst,4096)
      assert.equal(pixels[1],257*31)
      return [x.last(),x.stack(),x.retval(),pixels.join(',')].join(' ')
    }
  }
}

function references(x,mem,put){
  const ra2=game.endsWith('-ra2')
  const entry=ra2?0x5de864:0x57ba5c,query=ra2?0x4ce260:0x4e0550
  const vector=0x100000,data=0x110002,key=0x120000
  put(vector+4,data);put(key,0xdeadbeef)
  function start(count){
    put(vector+16,count)
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,2)
    put(top-16,vector);put(top-12,query);put(top-4,key)
  }
  // Unaligned loads, each lane, the final scalar tail and slice boundaries.
  for(const count of [1,4,5,9,4095,4096,8193]){
    for(const index of [-1,0,1,2,3,4,5,6,7,count-1]){
      if(index>=count)continue
      if(index>=0)put(data+4*index,0xdeadbeef)
      start(count)
      let pc=x.run(0)
      for(let n=0;n<3 && pc===0x20504;n++)pc=x.run(0)
      assert.equal(pc,0x20500)
      assert.equal(x.retval(),index)
      assert.equal(x.stack(),top)
      if(index>=0)put(data+4*index,0)
    }
  }
  return ()=>{
    start(8193)
    if(x.run(0)!==0x20504)throw Error('Unexpected reference scan exit')
    return [x.last(),x.stack(),x.retval()].join(' ')
  }
}

function handler(x,mem,put){
  const entry=0x45ec90,words=1700
  put(0xef0,3)
  put(0x8192b8+12,42)
  const stack=new Uint32Array(mem.buffer,mem.byteOffset+top-8-4*words,words)
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,words)
    stack.fill(entry)
    if(x.run(0)!==0x20504||x.last()!==0x3115310||x.stack()!==top-8-4*(words-1638)-52)
      throw Error('Unexpected callback exit')
    return [x.last(),x.stack(),x.retval()].join(' ')
  }
}

function sprite(x,mem,put){
  const ra2=game.endsWith('-ra2'),shadow=game.startsWith('shadow')
  const entry=ra2?0x5de864:0x57ba5c
  const method=shadow?(ra2?0x48a6c0:0x496820):(ra2?0x48b0c0:0x497fd0)
  const palette=0x100000,table=0x140000,buf=0x200000,vt=0x210000
  const source=0x220000,z=0x230000,light=0x240000,dst=0x250000,h=0x260000
  put(ra2?0x839c6c:0x887644,buf);put(ra2?0x8315b4:0x87e8a4,buf)
  put(buf+28,dst);put(vt+4,shadow?0x7bde:palette);put(vt+8,table)
  const args=[vt,method,0x20500,dst,source,4096,0,60,z,light,0,0,h]
  const colors=new Uint16Array(mem.buffer,mem.byteOffset+dst,4096)
  const depths=new Uint16Array(mem.buffer,mem.byteOffset+z,4096)
  for(let i=0;i<4096;i++){
    mem.setUint8(source+i,i%11===3?0:i%11===4?3:1)
    mem.setInt8(h+i,i%7-3)
    mem.setUint16(light+2*i,i%16,true)
    mem.setUint16(table+2*i,(i%16)<<8,true)
    mem.setUint16(palette+2*i,31*i,true)
  }
  let first=true
  return ()=>{
    x.spawnThread(1,2,entry,0,top-65536,top)
    x.selectThread(1)
    x.enterGuest(entry,args.length-2)
    for(let i=0;i<args.length;i++)put(x.stack()+i*4,args[i])
    colors.fill(65535);depths.fill(61)
    if(x.run(0)!==0x20504)throw Error('Unexpected sprite exit')
    if(first){
      first=false
      assert.equal(colors[3],65535)
      assert.equal(colors[6],shadow?0x7bde:((6<<8)|1)*31)
      return [x.last(),x.stack(),x.retval(),colors.join(','),depths.join(',')].join(' ')
    }
  }
}

const scenarios={
  references:{prepare:references,runs:256,label:'reference scan slices'},
  'references-ra2':{prepare:references,runs:256,label:'reference scan slices'},
  handler:{prepare:handler,runs:256,label:'callback slices'},
  shadow:{prepare:sprite,runs:256,label:'shadow slices'},
  'shadow-ra2':{prepare:sprite,runs:256,label:'shadow slices'},
  lit:{prepare:sprite,runs:256,label:'lit sprite slices'},
  'lit-ra2':{prepare:sprite,runs:256,label:'lit sprite slices'},
  depth:{prepare:depth,runs:256,label:'depth row slices'},
  'depth-ra2':{prepare:depth,runs:256,label:'depth row slices'},
  weapon:{prepare:weapon,runs:256,label:'weapon scoring slices'},
  eligibility:{prepare:statusBytes,runs:256,label:'eligibility slices'},
  frames:{prepare:tiles,runs:256,label:'multi-frame tile slices'},
  triples:{prepare:triples,runs:256,label:'coordinate comparison slices'},
  status:{prepare:statusBytes,runs:256,label:'status test slices'},
  tiles:{prepare:tiles,runs:256,label:'tile projection slices'},
  byte:{prepare:samplePair,runs:256,label:'8-bit pixel pair slices'},
  varied:{prepare:detach,runs:512,label:'mixed reference slices'},
  pair:{prepare:samplePair,runs:256,label:'pixel pair slices'},
  neighbors:{prepare:neighbors,runs:4096,label:'neighbor scans'},
  types:{prepare:types,runs:256,label:'type scan slices'},
  ra2:{prepare:terrain,runs:256,label:'rectangles'},
  mixed:{prepare:terrain,runs:256,label:'building passes'},
  omega:{prepare:search,runs:1024,label:'search slices'},
  yuri:{prepare:search,runs:1024,label:'search slices'},
  mobile:{prepare:detach,runs:512,label:'mobile reference slices'},
  buildings:{prepare:detach,runs:512,label:'building reference slices'},
  detach:{prepare:detach,runs:512,label:'detach slices'}
}
let game=process.argv[2]
if(game==='--verify'){
  for(const engine of ['ra2','omega','yuri']){
    const file=join(process.argv[3],engine+'.wasm')
    for(const task of ['references','lit','shadow']){
      game=task+(engine==='ra2'?'-ra2':'')
      prepare(file)()
    }
    if(engine==='omega'){
      for(game of ['handler','mobile','varied','byte','pair'])prepare(file)()
    }
    console.log(engine,'reference scans and sprite checks OK')
  }
  process.exit(0)
}
assert(Object.hasOwn(scenarios,game))
const {runs,label}=scenarios[game]
const hosts=process.argv.slice(3).map(prepare)
assert.equal(hosts.length,2)
const times=hosts.map(()=>[])
assert.equal(hosts[0](),hosts[1]())
for(let round=0;round<14;round++){
  for(let j=0;j<2;j++){
    const i=j^(round&1),run=hosts[i]
    const start=performance.now()
    for(let line=0;line<runs;line++)run()
    if(round>=4)times[i].push(performance.now()-start)
  }
}
console.log(game,'median ms for',runs,label,...times.map(t=>{
  t.sort((a,b)=>a-b)
  return ((t[4]+t[5])/2).toFixed(3)
}))
