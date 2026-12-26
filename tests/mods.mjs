import assert from 'node:assert/strict'
import {Files} from '../web/files.mjs'
import {importPack,applyMods,readMods,modProfile,mountMods} from '../web/mods.mjs'
import {Saves} from '../web/saves.mjs'

const data=new Map()
const store={get:k=>data.get(k),keys:()=>[...data.keys()],put:(k,v)=>data.set(k,v),async remove(k){data.delete(k)}}
for(const game of ['ra2','yuri']) {
  const profile={release:'local1',saves:{build:'a'.repeat(64),content:'b'.repeat(64)}}
  const rules=game==='ra2'?'rules.ini':'rulesmd.ini'
  const make=async(name,value,meta={})=>importPack(game,[
    new File([JSON.stringify({game,name,version:'1',...meta})],'mod.json'),
    new File(['[General]\r\nBuildSpeed='+value],rules.toUpperCase()),
    new File(['fake archive for mount tests'],'expand02.mix')
  ])
  const a=await make('A',1),b=await make('B',2)
  const blobs=new Map([...a.blobs,...b.blobs])
  const empty=await readMods(store,game)
  const save=(state,packs)=>applyMods(store,game,profile,{...state,packs},blobs)
  let prior=await save(empty,[a.pack,b.pack])
  const files=new Files(game,[[rules,new Blob(['original'])]],store)
  const original=files.base.get(rules)
  await mountMods(files,store,game,prior)
  assert.match(await files.base.get(rules).text(),/Speed=2$/)
  assert.equal(await files.base.get('expand02.mix').text(),'fake archive for mount tests')
  await assert.rejects(files.open(rules,'w'))
  await assert.rejects(save(empty,[]),/another tab/)
  const first=await modProfile(profile,prior)
  const next=await save(prior,[b.pack,a.pack])
  assert.notEqual(new Saves(store,game,first).prefix,new Saves(store,game,await modProfile(profile,next)).prefix)
  const reversed=new Files(game,[[rules,original]],store)
  await mountMods(reversed,store,game,next)
  assert.match(await reversed.base.get(rules).text(),/Speed=1$/)
  assert.equal(await original.text(),'original')
  await assert.rejects(save(next,[(await make('X',3,{release:'other'})).pack]))
  await assert.rejects(make('Y',1,{game:'other'}))
  await assert.rejects(importPack(game,[new File(['a'],'thing.dll')]))
  await assert.rejects(importPack(game,[new File(['x'],'ra2.ini')]))
  const disabled=await save(next,next.packs.map(p=>({...p,enabled:false})))
  assert.equal(await modProfile(profile,disabled),profile)
  const before=await readMods(store,game)
  assert.equal(before.revision,disabled.revision)
  const damaged=game==='ra2'?a:b
  data.delete('mods/'+game+'/'+damaged.pack.files[0].digest)
  await assert.rejects(mountMods(reversed,store,game,next))
  await save(before,[])
  assert.deepEqual([...data.keys()].filter(k=>k.startsWith('mods/'+game+'/')),['mods/'+game+'/index'])
}
console.log('Ordered mounts, rejection, save namespaces, restore and removal OK')
