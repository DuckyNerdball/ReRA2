import {observer} from '../tools/observe.mjs'
import assert from 'node:assert/strict'

for (const [name,tick,vector,unit,factory,table,pos,obj] of [
  ['ra2',0xa40d2c,0x866198,0x7addf8,0xa35e90,0x7a0ee0,0x88,0x54],
  ['yuri',0xa8ed84,0x8b4108,0x7f5c70,0xa83e30,0x7e88d0,0x9c,0x58]
]) {
  const observe=observer(name)
  const words=new Map([[tick,1],[vector+4,128],[vector+16,1],[128,512],
    [512,unit],[512+108,300],[512+pos,10],[512+pos+4,22],
    [factory+4,132],[factory+16,1],[132,1024],[1024,table],
    [1024+obj,512],[1024+obj+8,700],[1024+36,0]])
  const get=a=>words.get(a)??0
  assert.deepEqual(observe(get),[1,[],[[512,300,10,22,0,0]],[],[[1024,0,512,700]]])
  assert.equal(observe(get),undefined)
  words.set(tick,3)
  words.set(1024,0)
  assert.deepEqual(observe(get),[3,[],[[512,300,10,22,0,0]],[],[]])
}

// Keep the whole infantry vector, including entries beyond the old cap.
for(const [game,tick,v,table] of [
  ['ra2',0xa40d2c,0xa35e48,0x7a3540],
  ['yuri',0xa8ed84,0xa83de8,0x7eb058]
]){
  const array=0x10000,base=0x100000,count=10000
  const get=a=>{
    if(a===tick)return 123
    if(a===v+4)return array
    if(a===v+16)return count
    if(a>=array && a<array+count*4)return base+((a-array)/4)*256
    if(a>=base && a<base+count*256){
      if((a-base)%256===0)return table
      if((a-base)%256===108)return 100
    }
    return 0
  }
  const [,infantry]=observer(game)(get)
  assert.equal(infantry.length,count)
  assert.equal(infantry.at(-1)[0],base+(count-1)*256)
  assert.equal(infantry.at(-1)[1],100)
  assert.throws(()=>observer(game)(a=>a===v+16?0xffffffff:get(a)),RangeError)
}
