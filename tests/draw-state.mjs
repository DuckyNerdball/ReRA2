// Private render probes only. Ignore host timing, pointers to graphics buffers
// and local cursor state. Compare observable simulation state across one draw.
import {observer} from './observe.mjs'
import {rngState} from './sim-rng.mjs'

export function drawState(game,get){
  const scenario=get(game==='yuri'?0xa8b230:0xa3d290)
  const objects=observer(game)(get)
  if(!scenario || !objects)throw Error('Redraw outside an active scenario')
  return {
    nextObject:get(scenario+0x214),
    random:JSON.stringify(rngState(game,get)),
    objects:JSON.stringify(objects)
  }
}
