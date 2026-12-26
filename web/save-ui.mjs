import {Saves} from './saves.mjs'
import {campaignRequest} from './campaign.mjs'

const saveMessages=new Map([
  ['存档缺少游戏数据','Missing game data'],
  ['存档清单过大','Save manifest is too large'],
  ['存档包大小无效','Invalid save package size'],
  ['存档包校验失败','Save package verification failed'],
  ['存档清单无效','Invalid save manifest'],
  ['存档清单校验失败','Save manifest verification failed'],
  ['存档信息不匹配','Save metadata does not match'],
  ['缺少存档版本标识','Missing save version'],
  ['存档入口不匹配，请切换游戏','Switch to the game that created this save'],
  ['存档引擎版本不匹配','Incompatible engine version'],
  ['请安装匹配版本的 Mod','Install the matching mod version'],
  ['游戏版本或资源不匹配','Game version or resources do not match'],
  ['地图名称无效','Invalid map name'],
  ['无效存档名','Invalid save name'],
  ['存档名不匹配','Save name does not match'],
  ['存在同名地图，无法确定存档依赖','Several maps share this name. Cannot identify the required map.']
])

export function saveUI(card,id,profile,store,start,language='zh-CN') {
  const en=language==='en'
  function errorText(text) {
    if (!en) return text
    return saveMessages.get(text) ?? text.replace(/^缺少存档字段 /,'Missing save field ')
      .replace(/^请先导入匹配的地图 /,'Import the matching map first — ')
  }
  const library=new Saves(store,id,profile)
  function element(tag,text) {
    const el=document.createElement(tag)
    if (text) el.textContent=text
    return el
  }
  const message=element('output')
  function button(text,fn) {
    const el=element('button',text)
    el.onclick=async()=>{
      el.disabled=true
      try { await fn() }
      catch (e) { message.textContent=errorText(e.message) }
      finally { el.disabled=false }
    }
    return el
  }
  const load=save=>start(id,campaignRequest(id,{save}))
  const resume=button(en?'Continue':'继续游戏',async()=>{
    const latest=(await library.list()).find(row=>!row.error)
    if (!latest) throw Error(en?'No saved games available to load':'没有可读取的存档')
    await load(latest.name)
  })
  const manage=button(en?'Saved games':'存档管理',async()=>{
    const dialog=element('dialog'),rows=element('div'),input=element('input')
    dialog.lang=language
    input.type='file'
    input.accept='.r2save'
    input.onchange=async()=>{
      if (!input.files.length) return
      input.disabled=true
      try {
        const name=await library.import(input.files[0])
        message.textContent=en?'Imported '+name+'. Load it to verify your progress.':'已导入 '+name+'，请选择读取以验证游戏进度'
        await refresh()
      } catch (e) { message.textContent=errorText(e.message) }
      finally { input.value=''; input.disabled=false }
    }
    async function refresh() {
      const saves=await library.list()
      rows.replaceChildren()
      if (!saves.length) rows.textContent=en?'No saved games yet':'暂无存档'
      for (const {name,title,mode,saved,release,mod,error} of saves) {
        const row=element('section')
        row.append(element('b',name))
        if (error) row.append(element('p',errorText(error)))
        else {
          row.append(element('p',[mode==='campaign'?(en?'Campaign':'战役'):(en?'Skirmish':'遭遇战'),
            en && title==='未知'?'Unknown':title,new Date(saved).toLocaleString(language),
            release,mod||(en?'Base game':'原版')].join(' · ')))
          row.append(button(en?'Load':'读取',()=>{dialog.close();return load(name)}),button(en?'Export':'导出',async()=>{
            const {file}=await library.read(name)
            const a=element('a')
            a.href=URL.createObjectURL(file)
            a.download=name.slice(0,-4)+'.r2save'
            a.click()
            setTimeout(()=>URL.revokeObjectURL(a.href),30000)
          }))
        }
        rows.append(row)
      }
    }
    const label=element('label',en?'Import':'导入')
    label.append(input)
    dialog.append(element('h2',(en?'Saved games · ':'存档管理 · ')+id),element('p',en?'Clearing site data can erase progress. Export backups regularly.':'清除站点数据可能丢失进度，请定期导出备份。'),
      label,message,rows,button(en?'Close':'关闭',()=>dialog.close()))
    document.body.append(dialog)
    dialog.onclose=()=>{message.textContent='';card.append(message);dialog.remove()}
    dialog.showModal()
    message.textContent=''
    await refresh()
  })
  card.append(resume,manage,message)
}
