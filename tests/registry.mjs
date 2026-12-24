import assert from 'node:assert/strict'
import {clsidFromString,guid} from '../web/registry.mjs'

const mem=new Uint8Array(256)
const view=new DataView(mem.buffer)
const id='{01234567-89ab-cdef-0123-456789abcdef}'
function parse(text) {
  mem.set(Buffer.from(text+'\0','utf16le'),16)
  return clsidFromString(view,16,128)
}
assert.equal(parse(id),0)
assert.equal(guid(mem,128),id.toUpperCase())
assert.equal(Buffer.from(mem.slice(128,144)).toString('hex'),'67452301ab89efcd0123456789abcdef')
for (const bad of [id+'x',id.replace('-','/'),id.replace('0','z'),'']) {
  assert.equal(parse(bad),0x800401f3)
  assert.equal(guid(mem,128),id.toUpperCase())
}
assert.equal(clsidFromString(view,0,0),0x80070057)
assert.equal(clsidFromString(view,0,128),0)
assert(mem.slice(128,144).every(b=>b===0))
