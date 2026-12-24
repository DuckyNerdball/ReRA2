// Diagnostic-only synchronous handoff. The CPU and memory remain in the running instance.
import {readFileSync,readSync,writeSync} from 'node:fs'

export function extensions(root,memory,guest,imports,callbacks) {
  let offset=0
  const handlers=new Map()
  const answer=Buffer.alloc(1)
  return function extend(cpu,pc,scratch,end) {
    if (handlers.has(pc)) return handlers.get(pc)(cpu,pc,guest)
    if (imports[pc] || !process.env.C3_EXTEND || pc<0x401000 || pc>=0x7e0000) return 0
    writeSync(1,'C3BLOCK '+pc+' '+scratch+' '+end+' '+Number(callbacks.has(pc))+'\n')
    if (readSync(0,answer)!==1 || !answer[0]) return 0
    const part=new WebAssembly.Module(readFileSync(root+'/extra.wasm'))
    const env={memory,memcpy:(d,s,n)=>{new Uint8Array(memory.buffer).copyWithin(d,s,s+n);return d},
      memset:(p,b,n)=>{new Uint8Array(memory.buffer).fill(b,p,p+n);return p}}
    env.memmove=env.memcpy
    const module=new WebAssembly.Instance(part,{env}).exports
    offset+=65536
    if (scratch+offset>end || module.__heap_base.value>scratch+offset) throw Error('extension arena exhausted')
    for (const address of JSON.parse(readFileSync(root+'/extra.json'))) handlers.set(address,module.step)
    return module.step(cpu,pc,guest)
  }
}
