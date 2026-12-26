import assert from 'node:assert/strict'
import {loadingArt} from '../web/runtime.mjs'

// Padding, a cursor and a short line of loading text must not reveal the shell.
for(const [w,h] of [[640,480],[800,600],[1024,768],[1920,1080]]){
  const pitch=w*2+64
  const bytes=new Uint8Array(h*pitch)
  for(let y=0;y<h;y++)bytes.fill(255,y*pitch+w*2,(y+1)*pitch)
  assert(!loadingArt(bytes,w,h,pitch))
  for(let y=0;y<32;y++)bytes.fill(255,y*pitch,y*pitch+64)
  for(let y=64;y<80;y++)bytes.fill(255,y*pitch,y*pitch+320)
  assert(!loadingArt(bytes,w,h,pitch))
  for(let y=100;y<400;y++)bytes.fill(1,y*pitch+100,y*pitch+600)
  assert(loadingArt(bytes,w,h,pitch))
}
