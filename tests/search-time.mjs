// Only active in the instrumented browser fixture. Attribute time inside
// x.run to the guest thread that owns each search, excluding host waits.
export function searchTimer(now=()=>performance.now()){
  const active=new Map(), pairs=new Set(), owners=new Set()
  let thread, start, elapsed=0, rows=[]
  function group(i){
    return rows[i]??={calls:0,ms:0,expanded:0,duplicates:0,sameUnit:0,limit:0}
  }
  function charge(t){
    const search=active.get(thread)
    if(search)search.ms+=t-start
    elapsed+=t-start
    start=t
  }
  return {
    begin(id,t){thread=id;start=t},
    end(t){charge(t)},
    event(kind,stack,a,b,c,d){
      charge(now())
      if(kind===0){
        if(active.has(thread))throw Error('nested search')
        active.set(thread,{stack,unit:a,from:b,to:c,budget:d,ms:0})
        return
      }
      const s=active.get(thread)
      if(!s||s.stack!==stack)throw Error('unmatched search return')
      active.delete(thread)
      const row=group(kind===1&&b!==0?0:1)
      row.calls++
      row.expanded+=a
      row.ms+=s.ms
      if(a===s.budget)row.limit++
      const pair=s.from+','+s.to
      const owner=pair+','+s.unit
      if(pairs.has(pair))row.duplicates++
      if(owners.has(owner))row.sameUnit++
      pairs.add(pair)
      owners.add(owner)
    },
    finish(frame){
      if(active.size)throw Error('search crossing tick boundary')
      const stats={frame,wasmMs:elapsed,success:group(0),failure:group(1)}
      pairs.clear()
      owners.clear()
      rows=[]
      elapsed=0
      return stats
    }
  }
}
