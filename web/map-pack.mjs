// Read only the multiplayer catalog and its loose map records. No package
// filenames become host paths and the archive is never mounted in the game.
const latin=new TextDecoder('windows-1252')
function check(ok){
  if(!ok)throw Error('地图包损坏或缺少多人地图目录')
}

// Westwood TS/RA2 MIX filename ID. Uppercase, pad to a word, then CRC32.
function mapId(name){
  const bytes=Array.from(name.toUpperCase(),c=>c.charCodeAt(0))
  const tail=bytes.length%4
  if(tail){
    const fill=bytes[bytes.length-tail]
    bytes.push(tail)
    while(bytes.length%4)bytes.push(fill)
  }
  let crc=0xffffffff
  for(const byte of bytes){
    crc^=byte
    for(let bit=0;bit<8;bit++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)
  }
  return (~crc)>>>0
}

async function payload(bytes,offset,checksum){
  const end=bytes.length-(checksum?20:0)
  check(offset<end)
  const data=bytes.subarray(offset,end)
  if(checksum){
    const expected=new Uint8Array(await crypto.subtle.digest('SHA-1',data))
    check(expected.every((b,i)=>b===bytes[end+i]))
  }
  return data
}

// Retail bonus packs have a fixed two-record layout. Use the clear PKT
// and MAP records, both aligned to 16 bytes, without reading the private
// index. Only accept this layout with a verified MIX payload checksum.
async function retail(bytes){
  const data=await payload(bytes,116,true)
  const head=latin.decode(data.subarray(0,4096))
  const pkt=head.match(/^\[MultiMaps\]\r?\n[^\0]*?^GameMode=[\w, \t-]+\s*/im)
  check(pkt?.index===0)
  const length=pkt[0].length,start=Math.ceil(length/16)*16
  check(head.slice(length,start)===head.slice(0,start-length) && head[start]==='[')
  const tail=latin.decode(data.subarray(-96))
  const end=tail.match(/\[Digest\]\r?\n1=[A-Za-z0-9+/]{27}=\r?\n(?:\r?\n)?/i)
  check(end)
  const padding=tail.length-end.index-end[0].length
  check(padding<16 && data.length%16===0 && data.length-padding>start)
  const entries=catalog(pkt[0])
  check(entries.length===1)
  return [{...entries[0],bytes:data.subarray(start,data.length-padding)}]
}

function catalog(text){
  const sections=new Map()
  let fields
  for(const raw of text.split(/\r?\n/)){
    const line=raw.split(';',1)[0].trim()
    if(!line)continue
    if(line.startsWith('[')){
      const section=line.slice(1,-1).trim().toLowerCase()
      check(line.endsWith(']') && !sections.has(section))
      sections.set(section,fields=new Map())
    }else{
      const eq=line.indexOf('=')
      const key=line.slice(0,eq).trim().toLowerCase()
      check(fields && eq>0 && !fields.has(key))
      fields.set(key,line.slice(eq+1).trim())
    }
  }
  const names=sections.get('multimaps')
  check(names?.size && names.size<=256)
  return Array.from(names.values(),name=>{
    name=name.replace(/\.map$/i,'')
    check(/^[\w ()!'-]{1,100}$/.test(name))
    const entry=sections.get(name.toLowerCase())??sections.get(name.toLowerCase()+'.map')
    check(entry)
    return {name,entry}
  })
}

// Classic and flagged MIX archives with a clear entry table. Resolve map
// names through the PKT, independent of the order of the records.
async function records(bytes){
  check(bytes.length>=10)
  const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength)
  const at=view.getUint16(0,true)?0:4
  const flags=at?view.getUint32(0,true):0
  if(flags===0x30000)return retail(bytes)
  check(flags===0 || flags===0x10000)
  const count=view.getUint16(at,true)
  check(count>=2 && count<=4096)
  const data=await payload(bytes,at+6+12*count,flags===0x10000)
  check(data.length===view.getUint32(at+2,true))
  const files=new Map(),entries=[],ranges=[]
  for(let i=0;i<count;i++){
    const base=at+6+12*i
    const id=view.getUint32(base,true),start=view.getUint32(base+4,true)
    const end=start+view.getUint32(base+8,true)
    check(end<=data.length && !files.has(id))
    ranges.push([start,end])
    files.set(id,data.subarray(start,end))
  }
  ranges.sort((a,b)=>a[0]-b[0])
  check(ranges.every(([start],i)=>!i || start>=ranges[i-1][1]))
  for(const file of files.values()){
    if(file.length>256*1024 || !/^\s*(?:;[^\n]*\n\s*)*\[MultiMaps\]/i.test(latin.decode(file.subarray(0,4096))))continue
    for(const row of catalog(latin.decode(file))){
      const map=files.get(mapId(row.name+'.map'))
      check(map && entries.length<256)
      entries.push({...row,bytes:map})
    }
  }
  check(entries.length && new Set(entries.map(e=>e.bytes)).size===entries.length)
  return entries
}

// Keep PKT-only rules inside the saved map so that a later reload or peer
// transfer applies the same restrictions without depending on the archive.
function materialize({entry,name,bytes}){
  check(bytes.length && bytes.length<=8*1024*1024)
  const text=latin.decode(bytes)
  const section=text.match(/^\[Basic\][ \t]*(?:;[^\n]*)?\r?\n/im)
  check(section)
  const offset=section.index+section[0].length
  const basic=text.slice(offset).split(/^\s*\[/m,1)[0]
  const add=[]
  if(!/^\s*Name\s*=/im.test(basic)){
    const description=entry.get('description')
    const label=description && /^[\x20-\x7e]{1,120}$/.test(description) && !/^name:/i.test(description)?description:name
    add.push('Name='+label)
  }
  for(const field of ['MinPlayer','MaxPlayer']){
    const limit=entry.get(field.toLowerCase()+'s')
    if(limit===undefined)continue
    check(/^[1-8]$/.test(limit))
    const old=basic.match(new RegExp('^\\s*'+field+'s?\\s*=\\s*(\\d+)','im'))
    if(old)check(Number(old[1])===Number(limit))
    else add.push(field+'='+limit)
  }
  const mode=entry.get('gamemode')
  if(mode){
    check(/^[\w, \t-]{1,256}$/.test(mode))
    const old=basic.match(/^\s*GameMode\s*=([^;\r\n]*)/im)
    if(old)check(old[1].trim().toLowerCase()===mode.toLowerCase())
    else add.push('GameMode='+mode)
  }
  if(!add.length)return new Blob([bytes])
  return new Blob([bytes.subarray(0,offset),add.join('\r\n')+'\r\n',bytes.subarray(offset)])
}

export async function unpackMaps(file){
  if(file.size>64*1024*1024)throw Error('地图包超过 64 MiB')
  const rows=await records(new Uint8Array(await file.arrayBuffer()))
  return rows.map(row=>{
    try{return {name:row.name,file:materialize(row)}}
    catch(e){return {name:row.name,error:e.message}}
  })
}
