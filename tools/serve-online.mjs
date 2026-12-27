import {pathToFileURL} from 'node:url'
import {createRequire} from 'node:module'
import {readFileSync,createReadStream,statSync} from 'node:fs'
import {Readable} from 'node:stream'
import {extname} from 'node:path'
const {Miniflare,Response}=createRequire(import.meta.url)('miniflare')
const file=path=>new URL('..'+path,import.meta.url)
const types={'.mjs':'text/javascript','.wasm':'application/wasm','.json':'application/json',
  '.png':'image/png','.html':'text/html'}

export const stage=new URL('../build/local-standalone/',import.meta.url)
function serve(req,root,override) {
  let path=new URL(req.url).pathname
  if(path==='/' && override)return new Response('<!doctype html><title>RTC</title>',{headers:{'Content-Type':'text/html'}})
  if(path==='/')path='/index.html'
  if(!['GET','HEAD'].includes(req.method))return new Response(null,{status:405})
  if(!/^\/[\w./-]+$/.test(path))return new Response(null,{status:404})
  let source=new URL(path.slice(1),root)
  if(!source.href.startsWith(root.href))return new Response(null,{status:403})
  source=override?.(path)??source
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

export async function onlineStage({root=stage,override,port=0}={}) {
  const mf=new Miniflare({
    cf:false,port,host:'127.0.0.1',modules:true,compatibilityDate:'2025-09-01',
    durableObjects:{DIRECTORY:'Directory',ROOM:'Room',DISCOVERY:'Discovery'},serviceBindings:{STAGE:req=>serve(req,root,override)},
    outboundService:()=>{throw Error('unexpected external request')},
    script:readFileSync(file('/worker/lan.mjs'),'utf8').replace('export default {','const lan={')+
      readFileSync(file('/worker/online.mjs'),'utf8').replace('export default {','const worker={')+`
      export default {fetch(req,env) {
        const url=new URL(req.url)
        if(url.hostname!=='127.0.0.1')return new Response(null,{status:403})
        if(url.pathname.startsWith('/online/'))return worker.fetch(req,env)
        if(!['same-origin','none',null].includes(req.headers.get('Sec-Fetch-Site')))
          return new Response(null,{status:403})
        if(url.pathname.startsWith('/lan/')){
          const local=new Request(req)
          local.headers.set('CF-Connecting-IP','127.0.0.1')
          return lan.fetch(local,env)
        }
        return env.STAGE.fetch(req)
      }}`
  })
  try {return {url:(await mf.ready).href,dispose:()=>mf.dispose()}}
  catch(e){await mf.dispose();throw e}
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const {url,dispose}=await onlineStage({port:8943})
  console.log('Local Internet lobby preview',url)
  for(const sig of ['SIGTERM','SIGINT'])process.once(sig,()=>dispose())
}
