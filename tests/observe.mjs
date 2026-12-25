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
