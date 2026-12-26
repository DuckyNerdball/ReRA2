import {createRequire} from 'node:module'
import {readFileSync,createReadStream,existsSync,statSync} from 'node:fs'
import {Readable} from 'node:stream'
import {extname} from 'node:path'
const {Miniflare,Response}=createRequire(import.meta.url)('miniflare')
const file=path=>new URL('..'+path,import.meta.url)
const types={'.mjs':'text/javascript','.wasm':'application/wasm','.json':'application/json',
  '.png':'image/png','.html':'text/html'}

export const stage=new URL('../build/local-standalone/',import.meta.url)
function serve(req,peer,root) {
  const path=new URL(req.url).pathname
  if(path==='/')return new Response('<!doctype html><title>RTC</title>',{headers:{'Content-Type':'text/html'}})
  if(!/^\/[\w./-]+$/.test(path))return new Response(null,{status:404})
  let source=new URL(path.slice(1),root)
  if(!source.href.startsWith(root.href))return new Response(null,{status:403})
  if(peer && path===peer.path)source=peer.source
  if(/^\/[\w-]+\.mjs$/.test(path)&&existsSync(file('/web'+path)))source=file('/web'+path)
  if(['/observe.mjs','/sim-rng.mjs'].includes(path))source=file('/tools'+path)
  if(['/rtc-game.mjs','/pointer-route.mjs'].includes(path))source=file('/tests'+path)
  const stat=statSync(source,{throwIfNoEntry:false})
  if(!stat?.isFile())return new Response(null,{status:404})
  const headers={'Content-Type':types[extname(path)]||'application/octet-stream','Cache-Control':'no-store'}
  const range=req.headers.get('Range')
  let start=0,end=stat.size-1
  if(range||path.startsWith('/objects/')) {
    const match=/^bytes=(\d+)-(\d+)$/.exec(range)
    if(!match||+match[1]>+match[2]||+match[2]>end)return new Response(null,{status:416})
    start=+match[1]
    end=+match[2]
    headers['Content-Range']='bytes '+start+'-'+end+'/'+stat.size
  }
  headers['Content-Length']=String(end-start+1)
  const body=stat.size&&req.method==='GET'?Readable.toWeb(createReadStream(source,{start,end})):null
  return new Response(body,{headers,status:range?206:200})
}

export async function rtcStage(peer,root=stage) {
  const mf=new Miniflare({
    cf:false,host:'127.0.0.1',modules:true,compatibilityDate:'2025-09-01',
    durableObjects:{DIRECTORY:'Directory',ROOM:'Room'},serviceBindings:{STAGE:req=>serve(req,peer,root)},
    outboundService:()=>{throw Error('unexpected external request')},
    script:readFileSync(file('/worker/online.mjs'),'utf8').replace('export default {','const worker={')+`
      export default {fetch(req,env) {
        const url=new URL(req.url)
        if(url.hostname!=='127.0.0.1'||!['same-origin','none',null].includes(req.headers.get('Sec-Fetch-Site')))
          return new Response(null,{status:403})
        return url.pathname.startsWith('/online/')?worker.fetch(req,env):env.STAGE.fetch(req)
      }}`
  })
  try {return {url:(await mf.ready).href,dispose:()=>mf.dispose()}}
  catch(e){await mf.dispose();throw e}
}
