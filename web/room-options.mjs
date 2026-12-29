// The same numeric ranges as skirmish. Keep the two directory validators
// (Cloudflare and the standalone Python launcher) in sync with these.
export function roomRanges(game){
  const mo=game==='mental-omega'
  return {speed:[0,6,1],credits:[5000,mo?50000:10000,500],units:[0,mo?50:10,1]}
}
export function validOptions(game,values){
  return !!values&&typeof values==='object'&&!Array.isArray(values)&&Object.keys(values).length===7&&
    ['shortGame','redeploy','crates','superWeapons'].every(k=>Object.hasOwn(values,k)&&typeof values[k]==='boolean')&&
    Object.entries(roomRanges(game)).every(([key,[min,max,step]])=>{
      const n=values[key]
      return Object.hasOwn(values,key)&&Number.isInteger(n)&&n>=min&&n<=max&&n%step===0
    })
}
