// Installed resources stay on the user's machine. This entry point is only
// included in the download build, independent of the web offline cache.
import {home} from './home.mjs'
import {browserStore} from './files.mjs'
import {Installations} from './launcher.mjs'
import {run} from './runtime.mjs'

function selectFolder(id) {
  if (window.showDirectoryPicker) return window.showDirectoryPicker({id,mode:'read'})
  return new Promise((resolve,reject)=>{
    const input=document.createElement('input')
    input.type='file'
    if (!('webkitdirectory' in input)) return reject(Error('Folder selection unavailable'))
    input.webkitdirectory=true
    input.oncancel=()=>reject(new DOMException('Cancelled','AbortError'))
    input.onchange=()=>{
      const handles=[]
      for (const file of input.files) {
        const path=file.webkitRelativePath.split('/').slice(1)
        if(path.length===1 || id==='mental-omega')
          handles.push({name:path.join('/'),kind:'file',getFile:async()=>file})
      }
      resolve(handles)
    }
    input.click()
  })
}

// Save directory handles only. Never prompt for permission on startup.
function handles(id,dir) {
  return new Promise((resolve,reject)=>{
    const db=indexedDB.open('rera2-installations',1)
    db.onupgradeneeded=()=>db.result.createObjectStore('folders')
    db.onerror=()=>reject(db.error)
    db.onsuccess=()=>{
      const connection=db.result
      try {
        const tx=connection.transaction('folders',dir?'readwrite':'readonly')
        const store=tx.objectStore('folders')
        const request=dir?store.put(dir,id):store.get(id)
        tx.oncomplete=()=>resolve(request.result)
        tx.onabort=()=>reject(tx.error)
      } catch(e) { reject(e) }
      finally { connection.close() }
    }
  })
}

selectFolder.remember=async(id,dir)=>{
  if (dir.kind==='directory') await handles(id,dir).catch(()=>{})
}

try {
  const index=await (await fetch('./versions.json')).json()
  const installations=new Installations(index)
  for (const id of ['ra2','yuri','mental-omega']) {
    try {
      const dir=await handles(id)
      if (await dir?.queryPermission({mode:'read'})==='granted') await installations.select(id,dir)
    } catch { /* Permission revoked or folder moved. Keep the picker available. */ }
  }
  await home({run,store:await browserStore(),index,installations,chooseDirectory:selectFolder})
} catch(e) {
  document.querySelector('[role=status]').textContent=e.message
}
