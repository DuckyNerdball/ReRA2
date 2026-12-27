// Synthetic clear-index MIX for import and real two-seat browser tests.
import {crc32} from 'node:zlib'
import {createHash} from 'node:crypto'

function id(name){
  const bytes=Buffer.from(name.toUpperCase())
  const n=bytes.length%4
  if(!n)return crc32(bytes)
  const tail=Buffer.alloc(4-n,bytes.at(-n))
  tail[0]=n
  return crc32(Buffer.concat([bytes,tail]))
}

export function pack(rows,{classic=false,checksum=false}={}){
  const pkt=['[MultiMaps]',...rows.map(({name},i)=>i+'='+name),
    ...rows.flatMap(({name,mode='standard',min=2,max=2})=>
      ['['+name+']','Description='+name,'MinPlayers='+min,'MaxPlayers='+max,'GameMode='+mode])]
  const data=[['test.pkt',Buffer.from(pkt.join('\r\n'))],['ignored.ini',Buffer.from('[General]')],
    ...rows.map(({name,text})=>[name+'.map',Buffer.from(text)]).reverse()]
  const base=classic?0:4
  const header=Buffer.alloc(base+6+12*data.length)
  if(checksum)header.writeUInt32LE(0x10000)
  header.writeUInt16LE(data.length,base)
  let start=0
  for(const [i,[name,bytes]] of data.entries()){
    const p=base+6+12*i
    header.writeUInt32LE(id(name),p)
    header.writeUInt32LE(start,p+4)
    header.writeUInt32LE(bytes.length,p+8)
    start+=bytes.length
  }
  header.writeUInt32LE(start,base+2)
  const payload=Buffer.concat(data.map(([,bytes])=>bytes))
  return Buffer.concat([header,payload,...(checksum?[createHash('sha1').update(payload).digest()]:[])])
}
