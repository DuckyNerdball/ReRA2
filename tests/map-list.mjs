import assert from 'node:assert/strict'
import {desktop} from '../web/windows.mjs'

let args,result
const imports={},session={onCommand(box,id){assert.equal(id,1363)}}
const ui=desktop({session,imports,arg:i=>args[i],x:{reply:v=>{result=v}}})
const list={hwnd:1,id:1363,parent:2,key:131,w:200,h:36,style:1,visible:true,
  options:[{height:12},{height:14},{height:16},{height:12}]}
ui.windows.set(1,list)
ui.windows.set(2,{hwnd:2})
function send(msg,w,l=0) {
  args=[1,msg,w,l]
  ui.invoke('SendMessageA')
  return result
}
assert.equal(send(0x197,4),-1)
assert.equal(send(0x197,1),0)
assert.equal(send(0x18e),1)
send(0x201,1,14<<16|20)
assert.equal(send(0x188),2)
send(0x201,1,40<<16|20)
assert.equal(send(0x188),2)
send(0x184)
assert.equal(send(0x18e),0)
assert.equal(send(0x188),-1)
console.log('Map list selection OK')
