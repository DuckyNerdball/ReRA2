// Route only /objects/sha256/* to this Worker. The build emits the exact
// approved object sizes beside this module. No bucket listing or writes.
import sizes from './sizes.mjs'

const error=(status,headers)=>new Response(null,{status,headers})

export default {
  async fetch(request,env) {
    const url=new URL(request.url)
    if(request.method!=='GET')return error(405,{Allow:'GET'})
    const origin=request.headers.get('Origin')
    const site=request.headers.get('Sec-Fetch-Site')
    if((origin && origin!==url.origin) || (site && site!=='same-origin'))return error(403)
    const key=url.pathname.slice(1)
    if(url.search || !Object.hasOwn(sizes,key))return error(404)
    const size=sizes[key]
    const match=/^bytes=(\d+)-(\d+)$/.exec(request.headers.get('Range')??'')
    const offset=Number(match?.[1]),end=Number(match?.[2])
    if(!match || !Number.isSafeInteger(offset) || !Number.isSafeInteger(end) ||
       offset>end || end>=size)return error(416,{'Content-Range':'bytes */'+size})
    const length=end-offset+1
    const object=await env.GAME_DATA.get(key,{range:{offset,length}})
    if(!object)return error(404)
    if(object.size!==size || object.range?.offset!==offset || object.range?.length!==length){
      await object.body.cancel()
      return error(502)
    }
    return new Response(object.body,{status:206,headers:{
      'Content-Type':'application/octet-stream',
      'Content-Length':String(length),
      'Content-Range':`bytes ${offset}-${end}/${size}`,
      'Accept-Ranges':'bytes',
      'Cache-Control':'private, no-transform',
      'Cross-Origin-Resource-Policy':'same-origin',
      'X-Content-Type-Options':'nosniff'
    }})
  }
}
