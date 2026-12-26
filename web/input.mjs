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
