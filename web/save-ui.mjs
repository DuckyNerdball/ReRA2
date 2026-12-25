import {Saves} from './saves.mjs'
import {campaignRequest} from './campaign.mjs'

export function saveUI(card,id,profile,store,start) {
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
      catch (e) { message.textContent=e.message }
      finally { el.disabled=false }
    }
    return el
  }
  const load=save=>start(id,campaignRequest(id,{save}))
  const resume=button('继续游戏',async()=>{
    const latest=(await library.list()).find(row=>!row.error)
    if (!latest) throw Error('没有可读取的存档')
    await load(latest.name)
  })
  const manage=button('存档管理',async()=>{
    const dialog=element('dialog'),rows=element('div'),input=element('input')
    input.type='file'
    input.accept='.r2save'
    input.onchange=async()=>{
      if (!input.files.length) return
      input.disabled=true
      try {
        const name=await library.import(input.files[0])
        message.textContent='已导入 '+name+'，请选择读取以验证游戏进度'
        await refresh()
      } catch (e) { message.textContent=e.message }
      finally { input.value=''; input.disabled=false }
    }
    async function refresh() {
      const saves=await library.list()
      rows.replaceChildren()
      if (!saves.length) rows.textContent='暂无存档'
      for (const {name,title,mode,saved,release,mod,error} of saves) {
        const row=element('section')
        row.append(element('b',name))
        if (error) row.append(element('p',error))
        else {
          row.append(element('p',[mode==='campaign'?'战役':'遭遇战',title,new Date(saved).toLocaleString(),
            release,mod||'原版'].join(' · ')))
          row.append(button('读取',()=>{dialog.close();return load(name)}),button('导出',async()=>{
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
    const label=element('label','导入')
    label.append(input)
    dialog.append(element('h2','存档管理 · '+id),element('p','清除站点数据可能丢失进度，请定期导出备份。'),
      label,message,rows,button('关闭',()=>dialog.close()))
    document.body.append(dialog)
    dialog.onclose=()=>{message.textContent='';card.append(message);dialog.remove()}
    dialog.showModal()
    message.textContent=''
    await refresh()
  })
  card.append(resume,manage,message)
}
