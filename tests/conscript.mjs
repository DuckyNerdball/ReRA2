// Private SOV01 stress fixture. Only the disposable VFS sees this loose map.
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
export {roster,movement,onMap} from './conscript-move.mjs'

export async function prepareConscripts(files,count,exact=false){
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
  // On this exact SOV01 snapshot four triples disappear before tick one.
  // The adjacent row is vacant. Preserve the other placements and map entry order.
  if(exact){
    assert.equal(count,10000)
    const holes=new Set([85045,83045,84088,86088])
    for(const cell of cells.slice(0,Math.ceil(count/3))){
      if(holes.delete(cell[1]*1000+cell[0]))cell[0]++
    }
    assert.equal(holes.size,0)
    assert.equal(new Set(cells.slice(0,Math.ceil(count/3)).map(([x,y])=>y*1000+x)).size,3334)
  }
  const rows=[]
  for(let n=0;n<count;n++){
    const [x,y]=cells[Math.floor(n/3)]
    rows.push((60+n)+'=Player House,E2,256,'+x+','+y+','+(2+n%3)+',Guard,0,None,0,-1,0,1,0')
  }
  files.base.set('sov01t.map',new Blob([Buffer.from(text.slice(0,end).trimEnd()+'\r\n'+rows.join('\r\n')+'\r\n'+text.slice(end),'latin1')]))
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
