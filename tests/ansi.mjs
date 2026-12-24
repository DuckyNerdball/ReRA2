import assert from 'node:assert/strict'
import {formatANSI,compareANSI} from '../web/ansi.mjs'

const mem=Buffer.alloc(2048)
mem.write('AddOccupy%d\0',100)
mem.write('KEY\0key\0',200)
function check(expected,...args) {
  const n=formatANSI(mem,i=>[512,100,...args][i])
  assert.equal(n,expected.length)
  assert.equal(mem.toString('latin1',512,513+n),expected+'\0')
}
check('AddOccupy1',1)
mem.write('%04d %03X %u %.2s %%\0',100)
check('-007 0AF 4294967295 KE %',-7,175,-1,200)
assert.equal(compareANSI(mem,1,200,-1,204,-1),2)
assert.equal(compareANSI(mem,0,200,2,200,3),1)
