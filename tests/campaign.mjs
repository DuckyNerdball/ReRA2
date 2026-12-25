import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {Files} from '../web/files.mjs'
import {campaigns,campaignRequest,campaignMounts,installCampaign} from '../web/campaign.mjs'

const read=name=>JSON.parse(readFileSync(new URL('../reports/D2/'+name+'.json',import.meta.url)))
const catalog=read('catalog')
const snapshots=read('requests')
for (const game of ['ra2','yuri']) {
  assert.deepEqual(campaigns[game],catalog[game].missions)
  const first=campaigns[game][1]
  const continuous=campaignRequest(game)
  const load=campaignRequest(game,{save:'Slot01.SAV'})
  assert.deepEqual([continuous,campaignRequest(game,{mission:first}),load],snapshots[game])
  assert.deepEqual(campaignMounts(continuous),[])
  assert.deepEqual(campaignMounts(load),[])
  assert.throws(()=>campaignRequest(game,{mission:first,save:'slot01.sav'}))
  for (const save of ['../slot.sav','slot.ini','x/y.sav','']) assert.throws(()=>campaignRequest(game,{save}))
  for (const mission of ['custom.map','e31.map','all02md',game==='ra2'?'all02umd.map':'trn01t.map'])
    assert.throws(()=>campaignRequest(game,{mission}))
  for (const mission of campaigns[game]) {
    const request=campaignRequest(game,{mission})
    const files=new Files(game,['maps01.mix','maps02.mix','mapsmd03.mix'].map(n=>[n,new Blob()]),{keys:async()=>[]})
    const events=[],sent=[]
    let now=0
    const session={now:()=>now,event:e=>events.push(e)}
    await installCampaign(files,session,request)
    const text=await files.base.get(game==='ra2'?'battle.ini':'battlemd.ini').text()
    const slot=({all:'ALL1',sov:'SOV1',trn:'TUT1'})[request.side]
    const section=text.split('['+slot+']')[1].split('[')[0]
    assert(section.includes('Scenario='+mission+'\r\n'))
    const emblem=({all:1770,sov:1772,trn:1771})[request.side]
    for (const [resourceId,id] of [[226,1667],[256,1672],[148,emblem]]) {
      const button={id,hwnd:12,x:10,y:20,w:10,h:8,visible:true}
      session.onDialog({resourceId,items:[button],hwnd:7,x:50,y:60},(...args)=>sent.push(args))
      now+=2000
      session.campaignPoll()
      assert.deepEqual(sent.at(-1),resourceId===148?[7,514,0,84<<16|65]:[12,514,0,4<<16|5])
    }
    assert.equal(session.campaignPoll,null)
    assert.deepEqual(events,['press:1667','press:1672','press:'+emblem])
    await assert.rejects(installCampaign(files,session,request),/自定义/)
  }
}
console.log('40 campaign requests, mount isolation and dialog routing passed')
