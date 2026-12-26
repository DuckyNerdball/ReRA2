// Win32 FILETIME has 100 ns ticks since 1601-01-01 UTC.
const epoch=11644473600000n
export function fileTime(date) {
  return (BigInt(date.getTime())+epoch)*10000n
}
export function systemTime(view,p) {
  const read=i=>view.getUint16(p+2*i,true)
  const value=new Date(Date.UTC(read(0),read(1)-1,read(3),read(4),read(5),read(6),read(7)))
  if (read(0)<1601 || read(0)>30827 || read(1)!==1+value.getUTCMonth()
    || read(3)!==value.getUTCDate() || read(4)>23 || read(5)>59 || read(6)>59 || read(7)>999) return null
  return value
}
export function fromFileTime(value) {
  return new Date(Number(value/10000n-epoch))
}

// Chromium can report historical local offsets with sub-minute precision,
// including for the zero FILETIME used by a save directory entry.
export function localFileTime(value,minutes=fromFileTime(value).getTimezoneOffset()) {
  if(!Number.isFinite(minutes)) return null
  const local=value-BigInt(Math.round(minutes*60000))*10000n
  return local<0n || local>0xffffffffffffffffn ? null : local
}
