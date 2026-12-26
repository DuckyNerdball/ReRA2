import {importPack,applyMods,readMods,mountMods} from '../web/mods.mjs'
import assert from 'node:assert/strict'
export async function installFixture(game,files,mode) {
  const path=game==='ra2'?'ra2.csf':'ra2md.csf'
  const base=Buffer.from(await files.base.get(path).arrayBuffer())
  const csf=text=>Buffer.from(text,'utf16le').map(b=>255-b)
  const original=csf('America')
  const prior=await readMods(files.store,game)
  const packs=[],blobs=new Map()
  for(const id of mode==='off'?'ba':mode==='plain'?'':mode) {
    const data=Buffer.from(base)
    const text=id==='a'?'Layer A':'Layer B'
    let n=0
    for(let pos=data.indexOf(original);pos>=0;pos=data.indexOf(original,pos+14)) {
      csf(text).copy(data,pos)
      n++
    }
    assert(n>0)
    const item=await importPack(game,[new File([data],path)])
    packs.push({...item.pack,enabled:mode!=='off'})
    for(const [k,v] of item.blobs) blobs.set(k,v)
  }
  await applyMods(files.store,game,{release:'test',saves:{}},{...prior,packs},blobs)
  await mountMods(files,files.store,game,await readMods(files.store,game))
  return box=>{
    const label=box.items.find(i=>i.id===1697).options[1].text
    assert.equal(label,({plain:'America',a:'Layer A',ab:'Layer B',ba:'Layer A',off:'America'})[mode])
    console.log('MOD_TEST',mode,label)
  }
}
