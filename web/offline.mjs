import {rangeMounts} from './ranges.mjs'
import {migrateSaves} from './saves.mjs'

const base=new URL('./',import.meta.url)
const key=new URL('offline/current',base).href
const filesFor=(game,id)=>'rera2-'+game+'-'+id
const route=(game,id)=>'offline/'+game+'/'+id+'/'
const decode=bytes=>JSON.parse(new TextDecoder().decode(bytes))
async function checked(path,digest,signal) {
  const url=new URL(path,base)
  if(!url.href.startsWith(base.href)) throw Error('Invalid offline path')
  const response=await fetch(url,{cache:'no-store',signal,redirect:'error'})
  if(response.status!==200) throw Error(path+' HTTP '+response.status)
  const bytes=await response.arrayBuffer()
  const hash=await crypto.subtle.digest('SHA-256',bytes)
  if(Array.from(new Uint8Array(hash),b=>b.toString(16).padStart(2,'0')).join('')!==digest)
    throw Error('Checksum mismatch · '+path)
  return {bytes,url,type:response.headers.get('Content-Type')}
}

// Read bounded, aligned batches. OPFS blocks written before cancellation
// remain resumable and shared with normal online sessions and other profiles.
export async function downloadBlocks(menu,store,request,signal,progress) {
  const entries=rangeMounts(menu,store,request)
  const seen=new Set()
  let done=0
  for(const [i,[,file]] of entries.entries()) {
    const {digest}=menu.mounts[i]
    if(seen.has(digest)) continue
    seen.add(digest)
    for(let start=0;start<file.size;start+=menu.blockSize*8) {
      signal.throwIfAborted()
      const chunk=file.slice(start,start+menu.blockSize*8)
      await chunk.arrayBuffer()
      progress(done+=chunk.size)
    }
  }
}

async function readDirectory(cache) {
  const response=await cache.match(key)
  return response?response.json():{}
}
async function install(game,profile,store,signal,progress) {
  const {digest}=profile.offline
  const pack=decode((await checked('offline-'+game+'.json',digest,signal)).bytes)
  if(pack.game!==game || pack.profile.config!==profile.config || pack.profile.release!==profile.release)
    throw Error('Version mismatch')
  const directory=await caches.open('rera2-directory')
  const records=await readDirectory(directory)
  const old=records[game]
  const cache=await caches.open(filesFor(game,digest))
  let config,done=0
  for(const [path,hash] of Object.entries(pack.files)) {
    const {url,bytes,type}=await checked(path,hash,signal)
    if(url.href===new URL(profile.config,base).href) config=decode(bytes)
    await cache.put(url,new Response(bytes,{headers:{'Content-Type':type}}))
    progress(done+=bytes.byteLength)
  }
  if(config?.profile!==game || config.release!==profile.release) throw Error('Config mismatch')
  const build=profile.config.split('/').at(-2)
  if(config.wasm!=='./builds/'+build+'/'+game+'.wasm' ||
      ['build','content','mod','engine'].some(k=>config.saves?.[k]!==pack.profile.saves?.[k]))
    throw Error('Invalid build or save identity')
  const menus=[config.menu]
  if(config.briefingMedia)menus.push(config.briefingMedia.archive)
  for(const menu of menus)await downloadBlocks(menu,store,(path,start,size)=>fetch(new URL(path,base),{
    signal,headers:{Range:'bytes='+start+'-'+(start+size-1)}
  }),signal,n=>progress(done+n))
  signal.throwIfAborted()
  const snapshot={...pack.profile,installed:true}
  await cache.put(new URL('versions.json',base),Response.json({[game]:snapshot}))
  const worker=await navigator.serviceWorker.register(new URL('offline-worker.mjs',base),{scope:base.href})
  await navigator.serviceWorker.ready
  if(!worker.active) throw Error('Offline worker unavailable')
  if(old && old.digest!==digest) {
    const result=await migrateSaves(store,game,old.profile,snapshot)
    if(result.errors.length) throw Error(result.errors[0].error)
  }
  signal.throwIfAborted()
  records[game]={digest,profile:snapshot,previous:old?.digest===digest?old.previous:old?.digest}
  records.latest=route(game,digest)
  await directory.put(key,Response.json(records))
}

export async function offlineControl(parent,game,profile,store,language) {
  const t=(en,zh)=>language==='en'?en:zh
  if(!('serviceWorker' in navigator) || !globalThis.caches || !navigator.locks) return
  const directory=await caches.open('rera2-directory')
  const record=(await readDirectory(directory))[game]
  const row=document.createElement('div')
  row.className='offline'
  function link(caption,id) {
    const a=document.createElement('a')
    a.href=new URL(route(game,id),base)
    a.textContent=caption
    row.append(a)
  }
  if(record) link(t('Play offline','离线启动'),record.digest)
  if(record?.previous) link(t('Previous version','上一版'),record.previous)
  const button=document.createElement('button')
  const label=record?.digest===profile.offline.digest?t('Verify offline files','校验离线文件'):
    (record?t('Update offline','更新离线版'):t('Download offline','下载离线版'))+
    ' · '+Math.ceil(profile.offline.size/1048576)+' MiB'
  button.textContent=label
  const status=document.createElement('span')
  status.setAttribute('aria-live','polite')
  let controller
  button.onclick=async()=>{
    if(controller) return controller.abort()
    controller=new AbortController()
    const {signal}=controller
    button.textContent=t('Cancel','取消')
    status.textContent=t('Preparing…','正在准备…')
    try {
      await navigator.locks.request('rera2-offline',{signal},()=>install(game,profile,store,signal,n=>{
        status.textContent=Math.floor(n/profile.offline.size*100)+'%'
      }))
      row.remove()
      await offlineControl(parent,game,profile,store,language)
    } catch(e) {
      status.textContent=signal.aborted?t('Paused','已暂停'):e.message
    } finally {controller=null;button.textContent=label}
  }
  row.append(button,status)
  parent.append(row)
}
