import {importPack} from './mods.mjs'

const styles=`
dialog.resource-mods{width:min(41rem,94vw);padding:0;border-top:3px solid var(--accent);overflow-wrap:anywhere}
.resource-mods .sheet{display:grid;gap:1rem;grid-template-columns:100%;padding:clamp(1rem,4vw,1.55rem)}
.resource-mods .row{display:flex;align-items:center;justify-content:space-between;gap:.65rem;flex-wrap:wrap}
.resource-mods .grow{flex:1 1 12rem;min-width:0}
.resource-mods h2{margin:.25rem 0 0}
.resource-mods .edition{color:var(--accent);font-size:.8rem;letter-spacing:.08em;font-weight:700;text-transform:uppercase}
.resource-mods .muted,.resource-mods summary{color:#bbc4d0;font-size:.88rem}
.resource-mods .drop{background:#0f1219;border:1px dashed #ffffff45;padding:.9rem;border-radius:6px}
.resource-mods .drop.over{border-color:var(--accent)}
.resource-mods .list{display:grid;gap:.55rem;grid-template-columns:100%}
.resource-mods article{border:1px solid #ffffff21;border-left:3px solid #ffffff30;border-radius:5px;background:#10141a;padding:.8rem}
.resource-mods article.active{border-left-color:var(--accent);background:linear-gradient(100deg,#ffffff08,transparent),#181c24}
.resource-mods .index{font-size:.83rem;font-variant-numeric:tabular-nums;color:#b1bdcc}
.resource-mods .actions{display:flex;gap:.5rem;flex-wrap:wrap;align-items:center}
.resource-mods .actions button{font-size:.9rem;padding:.35rem .65rem}
.resource-mods label{cursor:pointer;margin:0;justify-content:flex-start;gap:.45rem;font-size:.9rem}
.resource-mods input{width:1rem;height:1rem;margin:0}
.resource-mods details{margin:.55rem 0 0}
.resource-mods .paths{max-height:10rem;overflow:auto;font-size:.84rem;margin-top:.4rem;line-height:1.8}
.resource-mods .warning{color:#ffca86;background:#54351838;border:1px solid #ffca8638;border-radius:5px;padding:.75rem}
.resource-mods .warning:empty,.resource-mods output:empty{display:none}
.resource-mods .danger{color:#ffb7ac}
.resource-mods .apply{color:#111820;background:#e3e7ec;font-weight:650}
.resource-mods button.apply:enabled:hover{background:white}
.resource-mods .bar{position:sticky;bottom:0;background:#161a21;border-top:1px solid #ffffff24;padding:.85rem clamp(1rem,4vw,1.55rem);display:grid;gap:.65rem}
.resource-mods output{max-height:6rem;overflow:auto}
@media(max-width:450px){.resource-mods article .actions{width:100%}.resource-mods article label{margin-right:auto}}
@media(max-height:450px){.resource-mods .bar{position:static}}
`

