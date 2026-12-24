// Version 3 compound files with a flat root and SummaryInformation.
const FREE=0xffffffff, END=0xfffffffe, FAT=0xfffffffd
const summary='\x05SummaryInformation'
const ceil=(n,k)=>Math.ceil(n/k)
const view=b=>new DataView(b.buffer,b.byteOffset,b.byteLength)
function wide(s) {
  const bytes=new Uint8Array(2*s.length+2)
  const d=view(bytes)
  for(let i=0;i<s.length;i++)d.setUint16(2*i,s.charCodeAt(i),true)
  return bytes
}
function properties(info) {
  const props=new Map(info.properties)
  props.set(1,{type:2,data:new Uint8Array([0xb0,4,0,0])})
  const records=[]
  let size=8+8*props.size
  for(const [id,{type,data}] of [...props].sort(([a],[b])=>a-b)){
    const value=type===31?wide(data):data
    const str=type===31||type===30
    const bytes=new Uint8Array((str?8:4)+4*ceil(value.length,4))
    const d=view(bytes)
    d.setUint32(0,type,true)
    if(str)d.setUint32(4,type===31?value.length/2:value.length,true)
    bytes.set(value,str?8:4)
    records.push({id,bytes,offset:size})
    size+=bytes.length
  }
  const b=new Uint8Array(48+size),d=view(b)
  d.setUint16(0,0xfffe,true)
  d.setUint32(4,0x20006,true)
  d.setUint32(24,1,true)
  b.set(info.fmt,28)
  d.setUint32(44,48,true)
  d.setUint32(48,size,true)
  d.setUint32(52,props.size,true)
  records.forEach(({id,bytes,offset},i)=>{
    d.setUint32(56+8*i,id,true)
    d.setUint32(60+8*i,offset,true)
    b.set(bytes,48+offset)
  })
  return b
}

export function compound(root) {
  const entries=[]
  for(const [name,s] of root.streams)entries.push({name,bytes:s.data.subarray(0,s.size)})
  if(root.properties)entries.push({name:summary,bytes:properties(root.properties)})
  entries.sort((a,b)=>a.name.length-b.name.length ||
    (a.name.toUpperCase()<b.name.toUpperCase()?-1:1))
  const mini=[],fat=[],chunks=[]
  function reserve(n,list){
    if(!n)return END
    const start=list.length
    for(let i=0;i<n;i++)list.push(i+1===n?END:start+i+1)
    return start
  }
  function add(bytes){
    const start=reserve(ceil(bytes.length,512),fat)
    if(bytes.length)chunks.push([512*(start+1),bytes])
    return start
  }
  for(const e of entries) {
    e.start=e.bytes.length<4096?reserve(ceil(e.bytes.length,64),mini):add(e.bytes)
  }
  const small=new Uint8Array(mini.length*64)
  for(const e of entries)if(e.bytes.length && e.bytes.length<4096)small.set(e.bytes,64*e.start)
  const minifat=new Uint8Array(512*ceil(mini.length,128)).fill(255)
  mini.forEach((s,i)=>view(minifat).setUint32(4*i,s,true))
  const miniStart=add(minifat)
  entries.unshift({name:'Root Entry',bytes:small,start:add(small)})
  const dir=new Uint8Array(512*ceil(entries.length,4)),dv=view(dir)
  const depth=Math.floor(Math.log2(Math.max(1,entries.length-1)))
  function tree(a,b,level){
    if(a>=b)return FREE
    const i=(a+b)>>1
    Object.assign(entries[i],{left:tree(a,i,level+1),right:tree(i+1,b,level+1),red:level>0 && level===depth})
    return i
  }
  const child=tree(1,entries.length,0)
  entries.forEach((e,i)=>{
    if(e.name.length>31)throw Error('compound name too long')
    const p=i*128
    dir.set(wide(e.name),p)
    dv.setUint16(p+64,2*e.name.length+2,true)
    dir[p+66]=i?2:5
    dir[p+67]=e.red?0:1
    dv.setUint32(p+68,e.left??FREE,true)
    dv.setUint32(p+72,e.right??FREE,true)
    dv.setUint32(p+76,i?FREE:child,true)
    if(!i && root.clsid)dir.set(root.clsid,p+80)
    dv.setUint32(p+116,e.start,true)
    dv.setUint32(p+120,e.bytes.length,true)
  })
  const dirStart=add(dir)
  const count=ceil(fat.length,127)
  if(count>109)throw Error('compound DIFAT required')
  const first=fat.length
  for(let i=0;i<count;i++)fat.push(FAT)
  const output=new Uint8Array((fat.length+1)*512),d=view(output)
  output.set([208,207,17,224,161,177,26,225])
  for(const [p,n] of [[24,62],[26,3],[28,65534],[30,9],[32,6]])d.setUint16(p,n,true)
  for(const [p,n] of [[44,count],[48,dirStart],[56,4096],[60,miniStart],[64,minifat.length/512],[68,END]])d.setUint32(p,n,true)
  output.fill(255,76,512)
  for(let i=0;i<count;i++)d.setUint32(76+4*i,first+i,true)
  for(const [p,b] of chunks)output.set(b,p)
  output.fill(255,512*(first+1))
  fat.forEach((next,i)=>d.setUint32(512*(first+1)+4*i,next,true))
  return output
}

