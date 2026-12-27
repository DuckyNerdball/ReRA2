// The 3.3.6 expansion uses MO-suffixed resource keys inside expandmo99.mix.
// Use the pinned Yuri resource strings only in this session's private image.
function omegaNames(mem){
  const keys=['THEME','EVA','SOUND','AI','ART','RULES','%s','MAPSEL','MISSION']
  const offsets=[0x825d94,0x825df0,0x825e50,0x82621c,0x826254,0x826260,0x8295e8,0x830370,0x839724]
  for(const [i,key] of keys.entries()){
    const at=offsets[i],name=key+'MD.INI\0'
    if(new TextDecoder().decode(mem.subarray(at,at+name.length))!==name)
      throw Error('Unexpected Yuri resource key '+key)
    mem[at+key.length+1]=79 // O
  }
}

export async function attachOmega(x,host,meta,{extension,data},now){
  if(meta.game!=='yuri'||meta.launcher||extension.base!==0x3100000||data.length>0x100000)
    throw Error('Unexpected Ares profile')
  omegaNames(host.mem)
  host.mem.set(data,extension.base)
  for(const [slot,name] of Object.entries(extension.imports)){
    meta.imports[slot]=name
    host.put(+slot,+slot)
  }
  x.attach(extension.entry,extension.base)
  for(let i=0;i<100000;i++){
    const pc=x.run(now())
    if(pc===0x20200){
      if(!x.retval())throw Error('Ares initialization failed')
      x.enterGuest(meta.entry,0)
      return i
    }
    if(!meta.imports[pc])throw Error('Ares initialization at 0x'+pc.toString(16))
    await host.invoke(meta.imports[pc])
  }
  throw Error('Ares initialization did not finish')
}

// Only enabled for a separately staged local profile. Keep the original
// launcher filesystem separate from the MO game and its writable overlay.
export async function prepareOmega(yuri,choice,store,signal,installed){
  const {omegaContent}=await import('./omega-content.mjs')
  async function read(path,type){
    const r=await fetch('./omega/'+path,{signal})
    if(!r.ok)throw Error('Missing local MO file '+path)
    return r[type]()
  }
  const [index,extension,bytes]=await Promise.all([
    read('files.json','json'),read('meta.json','json'),read('data.bin','arrayBuffer')])
  function entries(kind){
    if(installed)return index[kind].filter(([name])=>installed.has(name)).map(([name])=>[name,installed.get(name)])
    return index[kind].map(([name,id])=>[name,{getFile:()=>read('files/'+id+'.bin','blob')}])
  }
  const source=await omegaContent({base:entries('base'),patch:entries('patch'),yuri:yuri.base,signal,merged:!!installed})
  if(choice.kind==='skirmish' && source.maps[choice.map]?.name!==choice.name)
    throw Error('Mental Omega map catalog mismatch')
  const players=choice.players??[{country:0,color:2,position:-1,team:-1},{country:3,color:1,position:-1,team:-1,ai:1}]
  const {files,campaign}=await source.prepare({...choice,players},store)
  return {launcher:yuri,files,campaign,extension,data:new Uint8Array(bytes)}
}
