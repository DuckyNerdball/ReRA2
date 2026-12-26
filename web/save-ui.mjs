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
    const t=(a,b)=>en?a:b
    const dialog=element('dialog'),screen=element('div'),rail=element('aside')
    const heading=t('Load Mission','读取任务')
    dialog.className='save-console'
    dialog.lang=language
    dialog.setAttribute('aria-label',heading)
    screen.className='console-screen'
    rail.className='console-rail'
    const background=document.querySelector('#settings .contours').cloneNode(true)
    background.querySelector('filter').id='save-terrain'
    background.querySelector('rect').setAttribute('filter','url(#save-terrain)')
    const instrument=document.querySelector('#settings .instrument').cloneNode(true)
    const title=instrument.querySelector('h2')
    title.removeAttribute('id')
    title.textContent=heading
    const panel=element('div'),rows=element('div'),detail=element('div')
    panel.className='save-panel'
    rows.className='save-list'
    rows.setAttribute('role','listbox')
    rows.setAttribute('aria-label',t('Saved games','存档列表'))
    detail.className='save-detail'
    const hint=element('div'),feedback=element('output')
    hint.className='readout'
    feedback.setAttribute('role','alert')
    hint.append(feedback,element('small',t('Clearing site data erases local saves. Export backups regularly.','清除网站数据会删除本地存档，请定期导出备份。')))
    const input=element('input')
    input.type='file'
    input.hidden=true
    input.accept='.r2save'
    let selected,busy=false
    const loadButton=element('button',t('Load','读取'))
    const exportButton=element('button',t('Export','导出'))
    const importButton=element('button',t('Import','导入'))
    const back=element('button',t('Back','返回'))
    const actions=element('div'),plate=element('div')
    actions.className='rail-actions'
    plate.className='plating'
    actions.append(loadButton,importButton,exportButton)
    rail.append(instrument,actions,plate,back)
    panel.append(rows,detail)
    screen.append(background,panel,hint,input)
    dialog.append(screen,rail)
    const side=en?{all:'Allied',sov:'Soviet',trn:'Training'}:{all:'盟军',sov:'苏军',trn:'训练'}
    function caption(save) {
      const name=save.title && save.title!=='未知'?save.title.replace(/^\[|\]$/g,'').replace(/^Operation:\s*/i,''):save.name
      const code=save.mission?.slice(0,5)
      return code && side[code.slice(0,3)] ? side[code.slice(0,3)]+' '+code.slice(3)+'  –  '+name : name
    }
    function update() {
      loadButton.disabled=exportButton.disabled=busy || !selected || !!selected.error
      input.disabled=importButton.disabled=busy
    }
    function select(row,save,focus) {
      const prev=rows.querySelector('[aria-selected=true]')
      if(prev){prev.setAttribute('aria-selected','false');prev.tabIndex=-1}
      selected=save
      row.setAttribute('aria-selected','true')
      row.tabIndex=0
      detail.textContent=save.error?errorText(save.error):[
        id==='ra2'?'RA2':'YR',save.mode==='campaign'?t('Campaign','战役'):t('Skirmish','遭遇战'),
        save.name,save.release,save.mod||t('Base game','原版')].join('  ·  ')
      feedback.textContent=''
      update()
      if(focus)row.focus()
      row.scrollIntoView({block:'nearest'})
    }
    async function refresh(preferred) {
      const saves=await library.list()
      if(!dialog.open)return
      rows.replaceChildren()
      selected=undefined
      if(!saves.length) {
        rows.append(element('p',t('No saved games yet','暂无存档')))
        detail.textContent=t('Import a .r2save backup or save during a mission.','可导入 .r2save 备份，或在任务中保存游戏。')
        return
      }
      const current=saves.find(s=>s.name===preferred)??saves.find(s=>!s.error)??saves[0]
      for(const save of saves) {
        const row=element('section')
        row.tabIndex=-1
        row.setAttribute('role','option')
        row.setAttribute('aria-selected','false')
        const name=caption(save)
        row.title=name+' · '+save.name
        const date=save.error?t('Unavailable','不可用'):new Date(save.saved).toLocaleString(en?'en-GB':'zh-CN',{
          day:'2-digit',month:'2-digit',year:'numeric',hour:'2-digit',minute:'2-digit',second:'2-digit',hour12:false
        })
        row.append(element('span',name),element('time',date))
        row.onclick=()=>select(row,save,true)
        row.ondblclick=()=>loadButton.click()
        row.onkeydown=e=>{
          const target={ArrowDown:row.nextElementSibling,ArrowUp:row.previousElementSibling,
            Home:rows.firstElementChild,End:rows.lastElementChild}
          if(e.key==='Enter'){e.preventDefault();loadButton.click()}
          else if(Object.hasOwn(target,e.key)){e.preventDefault();target[e.key]?.click()}
        }
        rows.append(row)
      }
      select(rows.children[saves.indexOf(current)],current,true)
    }
    async function task(fn) {
      if(busy)return
      busy=true
      feedback.textContent=''
      update()
      try {await fn()}
      catch(e){feedback.textContent=errorText(e.message)}
      finally {busy=false;update()}
    }
    loadButton.onclick=()=>{
      const name=selected.name
      dialog.close()
      return load(name)
    }
    exportButton.onclick=()=>task(async()=>{
      const name=selected.name
      const {file}=await library.read(name)
      const a=element('a')
      a.href=URL.createObjectURL(file)
      a.download=name.slice(0,-4)+'.r2save'
      a.click()
      setTimeout(()=>URL.revokeObjectURL(a.href),30000)
    })
    importButton.onclick=()=>input.click()
    input.onchange=()=>task(async()=>{
      const file=input.files[0]
      input.value=''
      if(!file)return
      const name=await library.import(file)
      await refresh(name)
      feedback.textContent=t('Imported ','已导入 ')+name
    })
    back.onclick=()=>dialog.close()
    dialog.onclose=()=>dialog.remove()
    document.body.append(dialog)
    message.textContent=''
    update()
    dialog.showModal()
    await task(()=>refresh())
  })
  card.append(resume,manage,message)
}
