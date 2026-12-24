export const chars = Array.from({length:256},(_,i)=>String.fromCharCode(i))
chars.splice(128,32,...'€\u0081‚ƒ„…†‡ˆ‰Š‹Œ\u008dŽ\u008f\u0090‘’“”•–—˜™š›œ\u009džŸ')
export function classify(b) {
  const c = chars[b]
  return (/\p{Lu}/u.test(c)?1:0) | (/\p{Ll}/u.test(c)?2:0) |
    (/\d/.test(c)?4:0) | (/\s/.test(c)?8:0) |
    (/[\p{P}\p{S}]/u.test(c)?16:0) | (/\p{Cc}/u.test(c)?32:0) |
    (/[ \t]/.test(c)?64:0) | (/[a-fA-F0-9]/.test(c)?128:0) |
    (/\p{L}/u.test(c)?256:0)
}

export function mapCase(b,flags) {
  const c = chars[b]
  const out = chars.indexOf(flags === 256 ? c.toLowerCase() : c.toUpperCase())
  return out<0 ? b : out
}

const collation = ['variant','accent','case','base'].map(sensitivity=>
  new Intl.Collator('en-US',{sensitivity}))

export function compareANSI(mem,flags,a,n,b,m) {
  function read(p,len) {
    const end=len<0?mem.indexOf(0,p):p+len
    let s=''
    for (;p<end;p++) s+=chars[mem[p]]
    return flags&4?s.replace(/[\p{P}\p{S}\s]/gu,''):s
  }
  return 2+Math.sign(collation[flags&3].compare(read(a,n),read(b,m)))
}

// USER32 wsprintfA is cdecl. The caller pops all arguments.
export function formatANSI(mem,arg) {
  let index=2
  function read(p) {
    let s=''
    for (;p<mem.length && mem[p];p++) s+=String.fromCharCode(mem[p])
    return s
  }
  const text=read(arg(1)).replace(/%(?:%|(-?)(0?)(\d*)(?:\.(\d+))?l?([scdiuxX])|.)/g,
    (token,left,zero,width,precision,type)=>{
      if (token==='%%') return '%'
      if (!type || +width>1023 || +precision>1023) throw Error('unresolved wsprintf '+token)
      const v=arg(index++)
      let value
      if (type==='s') value=read(v).slice(0,precision===undefined?undefined:+precision)
      else if (type==='c') value=String.fromCharCode(v&255)
      else {
        const n='di'.includes(type)?v|0:v>>>0
        value=Math.abs(n).toString('xX'.includes(type)?16:10)
        if (type==='X') value=value.toUpperCase()
        value=value.padStart(+precision||0,'0')
        if (zero && !left) value=value.padStart(+width-Number(n<0),'0')
        if (n<0) value='-'+value
      }
      return left?value.padEnd(+width):value.padStart(+width)
    })
  if (text.length>=1024) throw Error('wsprintf overflow')
  for (let i=0;i<=text.length;i++) mem[arg(0)+i]=text.charCodeAt(i)||0
  return text.length
}
