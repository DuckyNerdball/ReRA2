// Session-local registry for guest COM registration. No host registry access.
const fields=[[3,2,1,0],[5,4],[7,6],[8,9],[10,11,12,13,14,15]]

export function clsidFromString(view,source,out) {
  if (!out) return 0x80070057
  if (!source) {
    new Uint8Array(view.buffer,view.byteOffset+out,16).fill(0)
    return 0
  }
  let text=''
  for (let i=0;i<=38;i++) {
    const c=view.getUint16(source+2*i,true)
    if (!c) break
    text+=String.fromCharCode(c)
  }
  // Only canonical identifiers. No external ProgID lookup.
  if (!/^\{[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}\}$/i.test(text))
    return 0x800401f3
  const bytes=text.match(/[0-9a-f]{2}/ig)
  fields.flat().forEach((offset,i)=>view.setUint8(out+offset,parseInt(bytes[i],16)))
  return 0
}

export function guid(mem,p) {
  const hex = i => mem[p+i].toString(16).padStart(2,'0')
  return '{'+fields
    .map(part=>part.map(hex).join('')).join('-').toUpperCase()+'}'
}

export class Registry {
  keys = new Map()
  handles = new Map([[0x80000000,'hkcr'],[0x80000001,'hkcu'],[0x80000002,'hklm']])
  next = 0x40000000

  open(parent,sub,create) {
    if (!this.handles.has(parent)) throw Error('invalid registry handle')
    const path = this.handles.get(parent)+'\\'+sub.toLowerCase()
    const exists = this.keys.has(path)
    if (!exists && !create) return null
    if (!exists) this.keys.set(path,new Map())
    const h = this.next++
    this.handles.set(h,path)
    return {h,exists}
  }

  set(h,key,type,bytes) {
    this.keys.get(this.handles.get(h)).set(key.toLowerCase(),{type,bytes})
  }
}
