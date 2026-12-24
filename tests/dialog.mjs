import assert from 'node:assert/strict'
import {desktop} from '../web/windows.mjs'
import {resource,template} from '../web/dialog.mjs'

export function checkDialogs(image) {
  const view=new DataView(image.buffer,image.byteOffset,image.length)
  for (const [id,button] of [[226,1667],[256,1401]]) {
    const box=template(view,resource(view,0,5,id))
    assert(box.items.some(item=>item.id===button && item.key===128))
    let args, result, next=65536
    const stack=new Map(), get=p=>stack.get(p)
    const x={stack:()=>0,enterGuest:fn=>assert.equal(fn,42),retval:()=>1,
      reply:(value,n)=>{result=[value,n]}}
    const ui=desktop({x,base:0,view,put:(p,v)=>stack.set(p,v),get,arg:i=>args[i],
      alloc:n=>(next+=n),imports:{},pool:{current:{}},session:{
        onDialog(box,post) { post(box.items.find(w=>w.id===button).hwnd,0xf5) }
      }})
    function call(api,...values) { args=values;ui.invoke(api) }
    call('DialogBoxParamA',0,id,0,42,99)
    const hwnd=get(4)
    assert.equal(get(8),0x110)
    assert.equal(get(16),99)
    call('GetDlgItem',hwnd,button)
    const control=result[0]
    assert(control)
    call('ReturnFromProc')
    assert.equal(get(8),15)
    call('ReturnFromProc')
    assert.deepEqual([get(4),get(8),get(12),get(16)],[hwnd,0x111,button,control])
    call('EndDialog',hwnd,7)
    call('ReturnFromProc')
    assert.deepEqual(result,[7,5])
    assert.equal(ui.windows.size,0)
  }
}
