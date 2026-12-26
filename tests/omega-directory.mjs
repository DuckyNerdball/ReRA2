import {readdir} from 'node:fs/promises'
import {openAsBlob} from 'node:fs'
import {join} from 'node:path'
export function directory(root){
  return {kind:'directory',async *values(){
    for(const item of await readdir(root,{withFileTypes:true})){
      const path=join(root,item.name)
      if(item.isDirectory())yield {...directory(path),name:item.name}
      if(item.isFile())yield {kind:'file',name:item.name,getFile:()=>openAsBlob(path)}
    }
  }}
}
