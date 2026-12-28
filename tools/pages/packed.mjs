// Distribute independent blocks across workers. Keep a small pool on mobile.
const workers=[]
let serial=0
function unpack(bytes){
  const max=Math.min(navigator.deviceMemory<8?2:5, Math.max(1,(navigator.hardwareConcurrency||2)-1))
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

// Invert the build-time permutation once per archive. Runs are pairs of
// original page number and count. Unlisted pages follow in natural order.
const pageSize=8192
const layouts=new WeakMap()
function layout(file){
  if(!file.startup)return
  let table=layouts.get(file)
  if(table)return table
  table=new Uint32Array(Math.ceil(file.size/pageSize))
  table.fill(0xffffffff)
  let next=0
  for(let i=0;i<file.startup.length;i+=2){
    const start=file.startup[i],end=start+file.startup[i+1]
    if(end>table.length)throw Error('Invalid archive range')
    for(let j=start;j<end;j++)table[j]=next++
  }
  for(let i=0;i<table.length;i++)if(table[i]===0xffffffff)table[i]=next++
  if(next!==table.length)throw Error('Duplicate archive page')
  layouts.set(file,table)
  return table
}

// A view must remain lazy even for nested MIX containers hundreds of MiB long.
export function view(file,chunkSize,load,signal,base=file.offset,size=file.size){
  return {
    size,readAhead:file.startup?pageSize:undefined,
    slice(start=0,end=size){
      if(!Number.isSafeInteger(start)||!Number.isSafeInteger(end)||start<0||end<start)
        throw RangeError('Invalid resource slice')
      return view(file,chunkSize,load,signal,base+Math.min(size,start),Math.max(0,Math.min(end,size)-start))
    },
    async arrayBuffer(){
      const data=new Uint8Array(size),pages=layout(file)
      for(let at=0;at<size;){
        signal?.throwIfAborted()
        const offset=base+at
        const pos=pages?pages[Math.floor(offset/pageSize)]*pageSize+offset%pageSize:offset
        const part=await load(file.parts[Math.floor(pos/chunkSize)])
        signal?.throwIfAborted()
        const start=pos%chunkSize
        const length=Math.min(size-at,part.byteLength-start,pages?pageSize-pos%pageSize:Infinity)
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
  async function read(key,meta,folder,progress,signal){
    const name=meta.name ? meta.name+'.bin?sha='+key : key+'.bin'
    const url=new URL(folder+'/'+name,import.meta.url)
    let bytes
    progress?.activity(1,0)
    try {
      const response=await fetch(url,{redirect:'error',mode:'same-origin',signal})
      if(!response.ok)throw Error('Cannot load '+url.pathname)
      if(progress && response.body){
        const stream=response.body.pipeThrough(new TransformStream({
          transform(chunk,controller){
            progress.transfer(chunk.byteLength)
            controller.enqueue(chunk)
          }
        }))
        bytes=await new Response(stream).arrayBuffer()
      } else bytes=await response.arrayBuffer()
    } finally {
      progress?.activity(-1,0)
    }
    if(await hash(bytes)!==key)throw Error('Invalid download '+url.pathname)
    progress?.activity(0,1)
    try {
      const data=await decode(bytes)
      if(data.byteLength!==meta.size||await hash(data)!==meta.digest)throw Error('Invalid XZ output')
      return data
    } finally {
      progress?.activity(0,-1)
    }
  }
  async function block(key,progress){
    const meta=blocks[key]
    if(!meta)throw Error('Unknown resource block')
    const path='pages/'+meta.digest
    const saved=await cache.get(path).catch(()=>null)
    if(saved?.size===meta.size){
      const data=await saved.arrayBuffer().catch(()=>null)
      if(data && await hash(data)===meta.digest)return {data,cached:true}
    }
    const data=await read(key,meta,'content',progress)
    await cache.put(path,new Blob([data])).catch(()=>{}) // Quota is optional.
    return {data,cached:false}
  }
  function load(key,progress){
    const hit=recent.get(key)
    if(hit){
      recent.delete(key)
      recent.set(key,hit)
      progress?.complete(key,true)
      return hit
    }
    if(pending.has(key)){
      return pending.get(key).then(data=>{
        progress?.complete(key)
        return data
      })
    }
    const promise=block(key,progress).then(({data,cached})=>{
      progress?.complete(key,cached)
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
    return promise
  }
  return {
    mount(id,signal,items=index[id].required,progress){
      const hints=manifest.warm?.[id]??[]
      const main=id==='mental-omega'?'omega':id
      const parent=id==='mental-omega'?'yuri':id
      const modules=Object.values(engines??{}).filter(e=>
        e.name===main+'.wasm'||e.name===parent+'-launcher.wasm')
      const warm=!navigator.connection?.saveData && !(navigator.deviceMemory<8)
      progress?.plan([...modules.map(e=>[e.key,e.size]),
        ...(warm?hints.map(key=>[key,blocks[key].size]):[])])
      if(warm){
        // Speculative failure is retried on demand.
        let cursor=0
        async function prefetch(){
          while(!signal.aborted && cursor<hints.length)await load(hints[cursor++],progress)
        }
        for(let i=0;i<6;i++)prefetch().catch(()=>{})
      }
      const demand=key=>load(key,progress)
      return items.map(({path,digest})=>[path,view(files[digest],chunkSize,demand,signal)])
    },
    handle(id,{path}){
      const item=index[id].required.find(entry=>entry.path===path)
      if(item)return {getFile:()=>view(files[item.digest],chunkSize,load)}
    },
    async engine(path,signal,progress){
      const route=new URL(path,document.baseURI).href
      const match=Object.keys(engines).find(name=>new URL(name,import.meta.url).href===route)
      if(!match)throw Error('Unknown engine '+path)
      const meta=engines[match]
      signal.throwIfAborted()
      const bytes=await read(meta.key,meta,'engines',progress,signal)
      progress?.complete(meta.key)
      signal.throwIfAborted()
      return new Response(bytes,{headers:{'Content-Type':'application/wasm'}})
    }
  }
}
