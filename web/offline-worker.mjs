// Online pages remain network-only. A completed snapshot has its own URL so
// a new release cannot replace imports or build files in a running game.
const scope=self.registration.scope
const catalog=scope+'offline/current'
self.addEventListener('install',e=>e.waitUntil(self.skipWaiting()))
self.addEventListener('activate',e=>e.waitUntil(self.clients.claim()))
self.addEventListener('fetch',event=>{
  const request=event.request
  if(request.method!=='GET' || !request.url.startsWith(scope)) return
  const path=request.url.slice(scope.length).split(/[?#]/)[0]
  const match=/^offline\/(ra2|yuri)\/([a-f0-9]{64})\/(.*)$/.exec(path)
  if(match) {
    event.respondWith((async()=>{
      const [,game,digest,file]=match
      const response=await caches.match(scope+(file||'index.html'),{cacheName:'rera2-'+game+'-'+digest})
      if(!response) return new Response('Offline file missing',{status:404})
      if(file==='versions.json') {
        const versions=await response.json()
        const index=await caches.match(catalog,{cacheName:'rera2-directory'})
        const records=index?await index.json():{}
        for(const id of ['ra2','yuri']) {
          if(id!==game && records[id]) versions[id]={snapshot:records[id].digest}
        }
        return Response.json(versions)
      }
      // Do not propagate the online URL as the base of relative module imports.
      return new Response(response.body,{headers:response.headers})
    })())
  } else if(request.mode==='navigate' && (!path || path==='index.html')) {
    event.respondWith(fetch(request).catch(async error=>{
      const record=await caches.match(catalog,{cacheName:'rera2-directory'})
      if(!record) throw error
      return Response.redirect(scope+(await record.json()).latest)
    }))
  }
})
