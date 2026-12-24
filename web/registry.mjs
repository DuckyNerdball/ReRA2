// Session-local registry for guest COM registration. No host registry access.
export function guid(mem,p) {
  const hex = i => mem[p+i].toString(16).padStart(2,'0')
  return '{'+[[3,2,1,0],[5,4],[7,6],[8,9],[10,11,12,13,14,15]]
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
