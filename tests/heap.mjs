import assert from 'node:assert/strict'
import {startup,reuseHeap} from '../web/startup.mjs'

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

// A rebuilt guest can use the expanded high heap. Keep the final 32 MiB
// reserved for thread stacks and never grow legacy modules implicitly.
const large={memory:{buffer:new ArrayBuffer(320*mb)},initGuest(entry,size){
  assert.equal(size,320)
  return 0
},guestCapacity:()=>320*mb}
const newer=startup(large,{base:0x400000,executable:'gamemd.exe',launcher:false,
  imports:['Close@4','CopyToBuffer@28','DDSurfaceType@4','DoFrame@4','GetError@0','Goto@12',
    'NextFrame@4','Open@8','OpenDirectSound@4','Pause@8','SetSoundSystem@8','SetVolume@8','Wait@4']
    .map(name=>'binkw32.dll!_Bink'+name),server:{base:48*mb},entry:0x7cd810},new Uint8Array(),null,{server:session.server})
assert.equal(newer.mem.length,320*mb)
assert.equal(newer.alloc(160*mb),128*mb)
assert.equal(newer.alloc(33*mb),0)

// Only adjacent released blocks can form a larger allocation.
const bins=new Map([[16,[96,16,48]],[32,[128,64]]])
assert.equal(reuseHeap(bins,80),0)
assert.equal(reuseHeap(bins,48),48)
assert.equal(reuseHeap(bins,32),128)
assert.equal(reuseHeap(bins,16),96)
assert.equal(reuseHeap(bins,16),16)
assert.equal(reuseHeap(bins,16),0)

const alignedBins=new Map([[128,[16,176]]])
assert.equal(reuseHeap(alignedBins,96,64),192)
assert.equal(reuseHeap(alignedBins,128),16)
assert.equal(reuseHeap(alignedBins,16),288)
assert.equal(reuseHeap(alignedBins,16),176)
assert.equal(reuseHeap(alignedBins,16),0)
