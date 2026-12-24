// Numeric resources in a mapped PE32 image. Prefer the guest English locale.
export function resource(view,base,type,id) {
  const d=p=>view.getUint32(p,true), w=p=>view.getUint16(p,true)
  const dir=base+d(base+d(base+60)+136)
  if (dir===base) return 0
  let p=dir
  for (const [level,key] of [type,id,1033].entries()) {
    const count=w(p+12)+w(p+14)
    let next=0
    for (let i=0;i<count;i++) {
      const item=p+16+8*i
      if (d(item)===key) { next=d(item+4);break }
    }
    if (!next && level===2 && count) next=d(p+20)
    if (!next) return 0
    p=dir+(next&0x7fffffff)
  }
  return base+d(p)
}

export function template(view,p) {
  function word() { const v=view.getUint16(p,true);p+=2;return v }
  function long() { const v=view.getUint32(p,true);p+=4;return v }
  function field() {
    let text='', c=word()
    if (c===65535) return word()
    while (c) { text+=String.fromCharCode(c);c=word() }
    return text
  }
  const extended=view.getUint32(p,true)===0xffff0001
  if (extended) p+=4
  function header() {
    const help=extended?long():0
    const a=long(), b=long()
    return {help,style:extended?b:a,exstyle:extended?a:b}
  }
  function bounds() { return {x:word()<<16>>16,y:word()<<16>>16,w:word(),h:word()} }
  const box=header(), count=word()
  Object.assign(box,bounds(),{menu:field(),key:field(),title:field(),items:[]})
  if (box.style&64) {
    box.size=word()
    if (extended) p+=4
    box.font=field()
  }
  for (let i=0;i<count;i++) {
    p=(p+3)&~3
    const item=header()
    Object.assign(item,bounds(),{id:extended?long():word(),key:field(),title:field()})
    const n=word()
    if (n) p+=extended?n:n-2
    box.items.push(item)
  }
  return box
}
