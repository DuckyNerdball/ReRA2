// Pin the host browser's public key only after an explicitly requested LAN
// join. Sign each fresh description, never publish a stable ID or saved IP.
const storageKey='rera2.pairedHosts.v1'
const algorithm={name:'ECDSA',namedCurve:'P-256'}
const signing={name:'ECDSA',hash:'SHA-256'}
const encode=bytes=>btoa(String.fromCharCode(...new Uint8Array(bytes)))
const decode=value=>Uint8Array.from(atob(value),c=>c.charCodeAt(0))
const payload=(scope,sdp)=>new TextEncoder().encode(JSON.stringify(['ReRA2 host',scope,sdp]))
const validIP=ip=>typeof ip==='string'&&/^(?:10\.|192\.168\.|172\.(?:1[6-9]|2\d|3[01])\.)/.test(ip)&&
  ip.split('.').length===4&&ip.split('.').every(x=>/^(?:0|[1-9]\d{0,2})$/.test(x)&&Number(x)<=255)
function saved(){
  try{return JSON.parse(localStorage.getItem(storageKey)??'[]').filter(p=>validIP(p.ip)&&typeof p.key==='string'&&p.key.length===88).slice(0,8)}
  catch{return []}
}
export function pairedCount(){return saved().length}
export function forgetHosts(){try{localStorage.removeItem(storageKey)}catch{}}
export async function rememberHost(key,ip){
  try{
    if(!validIP(ip)||typeof key!=='string'||key.length!==88)return false
    await crypto.subtle.importKey('raw',decode(key),algorithm,false,['verify'])
    const hosts=saved().filter(p=>p.ip!==ip&&p.key!==key)
    localStorage.setItem(storageKey,JSON.stringify([{ip,key},...hosts].slice(0,8)))
    return true
  }catch{return false}
}

async function identity(create=false){
  if(!globalThis.indexedDB||!globalThis.crypto?.subtle)return
  const pair=create?await crypto.subtle.generateKey(algorithm,false,['sign','verify']):null
  return new Promise((resolve,reject)=>{
    const open=indexedDB.open('rera2.pairing',1)
    open.onupgradeneeded=()=>open.result.createObjectStore('identity')
    open.onerror=open.onblocked=()=>reject(Error('Pairing storage unavailable'))
    open.onsuccess=()=>{
      const db=open.result
      const tx=db.transaction('identity',create?'readwrite':'readonly')
      const store=tx.objectStore('identity'),read=store.get('host')
      read.onsuccess=()=>{if(create&&!read.result)store.put(pair,'host')}
      tx.oncomplete=()=>resolve(read.result??pair)
      tx.onabort=()=>reject(tx.error)
      db.close()
    }
  })
}
export async function hostKey(){
  try{return encode(await crypto.subtle.exportKey('raw',(await identity(true)).publicKey))}
  catch{return undefined}
}
export async function signHost(scope,sdp){
  try{
    const key=await identity()
    if(key){
      const sig=await crypto.subtle.sign(signing,key.privateKey,payload(scope,sdp))
      return sdp+'a=x-rera2-proof:'+encode(sig)+'\r\n'
    }
  }catch{} // Storage may be disabled. Normal discovery still works.
  return sdp
}
export async function pairedIP(scope,sdp){
  const proof=/a=x-rera2-proof:([A-Za-z0-9+/]{86}==)\r\n$/.exec(sdp)
  if(!proof)return
  const data=payload(scope,sdp.slice(0,proof.index))
  for(const {key,ip} of saved()){
    try{
      const pub=await crypto.subtle.importKey('raw',decode(key),algorithm,false,['verify'])
      if(await crypto.subtle.verify(signing,pub,decode(proof[1]),data))return ip
    }catch{}
  }
}

// Keep the original candidates. Only supplement signed, single-data-channel
// UDP host candidates, locally, while the original connection is unopened.
export async function tryPaired(pc,sdp,ip,active){
  if(!validIP(ip))return
  const mid=/^a=mid:(\S+)/m.exec(sdp)?.[1]??'0'
  for(const line of sdp.split('\r\n')){
    const m=/^a=(candidate:\S+ 1 udp \d+ )[a-z0-9-]+\.local (\d+ typ host(?: .*)?)$/i.exec(line)
    if(!m||!active())continue
    try{await pc.addIceCandidate({candidate:m[1]+ip+' '+m[2],sdpMid:mid,sdpMLineIndex:0})}catch{}
  }
}
