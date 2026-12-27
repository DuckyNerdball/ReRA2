import {compound,parseCompound} from "./compound.mjs"
const create='ole32.dll!StgCreateDocfile', open='ole32.dll!StgOpenStorage'

export async function storage(name,{x,mem,view,imports,files,state,arg,alloc,get,put}) {
  const objects=state.objects??=new Map()
  const tables=state.tables??=new Map()
  function wide(p) {
    let s=''
    for(let i=0;i<260;i++) {
      const c=view.getUint16(p+i*2,true)
      if(!c)return s
      s+=String.fromCharCode(c)
    }
    throw Error('invalid storage name')
  }
  function make(kind,object) {
    if(!tables.has(kind)) {
      const start={IStorage:0x23000,IStream:0x23100,IPropertySetStorage:0x23200,IPropertyStorage:0x23300}[kind]
      const size=kind==='IStorage'?18:14
      const table=alloc(size*4)
      for(let i=0;i<size;i++) {
        put(table+4*i,start+4*i)
        imports[start+4*i]=kind+'!'+i
      }
      tables.set(kind,table)
    }
    const p=alloc(4)
    put(p,tables.get(kind))
    objects.set(p,{kind,refs:1,...object})
    return p
  }
  if(name===create || name===open) {
    const path=wide(arg(0)),out=arg(name===create?3:5)
    if(name===open){
      put(out,0)
      try {
        const file=await files.open(path)
        const size=await file.size()
        if(size>64<<20)return x.reply(0x80030050,6)
        const parsed=parseCompound(await file.read(size))
        put(out,make('IStorage',{...parsed,path,readonly:true}))
        return x.reply(0,6)
      } catch(e) {
        if(e.message==='file missing')return x.reply(0x80030002,6)
        throw e
      }
    }
    const streams=new Map()
    put(out,make('IStorage',{path,streams}))
    return x.reply(0,4)
  }
  if(name==='ole32.dll!OleLoadFromStream' || name.startsWith('host!storageLoad')){
    const loads=state.loads??=[]
    function call(pc,stage,...args){
      const token=0x23500+stage*4
      imports[token]='host!storageLoad'+stage
      x.enterGuest(pc,args.length+1)
      put(x.stack(),token)
      args.forEach((a,i)=>put(x.stack()+4+4*i,a))
    }
    if(name==='ole32.dll!OleLoadFromStream'){
      const ptr=state.loadFree?.pop()??alloc(48)
      mem.fill(0,ptr,ptr+48)
      put(arg(2),0)
      loads.push({ptr})
      return call(get(get(arg(0))+12),1,arg(0),ptr,16,ptr+16)
    }
    const item=loads.at(-1),p=item.ptr
    const hr=x.retval()
    function finish(code) {
      ;(state.loadFree??=[]).push(loads.pop().ptr)
      return x.reply(code,3)
    }
    if(name==='host!storageLoad1'){
      if(hr<0 || get(p+16)!==16)return finish(hr<0?hr:0x8003001e)
      const pc=Number(Object.keys(imports).find(k=>imports[k]==='ole32.dll!CoCreateInstance'))
      return call(pc,2,p,0,1,arg(1),arg(2))
    }
    const instance=get(arg(2))
    if(name==='host!storageLoad2'){
      if(hr<0)return finish(hr)
      mem.set([9,1,0,0,0,0,0,0,192,0,0,0,0,0,0,70],p+20)
      return call(get(get(instance)),3,instance,p+20,p+36)
    }
    const persist=get(p+36)
    if(name==='host!storageLoad3' && hr>=0)
      return call(get(get(persist)+20),4,persist,arg(0))
    if(name==='host!storageLoad4'){
      item.status=hr
      return call(get(get(persist)+8),5,persist)
    }
    if(name==='host!storageLoad6')return finish(item.status)
    item.status??=hr
    if(item.status<0){
      put(arg(2),0)
      return call(get(get(instance)+8),6,instance)
    }
    return finish(item.status)
  }
  if(name==='ole32.dll!OleSaveToStream' || name.startsWith('host!storage')){
    const stack=state.saves??=[]
    function send(p,index,stage,...args){
      const entry=0x23400+stage*4
      imports[entry]='host!storage'+stage
      x.enterGuest(get(get(p)+index*4),args.length+2)
      put(x.stack(),entry)
      put(x.stack()+4,p)
      args.forEach((a,i)=>put(x.stack()+8+4*i,a))
    }
    if(name==='ole32.dll!OleSaveToStream'){
      const ptr=state.free?.pop()??alloc(20)
      stack.push(ptr)
      return send(arg(0),3,1,ptr)
    }
    const ptr=stack.at(-1)
    if(x.retval()>=0){
      if(name==='host!storage1')return send(arg(1),4,2,ptr,16,ptr+16)
      if(name==='host!storage2' && get(ptr+16)===16)return send(arg(0),6,3,arg(1),1)
    }
    ;(state.free??=[]).push(stack.pop())
    return x.reply(name==='host!storage2' && x.retval()>=0?0x8003001d:x.retval(),2)
  }
  const obj=objects.get(arg(0))
  if(!obj)throw Error('storage handle '+name)
  const slot=Number(name.split('!')[1])
  if(slot===0){
    const iid=get(arg(1))
    if(obj.kind==='IStorage' && iid===0x13a){
      put(arg(2),make('IPropertySetStorage',{root:obj}))
      return x.reply(0,3)
    }
    const ok=iid===0 || (obj.kind==='IStream' && iid===12)
    if(ok)obj.refs++
    put(arg(2),ok?arg(0):0)
    return x.reply(ok?0:0x80004002,3)
  }
  if(slot===1)return x.reply(++obj.refs,1)
  if(slot===2){
    if(!--obj.refs){
      if(obj.kind==='IStorage' && !obj.committed && !obj.failed && !obj.readonly)throw Error('uncommitted '+obj.path)
      objects.delete(arg(0))
    }
    return x.reply(obj.refs,1)
  }
  if(obj.kind==='IPropertySetStorage'){
    if(slot===4){
      const info=obj.root.properties
      put(arg(3),info?make('IPropertyStorage',info):0)
      return x.reply(info?0:0x80030002,4)
    }
    if(slot===3){
      const fmt=mem.slice(arg(1),arg(1)+16)
      const properties=new Map()
      obj.root.properties={fmt,properties}
      put(arg(5),make('IPropertyStorage',{properties}))
      return x.reply(0,6)
    }
  } else if(obj.kind==='IPropertyStorage'){
    if(slot===3){
      let found=false
      for(let i=0;i<arg(1);i++){
        const spec=arg(2)+i*8,val=arg(3)+i*16
        const item=obj.properties.get(get(spec+4))
        mem.fill(0,val,val+16)
        if(!item)continue
        found=true
        const {type,data}=item
        put(val,type)
        if(type===31){
          const p=alloc(2*data.length+2)
          for(let j=0;j<=data.length;j++)view.setUint16(p+2*j,data.charCodeAt(j)||0,true)
          put(val+8,p)
        }else if(type===30){
          const p=alloc(data.length)
          mem.set(data,p)
          put(val+8,p)
        }else mem.set(data,val+8)
      }
      return x.reply(found?0:1,4)
    }
    if(slot===4){
      for(let i=0;i<arg(1);i++){
        const spec=arg(2)+i*8,val=arg(3)+i*16
        const id=get(spec+4),type=get(val)&0xffff,p=get(val+8)
        if(get(spec)!==1 || ![2,3,19,30,31,64].includes(type))throw Error('property '+id+' type '+type)
        let data
        if(type===31)data=wide(p)
        else if(type===30)data=mem.slice(p,mem.indexOf(0,p)+1)
        else data=mem.slice(val+8,val+(type===64?16:12))
        obj.properties.set(id,{type,data})
      }
      return x.reply(0,5)
    }
  } else if(obj.kind==='IStorage'){
    if(slot===9){
      try {
        await files.commitSave(obj.path,compound(obj))
      } catch (e) {
        if (!files.saves) throw e
        obj.failed=true
        files.onSaveError?.(e)
        const full=e.name==='QuotaExceededError' || e.code==='ENOSPC'
        return x.reply(full?0x80030070:0x8003001d,2)
      }
      obj.committed=true
      files.onSaveCommitted?.()
      return x.reply(0,2)
    }
    if(slot===3 || slot===4){
      const key=wide(arg(1))
      if(slot===3)obj.streams.set(key,{data:new Uint8Array(128),size:0})
      const stream=obj.streams.get(key)
      put(arg(5),stream?make('IStream',{stream,pos:0}):0)
      return x.reply(stream?0:0x80030002,6)
    }
    if(slot===15){obj.clsid=mem.slice(arg(1),arg(1)+16);return x.reply(0,2)}
  } else {
    const s=obj.stream
    if(slot===8)return x.reply(0,2) // unbuffered writes in the enclosing storage
    if(slot===3 || slot===4){
      let count=arg(2)
      if(slot===4) {
        const end=obj.pos+count
        if(end>64<<20)throw Error('stream limit')
        if(end>s.data.length){
          const bytes=new Uint8Array(Math.max(end,s.data.length*2))
          bytes.set(s.data)
          s.data=bytes
        }
        s.data.set(mem.subarray(arg(1),arg(1)+count),obj.pos)
        s.size=Math.max(s.size,end)
      } else {
        count=Math.max(0,Math.min(count,s.size-obj.pos))
        mem.set(s.data.subarray(obj.pos,obj.pos+count),arg(1))
      }
      obj.pos+=count
      if(arg(3))put(arg(3),count)
      return x.reply(count===arg(2)?0:1,4)
    }
    if(slot===5){
      const base=[0,obj.pos,s.size][arg(3)]
      const pos=base+Number(view.getBigInt64(x.stack()+8,true))
      if(!Number.isSafeInteger(pos)||pos<0||pos>64<<20)return x.reply(0x80030001,5)
      obj.pos=pos
      if(arg(4))view.setBigUint64(arg(4),BigInt(pos),true)
      return x.reply(0,5)
    }
  }
  throw Error('unresolved '+name)
}
