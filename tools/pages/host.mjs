import {home} from './home.mjs'
import {browserStore} from './files.mjs'
import {run} from './runtime.mjs'
import {packed} from './packed.mjs'

async function json(path){
  const response=await fetch(path,{cache:'no-cache'})
  if(!response.ok)throw Error('Missing '+path)
  return response.json()
}
try {
  const [index,manifest,store]=await Promise.all([
    json('./versions.json'),json('./packed.json'),browserStore()
  ])
  await home({index,run,store,installations:packed(index,manifest,store)})
} catch(e) {
  document.querySelector('[role=status]').textContent=e.message
}
