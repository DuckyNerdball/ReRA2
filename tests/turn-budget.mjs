import assert from 'node:assert/strict'
import {Room,TurnBudget} from '../worker/online.mjs'

const real=globalThis.fetch,clock=Date.now
let now=clock(),queries=0,revoked=[],result,stored,alarm
const storage={
  async get(){return structuredClone(stored)},
  async put(_,state){stored=structuredClone(state)},
  async setAlarm(time){alarm=time}
}
const gate=new TurnBudget({storage},{TURN_ACCOUNT_ID:'a'.repeat(32),TURN_ANALYTICS_TOKEN:'read',
  TURN_KEY_ID:'key',TURN_KEY_API_TOKEN:'issue'})
const request=body=>gate.fetch({json:async()=>body})
const use=(turn,sfu=0)=>({data:{viewer:{accounts:[{turn:[{sum:{egressBytes:turn}}],sfu:[{sum:{egressBytes:sfu}}]}]}}})
try{
  Date.now=()=>now
  globalThis.fetch=async(url,opts)=>{
    if(url.endsWith('/revoke')){
      assert.equal(opts.headers.Authorization,'Bearer issue')
      revoked.push(url)
      return new Response(null,{status:204})
    }
    assert.equal(url,'https://api.cloudflare.com/client/v4/graphql')
    assert.equal(opts.headers.Authorization,'Bearer read')
    const {variables,query}=JSON.parse(opts.body)
    assert.equal(Date.parse(variables.until)-Date.parse(variables.from),31*86400000)
    assert(query.includes('callsTurnUsageAdaptiveGroups')&&query.includes('callsUsageAdaptiveGroups'))
    queries++
    if(result===null)throw Error('offline')
    return Response.json(result)
  }
  for(result of [null,{}, {errors:[{}],...use(0)},use(-1),use('0'),use(null),use(800e9),use(799e9,1e9)]){
    now+=300001
    assert(!(await request({source:'a'})).ok)
  }
  now+=300001
  result=use(800e9-1)
  const attempts=await Promise.all(Array.from({length:16},()=>request({source:'a'})))
  assert.equal(attempts.filter(r=>r.ok).length,14)
  assert.equal(queries,9)
  const {id:lease}=await attempts[0].json()
  assert.equal((await request({lease,users:['user1','user1','user2']})).status,204)
  assert.equal(alarm,now+300000)
  for(let i=0;i<6;i++)assert((await request({source:'b'})).ok)
  assert(!(await request({source:'c'})).ok)
  now=alarm
  result=use(800e9)
  await gate.alarm()
  assert.equal(revoked.length,2)
  assert.equal((await request({source:'d'})).status,409)
  // Exercise the actual signaling path too. Neither endpoint should get
  // credentials, including when the host asks to renew a live relay.
  const room=new Room({id:'test'},{...gate.env,TURN_BUDGET:{
    idFromName:name=>name,
    get:()=>({fetch:(url,init)=>gate.fetch(new Request(url,init))})
  }})
  const messages=[[],[]]
  room.started=true
  room.members=messages.map(out=>({source:'192.0.2.1',generation:1,expires:now+180000,
    ws:{readyState:1,send:data=>out.push(JSON.parse(data))}}))
  for(const reason of ['renew','timeout']){
    await room.relay(...room.members,{revision:0,to:1,generation:1,reason})
    for(const [i,out] of messages.entries()){
      assert.deepEqual(out.shift(),{op:'relay-error',session:'test',seat:1-i,revision:0,generation:2,reason:'budget'})
      assert.equal(out.length,0)
    }
    now+=61000
  }
  now+=31*86400000
  result={data:{viewer:{accounts:[{turn:[],sfu:[]}]}}}
  assert((await request({source:'d'})).ok)
  assert.equal(stored.leases.length,1)
  console.log('TURN quota, concurrency, expiry, revocation and failed analytics OK')
}finally{globalThis.fetch=real;Date.now=clock}
