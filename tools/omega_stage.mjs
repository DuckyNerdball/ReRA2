// This product includes software developed by the Ares Contributors.
// Local staging only. Copy allowlisted game data without DLLs or user settings.
import {mkdir,readFile,writeFile,copyFile,rename} from 'node:fs/promises'
import {Readable} from 'node:stream'
import {pipeline} from 'node:stream/promises'
import {createWriteStream} from 'node:fs'
import {directory} from '../tests/omega-directory.mjs'
import {collect} from '../web/omega-content.mjs'
import {resolve} from 'node:path'

const [moduleDir,base,patch,root]=process.argv.slice(2)
if(!root||!resolve(root).startsWith(resolve('build')+'/')||resolve(root).includes('cloudflare'))
  throw Error('Expected translated module, base, patch and local build directory')
const index=JSON.parse(await readFile(root+'/versions.json'))
if(!index.yuri?.config||!index['mental-omega']?.catalog)throw Error('Local Yuri and MO catalog required')
const out=root+'/omega'
await mkdir(out)
await mkdir(out+'/files')
for(const name of ['license_ares.txt','data.bin','meta.json','debug.wasm'])
  await copyFile(moduleDir+'/'+name,out+'/'+name)
let id=0
const files={base:[],patch:[]}
for(const [kind,path] of Object.entries({base,patch})){
  for(const [name,handle] of await collect(directory(path))){
    if(kind==='base' && ['expandmo97.mix','expandmo99.mix'].includes(name))continue
    const file=await handle.getFile()
    await pipeline(Readable.fromWeb(file.stream()),createWriteStream(out+'/files/'+id+'.bin'))
    files[kind].push([name,id++])
  }
}
await writeFile(out+'/files.json',JSON.stringify(files))
index['mental-omega'].omega=true
await writeFile(out+'/versions.json',JSON.stringify(index))
await rename(out+'/versions.json',root+'/versions.json')
console.log('Staged',id,'local MO resources')
