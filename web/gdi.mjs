// Per-DC state used by the game edit control. The initial values match
// the Win32 defaults (opaque white background and black foreground).
export function gdi(name,{x,arg,state}) {
  const dcMap=state.contexts??=new Map()
  const h=arg(0)
  if(!dcMap.has(h)) dcMap.set(h,{mode:2,bg:0xffffff,fg:0})
  const dc=dcMap.get(h)
  function set(field) {
    const old=dc[field]
    dc[field]=arg(1)
    return x.reply(old,2)
  }
  switch(name) {
  case 'SelectObject': if(!arg(1)) return x.reply(0,2); break
  case 'SetBkMode': return [1,2].includes(arg(1))?set('mode'):x.reply(0,2)
  case 'SetTextColor': return set('fg')
  case 'SetBkColor': return set('bg')
  case 'GetBkMode': return x.reply(dc.mode,1)
  case 'GetTextColor': return x.reply(dc.fg,1)
  case 'GetBkColor': return x.reply(dc.bg,1)
  }
  throw Error('unresolved gdi32.dll!'+name)
}
