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
  if(meta.game!=='yuri'||meta.launcher||extension.base!==0x3100000||(x.regionSize?.(2) ?? data?.length)>0x100000)
    throw Error('Unexpected Ares profile')
  omegaNames(host.mem)
  if(x.initializeData){
    if(!x.initializeData(2))throw Error('Missing extension data')
  }else host.mem.set(data,extension.base)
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

// Contiguous 256 KiB runs observed during the AREDDAWN launch. Only
// prefetch matching immutable retail archives through the verified reader.
// The 60.5 MiB working set fits within warmCampaign's 64 MiB ceiling.
const sharedPages = [
  // ra2.mix
  ['896a8b64f9f1bb8ad5e0bc64fc0b8ea8c84112494761ea1a43478d10c5ef9914', [
    [0,4],[8,18],[20,23],[44,45],[53,54],[60,62],[172,173],[179,180],
    [194,195],[204,205],[211,212],[450,451],[475,476],[680,681],[744,746],[750,751],
    [998,999],[1010,1012],[1020,1021],[1028,1032],[1034,1037],[1039,1041],[1045,1046],[1049,1053],
  ]],
  // ra2md.mix
  ['69d886defad9114dd440a013b364c8c004e369b5221d1889957b49d00058559d', [
    [0,1],[20,21],[23,24],[29,30],[41,42],[113,115],[213,218],[224,232],
    [234,235],[237,238],[464,467],[470,476],[482,483],[485,496],[498,501],[533,536],
    [541,555],[559,563],[565,571],[573,581],[584,585],[587,588],[608,619],[625,627],
    [633,646],[652,657],[662,667],[680,681],[686,689],[762,766],[771,773],
  ]],
  // langmd.mix
  ['a7962ebad4bc7bfdadeb9e8800cdb5d159972f04c755865624029fae67e44789', [
    [6,7],[164,165],[177,178],[181,182],
  ]],
]

export function omegaWorkingSet(blockSize) {
  if(blockSize!==262144)return {ranges:[]}
  const ranges=sharedPages.flatMap(([digest,runs])=>runs.map(([first,last])=>
    [digest,first*blockSize,(last-first+1)*blockSize]))
  return {ranges}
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
  const [index,extension]=await Promise.all([
    read('files.json','json'),read('meta.json','json')])
  function entries(kind){
    if(installed)return index[kind].filter(([name])=>installed.has(name)).map(([name])=>[name,installed.get(name)])
    return index[kind].map(([name,id])=>[name,{getFile:()=>read('files/'+id+'.bin','blob')}])
  }
  const source=await omegaContent({base:entries('base'),patch:entries('patch'),yuri:yuri.base,signal,merged:!!installed})
  if(choice.kind==='skirmish' && !choice.custom && source.maps[choice.map]?.name!==choice.name)
    throw Error('Mental Omega map catalog mismatch')
  const players=choice.players??[{country:0,color:2,position:-1,team:-1},{country:3,color:1,position:-1,team:-1,ai:1}]
  const {files,campaign}=await source.prepare({...choice,players},store)
  return {launcher:yuri,files,campaign,extension}
}
