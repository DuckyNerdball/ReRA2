// Local integrity audit. No network access. Supply a trusted stage.py tree.
import assert from 'node:assert/strict'
import {readFileSync,readdirSync,lstatSync,writeFileSync} from 'node:fs'
import {join,dirname,resolve,sep} from 'node:path'
import {createHash} from 'node:crypto'
import {campaigns} from '../web/campaign.mjs'

const root=process.argv[2]
const read=path=>readFileSync(join(root,path))
const json=path=>JSON.parse(read(path))
const hash=data=>createHash('sha256').update(data).digest('hex')
const versions=json('versions.json')
const allowed=new Set(['env.invoke_viij','env.invoke_ii','env.invoke_vi','env.invoke_vii',
  'env._emscripten_throw_longjmp','wasi_snapshot_preview1.fd_close','wasi_snapshot_preview1.fd_write',
  'wasi_snapshot_preview1.fd_seek'])
for (const game of ['ra2','yuri','mental-omega']) {
  const name='cover-'+game+'.png'
  const cover=read(name)
  assert.equal(cover.subarray(0,8).toString('hex'),'89504e470d0a1a0a',name)
  assert(cover.readUInt32BE(16)>0 && cover.readUInt32BE(20)>0,name)
}
const expectedModules=new Set()
const objects=new Set(),inventory=new Map()
let total=0,logical=0
for (const game of ['ra2','yuri']) {
  const {config,release,saves,campaign=[]}=versions[game]
  assert.deepEqual(json('releases/'+release+'/index.json'),versions)
  const profile=json(config)
  assert.equal(profile.profile,game)
  assert.equal(profile.release,release)
  assert.deepEqual(profile.saves,saves)
  const {menu,wasm}=profile
  assert.deepEqual(json(join(dirname(config),'mounts.json')),menu)
  const base=dirname(wasm)
  const build=base.split('/').at(-1)
  assert.equal(dirname(config).split('/').at(-1),build)
  assert.equal(saves.build,hash(Buffer.from([game,release,build,saves.content].join('/'))),
    'save identity must match the active build')
  assert(!('campaignModules' in profile || 'resumeMissions' in profile))
  assert.equal(join(wasm),join(base,game+'.wasm'))
  const modules=[join(base,game+'.wasm'),join(base,'launcher/debug.wasm')]
  for(const file of modules)expectedModules.add(file)
  const clips=Object.values(profile.briefingMedia?.clips??{})
  const menus=[menu]
  if(profile.briefingMedia)menus.push(profile.briefingMedia.archive)
  for(const path of clips)assert(/^\.\/(?:[\w-]+|campaign-media\/[a-f0-9]{64})\.bin$/.test(path))
  const checks=json(join(base,'checksums.json'))
  const {offline,...snapshot}=versions[game]
  if(offline || process.argv.includes('--offline')) {
    const manifest='offline-'+game+'.json'
    assert.equal(hash(read(manifest)),offline.digest)
    const pack=json(manifest)
    assert.equal(pack.game,game)
    assert.deepEqual(pack.profile,snapshot)
    assert.deepEqual(Object.keys(pack.files).filter(p=>p.endsWith('.wasm')).sort(),modules.sort())
    const required=[...readdirSync(root).filter(f=>/\.(mjs|png|html)$/.test(f)),
      join(dirname(config),'config.json'),join(base,'checksums.json'),
      ...Object.keys(checks).map(file=>join(base,file)),
      ...[...modules,...clips].map(path=>join(path))]
    for(const name of required) assert(Object.hasOwn(pack.files,name),name)
    let size=Object.values(Object.assign({},...menus.map(m=>m.objects))).reduce((n,obj)=>n+obj.size,0)
    for(const [name,digest] of Object.entries(pack.files)) {
      const bytes=read(name)
      assert.equal(hash(bytes),digest,name)
      size+=bytes.length
    }
    assert.equal(size,offline.size)
  }
  const files=[game+'.wasm','launcher/debug.wasm','launcher/meta.json','meta.json']
  assert.deepEqual(Object.keys(checks).sort(),files.slice().sort())
  for (const file of files) {
    const bytes=read(join(base,file))
    assert.equal(hash(bytes),checks[file],file)
    if(file.endsWith('.wasm')) {
      const module=new WebAssembly.Module(bytes)
      for(const {module:m,name,kind} of WebAssembly.Module.imports(module))
        assert(kind==='function' && allowed.has(m+'.'+name),m+'.'+name)
      for(const name of ['run','initializeData','regionSize'])assert(WebAssembly.Module.exports(module).some(x=>x.name===name),name)
    }
  }
  for (const menu of menus) for (const {path,digest,size} of menu.mounts) {
    assert(!/[/\\]|\.(dll|exe|sav|ini)$/i.test(path))
    assert(/^[a-f0-9]{64}$/.test(digest))
    const key='objects/sha256/'+digest.slice(0,2)+'/'+digest
    const obj=menu.objects[digest]
    assert.equal(size,obj.size)
    const bytes=read(key)
    assert.equal(bytes.length,size)
    assert.equal(hash(bytes),digest)
    const blocks=[]
    assert.equal(menu.blockSize,262144)
    for(let p=0;p<size;p+=menu.blockSize) blocks.push(hash(bytes.subarray(p,p+menu.blockSize)))
    assert.deepEqual(blocks,obj.blocks)
    logical+=size
    if (!objects.has(key)) total+=size
    objects.add(key)
    if(!inventory.has(key)) inventory.set(key,{key,size,sha256:digest,uses:[]})
    inventory.get(key).uses.push({game,path})
  }
  assert.equal(new Set(campaign).size,campaign.length)
  assert(campaign.every(m=>campaigns[game].includes(m)))
  if (versions[game].development) {
    assert.notEqual(versions[game].development.baseBuild,build)
    assert(!versions[game].workingSet)
    assert(!process.argv.includes('--all-openings'),'development modules need fresh campaign verification')
  }
  if (process.argv.includes('--all-openings')) {
    if(versions[game].workingSet){
      const digest=checks[game+'.wasm']
      assert.equal(versions[game].workingSet,digest)
      const common=json(join(dirname(config),'common.json'))
      assert.equal(common.wasm,digest)
      for(const mission of campaign){
        const hint=json(join(dirname(config),'campaign',mission+'.json'))
        assert.equal(hint.mission,mission)
        assert.equal(hint.wasm,digest)
        assert.deepEqual(hint.depends,['../common.json'])
      }
    }
    assert.deepEqual([...campaign].sort(),[...campaigns[game]].sort())
  }
  if (process.argv.includes('--all-choices')) {
    const prior=versions[game].previousOpenings
    if(prior) assert(/^[a-f0-9]{64}$/.test(prior.wasm) && prior.wasm!==checks[game+'.wasm'])
    assert.deepEqual([...campaign,...(prior?.missions??[])].sort(),[...campaigns[game]].sort())
  }
  console.log(game,checks[game+'.wasm'],menu.mounts.length,'mounts',campaign.length,'indexed missions')
}
if(versions['mental-omega']?.omega){
  assert(!process.argv.includes('--inventory'),'use cloudflare_build.py to exclude private MO data')
  const dir=join(root,'omega')
  const {base,patch}=json('omega/files.json')
  const ids=[...base,...patch].map(([,id])=>id).sort((a,b)=>a-b)
  assert(ids.length && ids.every((id,i)=>id===i),'MO resource ids')
  const files=['files.json','meta.json','license_ares.txt','debug.wasm',...ids.map(id=>'files/'+id+'.bin')]
  const entries=readdirSync(dir,{recursive:true}).filter(p=>p!=='files')
  if(entries.includes('checksums.json')){
    const checks=json('omega/checksums.json')
    assert.deepEqual(Object.keys(checks).sort(),files.slice().sort())
    for(const file of files)assert.equal(hash(read('omega/'+file)),checks[file],file)
    files.push('checksums.json')
  }
  assert.deepEqual(entries.sort(),files.sort(),'unexpected or missing MO file')
  for(const file of files)assert(lstatSync(join(dir,file)).isFile(),file)
  const module=new WebAssembly.Module(read('omega/debug.wasm'))
  for(const {module:m,name,kind} of WebAssembly.Module.imports(module))
    assert(kind==='function' && allowed.has(m+'.'+name),m+'.'+name)
  const exports=new Set(WebAssembly.Module.exports(module).map(item=>item.name))
  for(const key of ['run','attach','setBattle','enterGuest','initializeData','regionSize'])assert(exports.has(key),key)
  expectedModules.add('omega/debug.wasm')
  console.log('Local MO extension',ids.length,'resources')
}
assert.deepEqual(readdirSync(root,{recursive:true}).filter(p=>p.endsWith('.wasm')).sort(),
  [...expectedModules].sort(),'unexpected or missing release module')
for (const name of readdirSync(join(root,'objects'),{recursive:true})) {
  const key=join('objects',name)
  const info=lstatSync(join(root,key))
  assert(info.isDirectory() || info.isFile() && objects.has(key),'unexpected object '+key)
}
console.log(JSON.stringify({objects:objects.size,bytes:total,logicalBytes:logical,deduplicated:logical-total}))

// Issue an inventory only after verifying the complete local object set.
// Never mix deployment metadata with the binary objects or overwrite a file.
const output=process.argv.indexOf('--inventory')
if(output!==-1) {
  const entries=[...inventory.keys()].sort().map(key=>inventory.get(key))
  const manifest={version:1,indexSHA256:hash(read('versions.json')),bytes:total,entries}
  const dest=process.argv[output+1]
  assert(dest && !dest.startsWith('--'),'expected an inventory destination')
  assert(!resolve(dest).startsWith(resolve(root)+sep),'keep the inventory outside the site')
  writeFileSync(dest,JSON.stringify(manifest,null,2)+'\n',{flag:'wx'})
}
