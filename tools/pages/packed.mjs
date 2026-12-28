// Distribute independent blocks across workers. Keep a small pool on mobile.
const workers=[]
let serial=0
function unpack(bytes){
  const max=Math.min(3, Math.max(1,(navigator.hardwareConcurrency||2)-1))
  let slot=workers.find(s=>!s.jobs.size)
  if(!slot && workers.length<max){
    const worker=new Worker(new URL('./unpack.js',import.meta.url))
    const jobs=new Map()
    slot={worker,jobs}
    workers.push(slot)
    worker.onmessage=({data:{id,buffer,error}})=>{
      const job=jobs.get(id)
      jobs.delete(id)
      if(error)job.reject(Error(error))
      else job.resolve(buffer)
    }
    worker.onerror=()=>{
      for(const job of jobs.values())job.reject(Error('Cannot start XZ decoder'))
      jobs.clear()
      worker.terminate()
      workers.splice(workers.indexOf(slot),1)
    }
  }
  slot??=workers.reduce((a,b)=>a.jobs.size<=b.jobs.size?a:b)
  return new Promise((resolve,reject)=>{
    const id=serial++
    slot.jobs.set(id,{resolve,reject})
    slot.worker.postMessage({id,bytes},[bytes])
  })
}

async function hash(data){
  const bytes=new Uint8Array(await crypto.subtle.digest('SHA-256',data))
  return Array.from(bytes,b=>b.toString(16).padStart(2,'0')).join('')
}

// A view must remain lazy even for nested MIX containers hundreds of MiB long.
export function view(file,chunkSize,load,signal,base=file.offset,size=file.size){
  return {
    size,
    slice(start=0,end=size){
      if(!Number.isSafeInteger(start)||!Number.isSafeInteger(end)||start<0||end<start)
        throw RangeError('Invalid resource slice')
      return view(file,chunkSize,load,signal,base+Math.min(size,start),Math.max(0,Math.min(end,size)-start))
    },
    async arrayBuffer(){
      const data=new Uint8Array(size)
      for(let at=0;at<size;){
        signal?.throwIfAborted()
        const pos=base+at
        const part=await load(file.parts[Math.floor(pos/chunkSize)])
        signal?.throwIfAborted()
        const start=pos%chunkSize
        const length=Math.min(size-at,part.byteLength-start)
        if(length<=0)throw Error('Incomplete resource')
        data.set(new Uint8Array(part,start,length),at)
        at+=length
      }
      return data.buffer
    },
    async text(){return new TextDecoder().decode(await this.arrayBuffer())}
  }
}

export function packed(index,manifest,cache,decode=unpack){
  const {files,chunkSize,engines,blocks}=manifest
  const pending=new Map(), recent=new Map()
  const limit=(navigator.deviceMemory<8?96:224)*1024*1024
  let resident=0
  async function read(key,meta,folder){
    const name=meta.name ? meta.name+'.bin?sha='+key : key+'.bin'
    const url=new URL(folder+'/'+name,import.meta.url)
    const response=await fetch(url,{redirect:'error',mode:'same-origin'})
    if(!response.ok)throw Error('Cannot load '+url.pathname)
    const bytes=await response.arrayBuffer()
    if(await hash(bytes)!==key)throw Error('Invalid download '+url.pathname)
    const data=await decode(bytes)
    if(data.byteLength!==meta.size||await hash(data)!==meta.digest)throw Error('Invalid XZ output')
    return data
  }
  async function block(key){
    const meta=blocks[key]
    if(!meta)throw Error('Unknown resource block')
    const path='pages/'+meta.digest
    const saved=await cache.get(path).catch(()=>null)
    if(saved?.size===meta.size){
      const data=await saved.arrayBuffer().catch(()=>null)
      if(data && await hash(data)===meta.digest)return data
    }
    const data=await read(key,meta,'content')
    await cache.put(path,new Blob([data])).catch(()=>{}) // Quota is optional.
    return data
  }
  function load(key){
    const hit=recent.get(key)
    if(hit){
      recent.delete(key)
      recent.set(key,hit)
      return hit
    }
    if(!pending.has(key)){
      const promise=block(key).then(data=>{
        recent.set(key,data)
        resident+=data.byteLength
        while(resident>limit){
          const oldest=recent.keys().next().value
          resident-=recent.get(oldest).byteLength
          recent.delete(oldest)
        }
        return data
      }).finally(()=>pending.delete(key))
      pending.set(key,promise)
    }
    return pending.get(key)
  }
  return {
    mount(id,signal){
      // Only warm archive blocks shared by campaign and skirmish cold starts.
      // A failed hint never prevents a subsequent demand read from retrying.
      if(!navigator.connection?.saveData && !(navigator.deviceMemory<8)){
        const hints=manifest.warm?.[id]??[]
        let cursor=0
        async function warm(){
          while(!signal.aborted && cursor<hints.length)await load(hints[cursor++])
        }
        for(let i=0;i<3;i++)warm().catch(()=>{})
      }
      return index[id].required.map(({path,digest})=>[path,view(files[digest],chunkSize,load,signal)])
    },
    handle(id,{path}){
      const item=index[id].required.find(entry=>entry.path===path)
      if(item)return {getFile:()=>view(files[item.digest],chunkSize,load)}
    },
    async engine(path,signal){
      const route=new URL(path,document.baseURI).href
      const match=Object.keys(engines).find(name=>new URL(name,import.meta.url).href===route)
      if(!match)throw Error('Unknown engine '+path)
      const meta=engines[match]
      signal.throwIfAborted()
      const bytes=await read(meta.key,meta,'engines')
      signal.throwIfAborted()
      return new Response(bytes,{headers:{'Content-Type':'application/wasm'}})
    }
  }
}