export function openMods(game,language,state,apply) {
  const t=(en,zh)=>language==='zh-CN'?zh:en
  const packs=state.packs.map(pack=>({...pack}))
  const blobs=new Map()
  const expanded=new Set()
  function node(tag,cls='',text='') {
    return Object.assign(document.createElement(tag),{className:cls,textContent:text})
  }
  function group(cls,...children) {
    const el=node('div',cls)
    el.append(...children)
    return el
  }
  function button(text,onclick,cls='') {
    return Object.assign(node('button',cls,text),{type:'button',onclick})
  }
  const dialog=node('dialog','resource-mods')
  const title=t('Resource mods','资源 Mod')
  dialog.lang=language
  dialog.dataset.game=game
  dialog.setAttribute('aria-label',title)
  const edition=game==='ra2'?t('Red Alert 2','红色警戒 2'):t('Yuri’s Revenge','尤里的复仇')
  const heading=group('',node('div','edition',edition),node('h2','',title))
  const picker=Object.assign(node('input'),{type:'file',multiple:true,hidden:true})
  picker.accept='.json,.ini,.mix,.shp,.vxl,.hva,.pal,.pcx,.csf,.tmp,.sno,.tem,.urb,.des,.lun,.ubn,.vpl,.fnt'
  const add=button(t('Choose files','选择文件'),()=>picker.click())
  const drop=group('row drop',node('div','muted grow',t(
    'Drop or select files from one folder for each mod. Include mod.json if available.',
    '每次拖入或多选同一文件夹中的一组资源。如有 mod.json，请一并选择。')),picker,add)
  const manifest=node('details')
  manifest.append(node('summary','',t('Optional mod.json','可选的 mod.json')),
    node('div','muted',t('Set game to ','game 必须设为 ')+game+t(
      '. Set name and version, and optionally content (base SHA-256) and release. Without mod.json, the first filename and version local are used.',
      '。可填写 name、version，也可指定 content（基础资源 SHA-256）和 release。无此文件时使用首个文件名和版本 local。')))
  drop.append(manifest)
  const description=node('div','muted',t(
    'Mods load from top to bottom. For matching paths, the last enabled mod replaces the entire file.',
    '按从上到下的顺序加载。路径相同时，列表中最后一个已启用的资源包将覆盖整个文件。'))
  const list=node('div','list')
  const warning=node('div','warning')
  warning.setAttribute('aria-live','polite')
  const count=node('span','muted')
  const status=node('output')
  const cancel=button(t('Cancel','取消'),()=>dialog.close())
  const submit=button(t('Apply','应用'),()=>task(true,async()=>{
    const used=new Map()
    for (const p of packs) for (const file of p.files) {
      if (blobs.has(file.digest)) used.set(file.digest,blobs.get(file.digest))
    }
    await apply({...state,packs},used)
    dialog.close()
  }),'apply')
  const sheet=group('sheet',heading,drop,description,list,warning)
  dialog.append(node('style','',styles),sheet,group('bar',status,group('row',count,group('row',cancel,submit))))

  function render(focus) {
    list.replaceChildren()
    warning.replaceChildren()
    const providers=new Map()
    const enabled=packs.filter(p=>p.enabled)
    count.textContent=enabled.length+' / '+packs.length+t(' enabled',' 已启用')
    if (!packs.length) list.append(node('div','muted',t('No mods installed.','尚未安装资源包。')))
    for (const [i,p] of packs.entries()) {
      for (const file of p.enabled?p.files:[]) {
        const path=file.path.replaceAll('\\','/').toLowerCase()
        if (!providers.has(path)) providers.set(path,[])
        providers.get(path).push(i)
      }
      const item=node('article',p.enabled?'active':'')
      const index=node('span','index',String(i+1).padStart(2,'0'))
      const info=group('grow',node('strong','',p.name),node('div','muted',p.id+' · '+p.version))
      const toggle=Object.assign(node('input'),{type:'checkbox',checked:p.enabled})
      toggle.setAttribute('aria-label',t('Enable ','启用 ')+p.name)
      toggle.onchange=()=>{
        p.enabled=toggle.checked
        render(i)
      }
      const label=node('label')
      label.append(toggle,p.enabled?t('On','启用'):t('Off','停用'))
      function move(delta) {
        packs.splice(i,1)
        packs.splice(i+delta,0,p)
        render(i+delta)
      }
      const up=button('↑',()=>move(-1))
      const down=button('↓',()=>move(1))
      up.disabled=i===0
      down.disabled=i===packs.length-1
      up.title=t('Move up','上移')
      down.title=t('Move down','下移')
      for (const b of [up,down]) b.setAttribute('aria-label',b.title+' · '+p.name)
      const remove=button(t('Remove','移除'),()=>{
        packs.splice(i,1)
        expanded.delete(p.id)
        render(Math.min(i,packs.length-1))
      },'danger')
      const details=node('details')
      const size=p.files.reduce((n,f)=>n+f.size,0)
      details.append(node('summary','',p.files.length+t(p.files.length===1?' file':' files',' 个文件')+
        ' · '+(size<1048576?Math.ceil(size/1024)+' KiB':(size/1048576).toFixed(1)+' MiB')))
      details.ontoggle=()=>{
        if (!details.isConnected) return
        if (details.open) {
          expanded.add(p.id)
          if (!details.querySelector('.paths')) {
            const paths=node('div','paths')
            for (const file of p.files) paths.append(node('div','',file.path))
            details.append(paths)
          }
        } else expanded.delete(p.id)
      }
      details.open=expanded.has(p.id)
      item.append(group('row',index,info,group('actions',label,up,down,remove)),details)
      list.append(item)
    }
    const paths=node('div','paths')
    for (const [path,ids] of providers) {
      if (ids.length<2) continue
      const winner=ids.at(-1)
      paths.append(node('div','',path+' · '+ids.map(i=>'#'+(i+1)).join(' → ')+' '+packs[winner].name))
    }
    if (paths.childElementCount) warning.append(node('strong','',t(
      'Conflicts · Last mod wins','路径冲突 · 以最后一项为准')),paths)
    if (focus!==undefined) (list.children[focus]?.querySelector('input')??add).focus()
  }

  let busy=false,saving=false
  async function task(commit,fn) {
    if (busy) return
    busy=sheet.inert=submit.disabled=picker.disabled=true
    saving=cancel.disabled=commit
    status.textContent=commit?t('Applying…','正在应用…'):t('Checking files…','正在检查文件…')
    try {
      await fn()
      status.textContent=''
    } catch (e) {
      status.textContent=(commit?t('Could not apply changes. ','应用失败。'):t('Could not import mod. ','导入失败。'))+e.message
    } finally {
      busy=sheet.inert=submit.disabled=picker.disabled=saving=cancel.disabled=false
    }
  }
  function addFiles(files) {
    if (!files?.length) return
    return task(false,async()=>{
      const {pack,blobs:incoming}=await importPack(game,files)
      if (!dialog.open) return
      if (packs.some(p=>p.id===pack.id))
        throw Error(t('Remove the existing mod first. ','请先移除相同 ID 的资源包。')+pack.id)
      for (const [digest,file] of incoming) blobs.set(digest,file)
      packs.push({...pack})
      render(packs.length-1)
    })
  }
  picker.onchange=async()=>{
    await addFiles(picker.files)
    picker.value=''
  }
  dialog.ondragover=e=>{
    e.preventDefault()
    if (!busy) drop.classList.add('over')
  }
  dialog.ondragleave=()=>drop.classList.remove('over')
  dialog.ondrop=e=>{
    e.preventDefault()
    drop.classList.remove('over')
    // The original drag store is protected again once this event returns.
    const transfer=new DataTransfer()
    for (const file of e.dataTransfer.files) transfer.items.add(file)
    addFiles(transfer.files)
  }
  dialog.oncancel=e=>{if (saving) e.preventDefault()}
  dialog.onclose=()=>dialog.remove()
  document.body.append(dialog)
  render()
  dialog.showModal()
  return dialog
}