function readProperties(bytes) {
  const d=view(bytes),base=d.getUint32(44,true),n=d.getUint32(base+4,true)
  const fmt=bytes.slice(28,44),properties=new Map()
  if(d.getUint16(0,true)!==0xfffe || n>1024)throw Error('bad summary')
  for(let i=0;i<n;i++){
    const id=d.getUint32(base+8+i*8,true)
    const p=base+d.getUint32(base+12+i*8,true)
    const type=d.getUint32(p,true)
    let data
    if(type===31||type===30){
      const end=p+8+d.getUint32(p+4,true)*(type===31?2:1)
      if(end>bytes.length)throw Error('bad summary string')
      data=bytes.slice(p+8,end)
      if(type===31)data=new TextDecoder('utf-16le').decode(data).replace(/\0$/,'')
    }else data=bytes.slice(p+4,p+(type===64?12:8))
    properties.set(id,{type,data})
  }
  return {fmt,properties}
}

export function parseCompound(bytes) {
  const d=view(bytes),u=i=>d.getUint32(i,true)
  if(bytes.length%512 || bytes.length>64<<20 || u(0)!==0xe011cfd0 || u(4)!==0xe11ab1a1 ||
     d.getUint16(30,true)!==9 || d.getUint16(32,true)!==6 || u(44)>109)throw Error('unsupported compound file')
  function sector(i){
    if(i>=bytes.length/512-1)throw Error('bad sector')
    return bytes.subarray((i+1)*512,(i+2)*512)
  }
  const fat=[]
  for(let i=0;i<u(44);i++){
    const block=view(sector(u(76+4*i)))
    for(let j=0;j<128;j++)fat.push(block.getUint32(j*4,true))
  }
  const used=new Set(),miniUsed=new Set()
  let mini,small
  function chain(start,size,isMini=false){
    const parts=[],seen=isMini?miniUsed:used
    let p=start
    while(p!==END){
      if(!Number.isInteger(p) || seen.has(p))throw Error('bad chain')
      seen.add(p)
      if(isMini){
        if((p+1)*64>small.length)throw Error('bad mini sector')
        parts.push(small.subarray(p*64,(p+1)*64))
        p=mini.getUint32(p*4,true)
      }else{
        parts.push(sector(p))
        p=fat[p]
      }
    }
    const step=isMini?64:512
    if(size>parts.length*step)throw Error('short chain')
    const result=new Uint8Array(parts.length*step)
    parts.forEach((b,i)=>result.set(b,i*step))
    return result.subarray(0,size)
  }
  const dir=chain(u(48)),dv=view(dir)
  mini=view(chain(u(60),512*u(64)))
  if(dir[66]!==5)throw Error('missing root')
  small=chain(dv.getUint32(116,true),dv.getUint32(120,true))
  const root={streams:new Map(),clsid:dir.slice(80,96)}
  for(let p=128;p<dir.length;p+=128){
    if(dir[p+66]!==2)continue
    const len=dv.getUint16(p+64,true)
    if(len<2 || len>64 || len%2)throw Error('bad directory name')
    const name=new TextDecoder('utf-16le').decode(dir.subarray(p,p+len-2))
    const size=dv.getUint32(p+120,true)
    const data=chain(dv.getUint32(p+116,true),size,size<4096)
    if(name===summary)root.properties=readProperties(data)
    else root.streams.set(name,{data,size})
  }
  return root
}
