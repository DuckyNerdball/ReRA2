import assert from 'node:assert/strict'
import {startup} from '../web/startup.mjs'

// Reproduce the low-heap gap observed while loading RA2's sidebar.
const mb=1<<20
const session={server:new Uint8Array(228*1024)}
const x={memory:{buffer:new ArrayBuffer(224*mb)},initGuest:()=>0}
const {alloc}=startup(x,{base:0x400000,executable:'game.exe',launcher:true,
  imports:{},server:{base:48*mb},entry:0x785aa0},new Uint8Array(),null,session)
const low=alloc(17*mb)
assert(low>=16*mb && low<17*mb)
assert.equal(alloc(16*mb),128*mb)
assert.equal(alloc(16),low+17*mb)
assert.equal(alloc(48*mb,65536),144*mb)
assert.equal(alloc(15*mb),48*mb+session.server.byteLength)
assert.equal(alloc(16*mb),0)
assert.equal(alloc(16,65536)%65536,0)
assert.equal(alloc(16),low+17*mb+16)
