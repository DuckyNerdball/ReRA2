import {existsSync} from 'node:fs'
import {onlineStage,stage} from '../tools/serve-online.mjs'
export {stage}
const file=path=>new URL('..'+path,import.meta.url)

export function rtcStage(peer,root=stage,download,port=0) {
  function override(path) {
    if(download && path.startsWith('/download/'))return new URL(path.slice(10),download)
    if(peer && path===peer.path)return peer.source
    if((peer||!process.env.TEST_STAGE)&&/^\/[\w-]+\.mjs$/.test(path)&&existsSync(file('/web'+path)))return file('/web'+path)
    if(['/observe.mjs','/sim-rng.mjs'].includes(path))return file('/tools'+path)
    if(['/rtc-game.mjs','/pointer-route.mjs'].includes(path))return file('/tests'+path)
  }
  return onlineStage({root,override,port})
}
