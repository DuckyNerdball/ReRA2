// Replay each mission in its own store, importing the save in another process.
import {campaigns} from '../web/campaign.mjs'
import {execFile} from 'node:child_process'
import {readFileSync} from 'node:fs'
import {createHash} from 'node:crypto'
import {join} from 'node:path'
import {fileURLToPath} from 'node:url'
import {promisify} from 'node:util'

const [, ,dir,jobs='1',...selected]=process.argv
const {game}=JSON.parse(readFileSync(join(dir,'mount.json')))
const queue=selected.length?selected:[...campaigns[game]]
if (!/^[1-4]$/.test(jobs) || !queue.every(m=>campaigns[game].includes(m))) throw Error('invalid batch')
const wasm=createHash('sha256').update(readFileSync(join(dir,'debug.wasm'))).digest('hex')
const driver=fileURLToPath(new URL('save-roundtrip.mjs',import.meta.url))
async function worker() {
  while(queue.length) {
    const mission=queue.shift()
    let result
    try {
      const {stdout}=await promisify(execFile)(process.execPath,[driver,dir,mission])
      const [,profile,name,size,first,last]=stdout.trim().match(/^(\w+) (\w+\.sav) (\d+) package bytes, resumed (\d+) (\d+)$/)??[]
      if (profile!==game || name!==mission.replace(/\.map$/,'.sav') || !(+last>=+first+10)) throw Error('unexpected restore')
      result={passed:true,size:+size,first:+first,last:+last}
    } catch(e) {
      result={passed:false,error:(e.stderr??e.message).match(/(?:Missing block|unresolved|AssertionError|Error:)[^\n]+/)?.[0]?.slice(0,150)??'failed'}
      process.exitCode=1
    }
    console.log(JSON.stringify({game,wasm,mission,...result}))
  }
}
await Promise.all(Array.from({length:+jobs},worker))
