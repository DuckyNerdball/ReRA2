// The same read-only object view is used for the pinned Win98 and Wasm builds.
// Each vector stores its pointer at +4 and its live count at +16.
export function observer(profile) {
  if (!['ra2','yuri'].includes(profile)) throw Error('unknown profile')
  const yr=profile==='yuri'
  const frame=yr?0xa8ed84:0xa40d2c
  const vectors=yr?[0xa83de8,0x8b4108,0xa8eb40,0xa83e30]:[0xa35e48,0x866198,0xa40af8,0xa35e90]
  const tables=yr?[0x7eb058,0x7f5c70,0x7e3ebc,0x7e88d0]:[0x7a3540,0x7addf8,0x79cbbc,0x7a0ee0]
  let last=-1
  return get=>{
    const tick=get(frame)
    if (tick===last || tick<1) return
    const objects=vectors.map((v,k)=>{
      const a=get(v+4), n=get(v+16), list=[]
      // A large infantry force must remain visible to replay comparisons.
      // Reject corrupt counts explicitly instead of reporting an empty army.
      if(!Number.isInteger(n) || n<0 || n>65536 || (n && (!a || a+4*n>0x100000000)))
        throw RangeError('Invalid object vector '+v.toString(16)+' count '+n)
      for(let i=0;i<n;++i) {
        const p=get(a+4*i)
        if (!p || get(p)!==tables[k]) continue
        if (k===3) list.push([p,get(p+36),get(p+(yr?88:84)),get(p+(yr?96:92))])
        else {
          const xyz=p+(yr?0x9c:0x88)
          list.push([p,get(p+108),get(xyz),get(xyz+4),get(xyz+8),(get(p+(yr?128:116))>>>24)&1])
        }
      }
      return list
    })
    if(!objects.some(group=>group.length))return
    last=tick
    return [tick,...objects]
  }
}
