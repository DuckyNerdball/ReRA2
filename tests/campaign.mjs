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
    const session={}
    await installCampaign(files,session,request)
    const text=await files.base.get(game==='ra2'?'battle.ini':'battlemd.ini').text()
    const slot=({all:'ALL1',sov:'SOV1',trn:'TUT1'})[request.side]
    const section=text.split('['+slot+']')[1].split('[')[0]
    assert(section.includes('Scenario='+mission+'\r\n'))
    assert.deepEqual(session.battle,{slot,difficulty:1})
    assert.equal(session.onDialog,undefined)
    for(const difficulty of [-1,5,1.5,'2',null])
      assert.throws(()=>campaignRequest(game,{mission,difficulty}))
    await assert.rejects(installCampaign(files,session,request),/自定义/)
  }
}
console.log('40 campaign requests, mount isolation and direct battle configuration passed')
