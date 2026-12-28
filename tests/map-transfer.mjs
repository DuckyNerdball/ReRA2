import assert from 'node:assert/strict'
import {transferMap} from '../web/map-transfer.mjs'
import {duelPreset,duelStore} from '../web/online-duel.mjs'
import {customModes,importMaps,listMaps} from '../web/maps.mjs'
import {generate} from '../web/random-map.mjs'

const db=()=>{const data=new Map();return {keys:()=>[...data.keys()],get:k=>data.get(k),put:(k,v)=>data.set(k,v)}}
const terrain=generate({size:112,climate:'SNOW',ore:5,light:1,terrain:2,players:2,seed:314}).text
const host=db()
await importMaps(host,'yuri',[new File([terrain],'test.map')])
const [row]=await listMaps(host,'yuri')
assert.deepEqual(customModes('ra2',{tags:['navalwar','teamgame']}),[8])
assert.deepEqual(customModes('yuri',{tags:['navalwar','teamgame']}),[8,9])
assert.deepEqual(customModes('mental-omega',{tags:['standard']}),['Standard'])
const profile={saves:{build:'test'}}
// The room can fill before the host chooses an appropriate map.
const catalog=db()
for(const min of [1,4]){
  const map=generate({size:112,climate:'SNOW',ore:5,light:1,terrain:2,players:8,seed:315+min})
  await importMaps(catalog,'yuri',[new File([map.text.replace('MinPlayer=2','MinPlayer='+min)],'test'+min+'.map')])
}
const preset=await duelPreset('yuri',{...profile,mapStore:catalog})
assert(!preset.select(preset.config.map,1).canStart)
assert(!preset.select(preset.config.map,3).canStart)
for(const min of [1,4]){
  const [key]=[...preset.choices].find(([,item])=>item.custom && item.min===min)
  for(let count=1;count<=8;count++){
    const selected=preset.select(key,count)
    assert.equal(selected.canStart,count>=min)
    assert.equal(new Set(selected.campaign.players.map(p=>p.color)).size,count)
  }
}
async function pair(guest,corrupt=false){
  const presets=await Promise.all([host,guest].map(mapStore=>duelPreset('yuri',{...profile,mapStore})))
  assert.equal(presets[0].config.build,presets[1].config.build)
  const [map]=[...presets[0].choices].find(([,item])=>item.custom&&item.mode===1)
  const calls=[],links=[],campaigns=presets.map(p=>p.select(map).campaign)
  let chunks=0
  try{
    await new Promise((resolve,reject)=>{
      let done=0
      for(const seat of [0,1]){
        const other=1-seat
        links.push(transferMap({game:'yuri',seat,campaign:campaigns[seat],store:presets[seat].store,
          key:async(digest,mode)=>await presets[seat].customKey(digest,mode)===map,
          send(to,data){
            assert.equal(to,other)
            const part=data.slice()
            if(part.length>5){
              if(++chunks===1 && corrupt)part[part.length-1]^=1
              if(chunks%3===0){
                links[seat].state('waiting',other)
                setImmediate(()=>links[seat].state('open',other))
              }
            }
            queueMicrotask(()=>links[other].receive(part,seat))
            return true
          },
          onProgress:p=>calls.push(p),onDone:()=>{if(++done===2)resolve()},onError:()=>reject(Error('rejected map'))
        }))
      }
      links[1].state('open',0)
      links[0].state('open',1)
    })
    for(const campaign of campaigns){
      assert.equal(campaign.custom.digest,row.digest)
      assert.equal(await duelStore(guest,campaign).get('yuri/duel.yrm').text(),terrain)
    }
    return {calls,chunks}
  }finally{links.forEach(link=>link.close())}
}
const guest=db()
await assert.rejects(pair(guest,true),/rejected map/)
assert.deepEqual(await listMaps(guest,'yuri'),[])
const first=await pair(guest)
assert(first.chunks>16 && first.calls.includes('saved'))
assert.equal((await listMaps(guest,'yuri'))[0].digest,row.digest)
assert.deepEqual(await pair(guest),{calls:[],chunks:0})
assert.equal((await listMaps(guest,'yuri')).length,1)
// The guest may already have a different revision with the same map title
// or even a local file using the name we would have generated.
const other=db(),filename='shared_'+row.digest.slice(0,16)+'.yrm'
const earlier=terrain+'\n; earlier revision\n'
await importMaps(other,'yuri',[new File([earlier],filename)])
assert((await pair(other)).chunks>0)
assert.equal(await other.get('yuri/'+filename).text(),earlier)
assert.equal((await listMaps(other,'yuri')).length,2)
assert.deepEqual(await pair(other),{calls:[],chunks:0})
const full=db()
full.put=()=>{throw Error('Full')}
await assert.rejects(pair(full),/rejected map/)
assert.deepEqual(await listMaps(full,'yuri'),[])
console.log('Map validation, backpressure, persistence and local reuse OK')
