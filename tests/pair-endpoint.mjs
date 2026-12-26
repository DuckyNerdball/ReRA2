import {frameSample} from './frame-input.mjs'
import {missionQueue} from '../web/mission-queue.mjs'
import {once} from 'node:events'
import assert from 'node:assert/strict'

// Shared-control diagnostic. Run the regular guest in two separate Node processes.
export function endpoint(game,host,seeds) {
  const sample=frameSample(game,host,seeds)
  let queue,frame=0,pending=[]
  return ()=>{
    const row=sample()
    if(!row) {
      const orders=queue?.take(frame)
      if(orders)pending.push(...orders)
      return
    }
    frame=row.frame
    queue??=missionQueue(game,host,0)
    const response=once(process,'message')
    process.send({row,commands:pending})
    pending=[]
    return response.then(([batch])=>{
      assert.equal(batch.frame,frame)
      if(batch.commands.length)queue.apply(frame,batch.commands)
      return frame===145
    })
  }
}
