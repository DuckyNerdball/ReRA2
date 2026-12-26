import assert from 'node:assert/strict'
import {systemTime,fileTime,fromFileTime,localFileTime} from '../web/filetime.mjs'

const view=new DataView(new ArrayBuffer(16))
function date(...fields) {
  fields.forEach((v,i)=>view.setUint16(i*2,v,true))
  return systemTime(view,0)
}
assert.equal(fileTime(date(1601,1,0,1,0,0,0,0)),0n)
assert.equal(fileTime(date(1970,1,0,1,0,0,0,0)),116444736000000000n)
const leap=date(2000,2,0,29,23,59,59,999)
assert.equal(fromFileTime(fileTime(leap)+9999n).toISOString(),'2000-02-29T23:59:59.999Z')
assert.equal(date(1900,2,0,29,0,0,0,0),null)
assert.equal(date(2000,2,0,29,24,0,0,0),null)

assert.equal(localFileTime(0n,-485.71666666666664),291430000000n)
assert.equal(localFileTime(1234n,-480),288000001234n)
assert.equal(localFileTime(0n,60),null)
assert.equal(localFileTime(0n,NaN),null)
