// Only active in the instrumented browser fixture. Attribute time inside
// x.run to the guest thread that owns each search, excluding host waits.
export function searchTimer(now=()=>performance.now(), outside=null){
  const active=new Map(), pairs=new Set(), owners=new Set()
  let thread, start, elapsed=0, rows=[], components={}
  let origins={}, previousFrame=-1
  const recent=new Map(), requests=new Map()
  function origin(s,expanded,success){
    const key=[s.unit,s.from,s.to,s.budget,s.arg4,s.arg6].join(',')
    const prior=recent.get(key)
    const age=previousFrame+1-prior?.frame
    const label=age===0?'same':age===8?'eight':age>0&&age<8?'recent':'other'
    const byCaller=origins[s.caller]??={}
    const bucket=byCaller[label]??={calls:0,ms:0,expanded:0,success:0,changed:0,retry:0}
    bucket.calls++
    bucket.ms+=s.ms
    bucket.expanded+=expanded
    bucket.success+=Number(success)
    if(label!=='other'&&(prior.success!==success||prior.expanded!==expanded))bucket.changed++
    if(s.request){
      const r=s.request
      bucket.hasPath=(bucket.hasPath??0)+Number(r.first!==-1)
      bucket.offset=(bucket.offset??0)+Number(r.offset!==0)
      bucket.flagged=(bucket.flagged??0)+Number(r.flag!==0)
      bucket.newState=(bucket.newState??0)+Number(label!=='other'&&r.flag!==prior.flag)
      bucket.newCaller=(bucket.newCaller??0)+Number(label!=='other'&&s.caller!==prior.caller)
    }
    if(s.retry)bucket.retry++
    recent.set(key,{frame:previousFrame+1,success,expanded,flag:s.request?.flag,caller:s.caller})
  }
  function group(i){
    return rows[i]??={calls:0,ms:0,expanded:0,duplicates:0,sameUnit:0,limit:0}
  }
  function charge(t){
    const search=active.get(thread)
    if(search)search.ms+=t-start
    else if(outside)outside.charge(thread,t-start)
    elapsed+=t-start
    start=t
  }
  return {
    begin(id,t){thread=id;start=t},
    end(t,pc,host,x){
      charge(t)
      if(outside&&!active.has(thread)&&pc===0x20504)outside.sample(thread,host,x)
    },
    event(kind,stack,a,b,c,d){
      charge(now())
      if(kind===0){
        if(active.has(thread))throw Error('nested search')
        active.set(thread,{stack,unit:a,from:b,to:c,budget:d,ms:0})
        return
      }
      const s=active.get(thread)
      if(kind===8){
        if(!requests.has(thread))requests.set(thread,new Map())
        requests.get(thread).set(stack,{caller:a,unit:b,first:c,offset:d})
        return
      }
      if(kind===9){
        const r=requests.get(thread)?.get(stack+0x2050)
        if(!s||s.stack!==stack||s.caller!=='4bb3e6'||a!==0x4c3526||
           !r||r.caller!==b||r.unit!==s.unit||s.arg6!==d)throw Error('unmatched movement request '+JSON.stringify({stack,a,b,c,d,r,s}))
        s.request={...r,flag:c}
        s.caller=(b>>>0).toString(16)
        return
      }
      if(kind===7){
        if(!s||s.stack!==stack||s.caller!==undefined)throw Error('unmatched search origin')
        Object.assign(s,{caller:(a>>>0).toString(16),arg4:b,arg6:c,retry:d})
        return
      }
      if(kind===6){
        if(!s || s.stack!==stack || s.check)throw Error('unmatched search components')
        for(const [key,count] of [['cost',a],['insert',b]]){
          const pool=components[key]??={}
          pool.checks=(pool.checks??0)+count
        }
        return
      }
      if(kind>=3){
        if(!s)throw Error('check outside search')
        if(kind===3){
          if(s.check)throw Error('nested check')
          const key=['','cost','insert'][a??0]
          if(key===undefined)throw Error('unknown search component')
          s.check={stack,start:s.ms,key}
        }else{
          if(s.check?.stack!==stack)throw Error('unmatched check return')
          const sample=kind===4?'empty':'real'
          const {key,start}=s.check
          const pool=key?(components[key]??={}):s
          pool[sample+'Count']=(pool[sample+'Count']??0)+1
          pool[sample+'Ms']=(pool[sample+'Ms']??0)+s.ms-start
          s.check=null
        }
        return
      }
      if(s?.check)throw Error('unfinished check')
      if(!s||s.stack!==stack)throw Error('unmatched search return')
      active.delete(thread)
      if(s.caller!==undefined)origin(s,a,kind===1&&b!==0)
      const row=group(kind===1&&b!==0?0:1)
      if(d || s.realCount || s.emptyCount){
        row.checks=(row.checks??0)+d
        for(const name of ['empty','real']){
          row[name+'Count']=(row[name+'Count']??0)+(s[name+'Count']??0)
          row[name+'Ms']=(row[name+'Ms']??0)+(s[name+'Ms']??0)
        }
      }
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
      if(Object.keys(origins).length){
        if(frame!==previousFrame+1)throw Error('nonconsecutive search frames')
        stats.origins=origins
        origins={}
      }
      previousFrame=frame
      if(components.cost)stats.components=components
      components={}
      if(outside)stats.outside=outside.finish(frame)
      pairs.clear()
      owners.clear()
      rows=[]
      elapsed=0
      return stats
    }
  }
}

