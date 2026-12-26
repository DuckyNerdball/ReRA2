// DOM buttons use bit 2 for middle, while Win32 uses that bit for Shift.
// Keep the asynchronous key state consistent with the posted mouse flags.
export function mouseState(keys,{buttons,ctrlKey,shiftKey}) {
  for (const [mask,vk] of [[1,1],[2,2],[4,4],[8,5],[16,6]]) {
    if (buttons&mask) keys.add(vk)
    else keys.delete(vk)
  }
  return (buttons&3) | ((buttons&28)<<2) | (shiftKey?4:0) | (ctrlKey?8:0)
}

export function mouseMessage({type,button}) {
  if (type==='pointermove') return 0x200
  if (button<0 || button>2) return
  return [0x201,0x207,0x204][button]+Number(type==='pointerup')
}

// Scaling can make the last guest pixel unreachable. Treat a narrow band
// around the battlefield as the edge for hover only, never for clicks.
export function mousePoint(e,rect,width,height,battlefield) {
  const hover=battlefield && e.type==='pointermove' && !e.buttons && e.pointerType!=='touch'
  function axis(pos,size,pixels) {
    const band=Math.min(10,size/32)
    if(hover && pos<band)return 0
    if(hover && pos>=size-band)return pixels-1
    return Math.max(0,Math.min(pixels-1,Math.floor(pos*pixels/size)))
  }
  return [axis(e.clientX-rect.left,rect.width,width),axis(e.clientY-rect.top,rect.height,height)]
}

// Keep subpixel motion across events. Clamp the virtual pointer, not the
// movement delta, so one pixel in the opposite direction leaves the edge.
export function relativePoint(point,event,rect,width,height) {
  const axis=(position,delta,size,pixels)=>
    Math.max(0,Math.min(pixels-1,position+delta*pixels/size))
  return [axis(point[0],event.movementX,rect.width,width),
          axis(point[1],event.movementY,rect.height,height)]
}
