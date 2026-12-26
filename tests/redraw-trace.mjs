import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {drawState} from '../tools/draw-state.mjs'

export function redrawTrace(game,host,x,imports,extra){
  const [entry,self,wait]=game==='ra2'?[0x4e0b30,0x8324e0,0x540b32]:[0x4f4480,0x87f7e8,0x55e332]
  const snapshot=()=>drawState(game,host.get)
  const hash=value=>createHash('sha256').update(value).digest('hex')
  let last=0,drawn=0,nextTime=0,calls=0,presents=0
  assert.equal(typeof x.redraw,'function')
  return {
    sample(sim,tick){
      if(sim===last)return
      assert.equal(sim,last+1)
      last=sim
      drawn=0
      const {nextObject,random,objects}=snapshot()
      console.log('STATE',JSON.stringify({sim,tick,nextObject,random:hash(random),objects:hash(objects)}))
    },
    pacer(){
      const ret=host.get(x.stack())
      return ret===wait || ret===wait+7
    },
    async inject(pc,tick,frames){
      if(!extra || drawn>=3 || tick<nextTime)return
      const stack=x.stack(),ret=host.get(stack)
      const before=snapshot(),count=frames()
      assert(x.redraw(entry,self))
      // Isolate the draw from worker scheduling and the outer loop's clock.
      // A blocking import cannot be compared under this model.
      const thread=host.pool.current,schedule=host.pool.schedule
      let name
      host.pool.schedule=()=>{
        assert.equal(thread.exit,undefined)
        if(thread.poll){
          assert(thread.poll(),`Blocking ${name} at step ${last}`)
          thread.poll=null
        }
      }
      try{
        for(let i=0;i<100000;i++){
          const next=x.run(tick)
          if(next===pc && x.stack()===stack){
            assert.equal(host.get(stack),ret)
            assert.deepEqual(snapshot(),before)
            drawn++
            nextTime=tick+8
            calls++
            presents+=frames()-count
            return
          }
          assert(imports[next],next.toString(16))
          name=imports[next]
          await host.invoke(name)
        }
        throw Error('Redraw did not return')
      }finally{host.pool.schedule=schedule}
    },
    finish(){
      if(extra)assert(calls>=300 && presents>=calls,JSON.stringify({calls,presents}))
      console.log('REDRAW',JSON.stringify({calls,presents}))
    }
  }
}
