import assert from 'node:assert/strict'
import {mkdtemp,rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {localStore} from '../tools/local-store.mjs'
import {content} from './map-field.mjs'
import {Files} from '../web/files.mjs'
import {installCampaign} from '../web/campaign.mjs'
import {parseMap,checkPlayers,listMaps,importMaps,mapAction} from '../web/maps.mjs'

const block=bytes=>Buffer.from([bytes.length+4,0,bytes.length,0,17+bytes.length,...bytes,17,0,0]).toString('base64')
const text=`[Basic]
Name=Example
MultiplayerOnly=yes
MaxPlayer=2
[Map]
Size=0,0,64,64
Theater=SNOW
[Waypoints]
0=65020
1=20065
[IsoMapPack5]
1=${block([64,0,1,0,1,0,0,0,0,0,0])}
[Preview]
Size=0,0,2,1
[PreviewPack]
1=${block([1,2,3,4,5,6])}
`
const file=(name,body=text)=>new File([body],name)
for (const id of ['ra2','yuri']) {
  assert.throws(()=>parseMap(id,text.replace('MaxPlayer=2','MaxPlayers=3')),/出生点/)
  assert.throws(()=>parseMap(id,content.replace('MinPlayers=2','MinPlayers=1')),/冲突/)
  const solo=parseMap(id,text.replace('MaxPlayer=2','MinPlayer=1\nMaxPlayer=1').replace('1=20065',''))
  checkPlayers(id,solo,[{side:'allies',start:0}])
  assert.throws(()=>checkPlayers(id,solo,[{},{}]),/人数/)
  const flat=parseMap(id,content,true)
  assert.equal(flat.name,'FlatField Local (2)')
  assert.equal(flat.warning,undefined)
  assert.match(parseMap(id,text).warning,/Digest/)
  assert.deepEqual(flat.starts,[{u:28,v:30},{u:96,v:98}])
  assert.equal(flat.preview.rgb.length,126*64*3)
  assert(flat.preview.rgb.every(channel=>channel===110))
}
const tmp=await mkdtemp(join(tmpdir(),'d3-'))
try {
  const store=await localStore(tmp)
  const full={...store,async put(k) { await store.put(k,new Blob()); throw Error('quota') }}
  assert.equal((await importMaps(full,'ra2',[file('full.mpr')]))[0].error,'quota')
  assert.deepEqual(await store.keys(),[])
  const batch=await importMaps(store,'ra2',[file('Map.MPR'),file('map.mpr',text+';2'),
    file('duplicate.mpr'),file('bad.mpr','[Basic]'),file('wrong.yrm'),file('../outside.mpr')])
  assert.deepEqual(batch.slice(0,2).map(r=>r.path),['map.mpr','map_2.mpr'])
  assert(batch.slice(2).every(r=>r.error))
  const reopened=await localStore(tmp)
  const rows=await listMaps(reopened,'ra2')
  assert.equal(rows.length,2)
  const info=await mapAction(reopened,'ra2',rows[0])
  assert.deepEqual([...info.preview.rgb],[1,2,3,4,5,6])
  assert.deepEqual(info.starts,[{u:18,v:20},{u:108,v:20}])
  const guest=new Files('ra2',[],reopened)
  assert.deepEqual(await guest.find('*.MPR'),rows.map(r=>r.path))
  assert.equal(new TextDecoder().decode(await (await guest.open('MAP.MPR')).read(1024)),text)
  await assert.rejects(guest.open('map.mpr','w'),/read only/)
  const players=[{start:0,side:'allies'},{start:1,side:'yuri'}]
  assert.throws(()=>checkPlayers('ra2',info,players),/阵营/)
  checkPlayers('yuri',info,players)
  players[0].start=1
  assert.throws(()=>checkPlayers('yuri',info,players),/出生点/)
  const yr=text.replace('SNOW','LUNAR')
  assert.throws(()=>parseMap('ra2',yr),/地形/)
  assert.equal((await importMaps(store,'yuri',[file('map.yrm',yr)]))[0].path,'map.yrm')
  const mo=await importMaps(store,'mo',[file('Map.MAP',yr),file('wrong.yrm'),file('wrong.mpr')])
  assert.equal(mo[0].path,'map.map')
  assert(mo.slice(1).every(r=>r.error))
  assert((await importMaps(store,'yuri',[file('mission.map',text.replace('MultiplayerOnly=yes','MultiplayerOnly=no')),file('wrong.mix')])).every(r=>r.error))
  assert.equal((await importMaps(store,'yuri',[file('ALL01UMD.MAP')]))[0].path,'all01umd.yrm')
  assert.match((await importMaps(store,'yuri',[file('duplicate.yrm')]))[0].error,/已存在/)
  const scripted=yr+'\n[Triggers]\n01000000=Americans,<none>,Give Player 1,0,1,1,1,0'
  assert.equal(parseMap('mo',scripted).requiresYuri,true)
  assert(!parseMap('yuri',scripted).requiresYuri)
  assert(!parseMap('mo',yr+'\n[General]\nOwner=Americans,Alliance').requiresYuri)
  const [custom]=await listMaps(reopened,'mo')
  assert.equal(custom.theater,'LUNAR')
  checkPlayers('mo',custom,[{side:'epsilon'},{side:'foehn'}])
  await mapAction(reopened,'mo',custom,true)
  assert.deepEqual(await listMaps(store,'mo'),[])
  assert.deepEqual(await new Files('yuri',[],reopened).find('*.YRM'),['all01umd.yrm','map.yrm'])
  for(const game of ['ra2','yuri']){
    const [custom]=await listMaps(reopened,game)
    const request={game,kind:'skirmish',custom,players:[{country:0,color:2},{country:1,color:1,ai:1}],
      credits:10000,units:10,shortGame:true,crates:false,redeploy:true,superWeapons:false}
    const files=new Files(game,[],reopened),session={}
    await installCampaign(files,session,request)
    assert.equal(session.match.custom.digest,custom.digest)
    assert.equal(await files.base.get('random01.map').text(),text)
    await assert.rejects(installCampaign(files,session,{...request,mode:8}),/Invalid/)
    await assert.rejects(installCampaign(files,session,{...request,players:[...request.players,{}]}),/Invalid/)
  }
  assert.equal((await importMaps(store,'yuri',[file('GAME.YRM',yr+';2')]))[0].path,'game_2.yrm')
  assert.throws(()=>parseMap('ra2',text.replace('1='+block([64,0,1,0,1,0,0,0,0,0,0]),'1=AQ==')))
  for (const bad of ['65020','999999','-10']) assert.throws(()=>parseMap('ra2',text.replace('20065',bad)))
  assert.throws(()=>parseMap('ra2',text.replace('MaxPlayer=2','MaxPlayer=3')))
  assert.throws(()=>parseMap('ra2',text.replace('1=','1=@@@@')))
  await mapAction(store,'ra2',rows[0],true)
  assert.deepEqual(await guest.find('*.MPR'),['map_2.mpr'])
  await importMaps(store,'ra2',[file('Map.MPR',text.replace('Example','Changed'))])
  await assert.rejects(mapAction(store,'ra2',rows[0],true),/更改/)
  assert.equal((await listMaps(store,'ra2'))[0].name,'Changed')
  console.log('D3 user maps OK')
} finally { await rm(tmp,{force:true,recursive:true}) }
