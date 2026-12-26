// Private SOV01 stress fixture. Only the disposable VFS sees this loose map.
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {missionQueue} from '../web/mission-queue.mjs'

export async function prepareConscripts(files,count){
  assert(Number.isInteger(count) && count>0 && count<=10000)
  const bytes=Buffer.from(await files.base.get('maps02.mix').arrayBuffer())
  assert.equal(createHash('sha256').update(bytes).digest('hex'),'8ff61284f726a67760563c7a278c9034ff44baa5ca86a6790eddeb273301b11f')
  const text=bytes.subarray(249956,434174).toString('latin1')
  assert(text.startsWith('[CMIN]') && text.includes('Briefing=Brief:SOV01'))
  const infantry=text.indexOf('[Infantry]')
  assert(infantry>=0)
  const end=text.indexOf('\r\n[',infantry)
  assert(end>0 && text.slice(0,end).includes('\n59=BadGuy1 House,E1,'))
  const cells=[]
  for(let v=12;v<186;v++)for(let u=6+v%2;u<104;u+=2)
    cells.push([1+(u+v)/2,55+(v-u)/2])
  // Alternate rows to leave room for movement between triples.
  cells.sort(([x,y],[a,b])=>((x+y)%2)-((a+b)%2)||Math.abs(x+y-145)-Math.abs(a+b-145))
  const rows=[]
  for(let n=0;n<count;n++){
    const [x,y]=cells[Math.floor(n/3)]
    rows.push((60+n)+'=Player House,E2,256,'+x+','+y+','+(2+n%3)+',Guard,0,None,0,-1,0,1,0')
  }
  files.base.set('sov01t.map',new Blob([Buffer.from(text.slice(0,end).trimEnd()+'\r\n'+rows.join('\r\n')+'\r\n'+text.slice(end),'latin1')]))
}

export function roster({get,mem}){
  const base=get(0xa35e4c),length=get(0xa35e58),house=get(0xa35db4)
  assert(house && base && length<=65536)
  const units=new Map()
  for(let i=0;i<length;i++){
    const p=get(base+4*i)
    assert.equal(get(p),0x7a3540)
    if(get(p+0x1b4)!==house || (get(p+108)|0)<=0)continue
    const type=get(p+0x5a8)+36
    if(mem[type]!==69 || mem[type+1]!==50 || mem[type+2]!==0)continue
    const id=get(p+16)
    assert(id && !units.has(id))
    units.set(id,{x:get(p+0x88),y:get(p+0x8c)})
  }
  return units
}

// Count live members by ID. At the first tick some troops may have died.
// Allow the original mission's E2 reinforcements to fill vacancies.
export function movement(host,sim,count){
  const {get}=host,q=0xa32338
  let last,initial,previous,orders,queue,start,startFrame,drained,drainTime
  const moved=new Set()
  let issued=0
  return frame=>{
    if(frame===last)return false
    last=frame
    const units=roster(host)
    if(!initial){
      assert(frame-sim<60,'insufficient live conscripts')
      if(units.size<count || get(q))return false
      initial=new Map([...units].slice(0,count))
      previous=initial
      queue=missionQueue('ra2',host,get(get(0xa35db4)+0x30))
      orders=[...initial].map(([unit,{x,y}])=>{
        const step=x+y>145*256?-6:6
        return {unit,op:'move',target:((y>>8)+step)*1000+(x>>8)+step}
      })
      startFrame=frame
      start=performance.now()
      console.log('START',frame,initial.size,'of',units.size,'live E2')
    }
    if(!get(q) && !drained){
      if(orders.length){
        const batch=orders.splice(0,128)
        queue.apply(frame,batch)
        issued+=batch.length
      }else{
        drained=frame
        drainTime=performance.now()
        console.log('DRAIN',frame,issued,drainTime-start)
      }
    }
    let changed=0,alive=0
    for(const id of initial.keys()){
      const current=units.get(id),before=previous.get(id)
      if(!current)continue
      alive++
      if(before && (current.x!==before.x || current.y!==before.y)){
        moved.add(id)
        changed++
      }
    }
    previous=units
    const done=drained!==undefined && frame>=drained+30
    const now=performance.now()
    if(done || (frame-startFrame)%10===0)
      console.log('MOVE',JSON.stringify({frame,issued,changed,ever:moved.size,alive,ms:now-start}))
    if(done){
      assert.equal(issued,count)
      assert(moved.size>0,'no conscripts changed position')
      console.log('POST steps/s',1000*(frame-drained)/(now-drainTime))
    }
    return done
  }
}

// Count block-budget yields separately from imported calls.
export function profile(){
  const counts=new Map()
  let last,total=0,begin=performance.now()
  return (key,frame,ms)=>{
    if(last===undefined)begin=performance.now()
    if(last!==frame && frame%10===0){
      for(const slices of [true,false]){
        const top=[...counts].filter(([k])=>k?.startsWith('0x')===slices)
          .sort((a,b)=>b[1]-a[1]).slice(0,12)
        console.log(frame,slices?'slices':'imports',JSON.stringify(top))
      }
      console.log('Wasm ms',total,'of',performance.now()-begin)
      total=0
      begin=performance.now()
      counts.clear()
    }
    total+=ms
    last=frame
    counts.set(key,1+(counts.get(key)??0))
  }
}