// Retain candidate return addresses only, never arbitrary guest stack data.
// A stack hit indicates a possible caller, not a guaranteed stack frame.
export function outsideProfile(){
  let threads={}, seed=1
  const buckets=[{},{}]
  function bucket(table,id){
    return table[id]??={samples:0,exits:new Map(),callers:new Map(),cellReturns:new Map()}
  }
  function top(map){
    return [...map].sort((a,b)=>b[1]-a[1]).slice(0,60).map(([addr,n])=>[addr.toString(16),n])
  }
  function hit(map,addr){map.set(addr,(map.get(addr)??0)+1)}
  let samples=[]
  return {
    charge(thread,ms){
      threads[thread.id]=(threads[thread.id]??0)+ms
    },
    sample(thread,host,x){
      seed=(Math.imul(1664525,seed)+1013904223)>>>0
      if(seed>>>25)return
      const sp=x.stack()>>>0, words=new Set()
      const end=Math.min(host.mem.length,sp+512)
      for(let p=sp;p+4<=end;p+=4){
        const value=host.get(p)
        if(value>=0x401000&&value<0x7a0000)words.add(value)
      }
      const exit=x.last()
      // The lookup balances PUSH/POP ESI in its first block. Its RET 4
      // already consumed the return address and one argument at yield.
      let ret
      if(exit===0x548070 || exit===0x548084 || exit===0x54808b || exit===0x5480a5){
        const slot=exit===0x5480a5?sp-8:sp
        if(slot>=0 && slot+4<=host.mem.length){
          const pc=host.get(slot)
          if(pc>=0x401000 && pc<0x7a0000)ret=pc
        }
      }
      samples.push([thread.id,exit,words,ret])
    },
    finish(frame){
      if(frame>=2){
        const table=buckets[Number(frame%8===2)]
        for(const [id,exit,words,ret] of samples){
          const b=bucket(table,id)
          b.samples++
          hit(b.exits,exit)
          if(ret)hit(b.cellReturns,ret)
          for(const addr of words)hit(b.callers,addr)
        }
      }
      const result={threads}
      if(frame===109)result.profiles=buckets.map(table=>Object.fromEntries(
        Object.entries(table).map(([id,b])=>[id,{samples:b.samples,exits:top(b.exits),callers:top(b.callers),cellReturns:top(b.cellReturns)}])))
      threads={}
      samples=[]
      return result
    }
  }
}
