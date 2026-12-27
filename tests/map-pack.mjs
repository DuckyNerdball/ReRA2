import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {openAsBlob} from 'node:fs'
import {basename} from 'node:path'
import {parseMap,listMaps,importMaps,customModes} from '../web/maps.mjs'
import {duelPreset} from '../web/online-duel.mjs'
import {pack} from './pack-fixture.mjs'
import {content} from './map-field.mjs'

function library(){
  const files=new Map()
  return {keys:()=>[...files.keys()],get:k=>files.get(k),put:(k,b)=>files.set(k,b)}
}
const loose=content.replace('GameMode=standard','').replace('Name=FlatField Local (2)','')
const rows=[{name:'River',text:loose,mode:'navalwar'},{name:'Coastline2',text:loose}]
const data=pack(rows,{checksum:true})
const file=(name,bytes=data)=>new File([bytes],name)
const store=library()
for(const [id,ext] of [['ra2','mpr'],['yuri','yrm']]){
  const result=await importMaps(store,id,[file('a.MMX')])
  assert.deepEqual(result.map(r=>r.path),['river.'+ext,'coastline2.'+ext])
  const maps=await listMaps(store,id)
  assert.equal(maps.length,2)
  const river=maps.find(row=>row.name==='River')
  assert.deepEqual(customModes(id,river),[8])
  const lobby=await duelPreset(id,{mapStore:store,saves:{build:'test'}})
  const choices=[...lobby.choices.values()].filter(m=>m.custom)
  assert.deepEqual(choices.filter(m=>m.name==='River').map(m=>m.mode),[8])
  assert.equal(choices.find(m=>m.name==='River').custom.digest,river.digest)
  assert((await importMaps(store,id,[file('copy.mmx')])).every(r=>r.error.includes('已存在')))
}
const classic=await importMaps(library(),'yuri',[file('two.yro',pack(rows,{classic:true}))])
assert.deepEqual(classic.map(r=>r.path),['river.yrm','coastline2.yrm'])

// Synthetic retail layout with aligned PKT and MAP data and no game assets.
function aligned(text){
  const b=Buffer.from(text)
  return Buffer.concat([b,b.subarray(0,(16-b.length%16)%16)])
}
const header=Buffer.alloc(116)
header.writeUInt32LE(0x30000)
const payload=Buffer.concat([aligned('[MultiMaps]\r\n0=Dunes\r\n[Dunes]\r\nGameMode=standard\r\n'),aligned(loose.slice(loose.indexOf('[Header]')))])
const retail=Buffer.concat([header,payload,createHash('sha1').update(payload).digest()])
assert.equal((await importMaps(library(),'ra2',[file('bonus.mmx',retail)]))[0].path,'dunes.mpr')
retail[retail.length-1]^=1
assert((await importMaps(library(),'ra2',[file('bad.mmx',retail)]))[0].error)
for(const [id,allowed] of [['ra2',['mpr','map','mmx']],['yuri',['mpr','map','yrm','mmx','yro']],['mo',['map']]]){
  for(const suffix of ['mpr','map','mmx','yrm','yro','mix']){
    const bytes=['mmx','yro','mix'].includes(suffix)?pack(rows):content
    const [result]=await importMaps(library(),id,[file('sample.'+suffix,bytes)])
    assert.equal(!!result.path,allowed.includes(suffix),id+' '+suffix)
  }
}
const pair=library()
const [first,duplicate]=await importMaps(pair,'yuri',[file('one.mpr',content),file('two.map',content)])
assert.equal(first.path,'one.yrm')
assert(duplicate.error.includes('已存在'))
assert.deepEqual((await listMaps(pair,'ra2')),[])
for(const corrupt of [data.subarray(0,8),data.subarray(0,-1),content,
  Buffer.from(data).fill(0xff,14,18),Buffer.from(data).fill(0,0,4),Buffer.from(data).fill(0,26,30)]){
  const db=library()
  assert((await importMaps(db,'ra2',[file('bad.mmx',corrupt)]))[0].error)
  assert.deepEqual(db.keys(),[])
}
const mixed=pack([rows[0],{name:'Solo',text:loose.replace('MultiplayerOnly=1','MultiplayerOnly=0')}])
const batch=await importMaps(library(),'yuri',[file('mixed.yro',mixed)])
assert(batch[0].path && batch[1].error.includes('多人'))
assert.throws(()=>parseMap('ra2',content+'\n[Infantry]\n0=Neutral,BORIS,256'),/尤里/)
assert.throws(()=>parseMap('ra2',content+'\n[Structures]\n0=Neutral,YACNST,256'),/尤里/)
assert.throws(()=>parseMap('yuri',content+'\n[Units]\n0=Europeans,MTNK,256'),/心灵/)
assert.doesNotThrow(()=>parseMap('ra2',content+'\n[Infantry]\n0=Neutral,YURIPR,256\n;YACNST'))
assert.equal(parseMap('mo',content+'\n[Triggers]\n0=YuriCountry,none').requiresYuri,true)
// Optional local fixtures. Never check game files into the repository.
for(const filename of process.argv.slice(2)){
  const f=file(basename(filename),await openAsBlob(filename))
  for(const id of f.name.endsWith('.mmx')?['ra2','yuri']:['yuri']){
    const db=library()
    const result=await importMaps(db,id,[f])
    assert(result.length && result.every(r=>r.path),JSON.stringify(result))
    assert((await listMaps(db,id)).every(row=>customModes(id,row).length))
  }
}
console.log('Map formats, library, pack extraction and room filters OK. Local packs:',process.argv.length-2)
