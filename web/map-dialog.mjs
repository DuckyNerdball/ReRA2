import {consoleUI} from './console-ui.mjs'
import {extension,listMaps,importMaps,mapAction,checkPlayers} from './maps.mjs'

function button(title,onclick) {
  return Object.assign(document.createElement('button'),{textContent:title,onclick})
}

const mapMessages=new Map([
  ['未知版本','Unknown game version'],
  ['地图数据损坏或不完整','Map data is corrupt or incomplete'],
  ['需要多人遭遇战地图','Choose a multiplayer skirmish map'],
  ['该版本不支持此地形','This game does not support this terrain'],
  ['出生点缺号、重叠或越界','Start positions are missing, overlapping or out of bounds'],
  ['地图人数设置冲突','Conflicting player limits'],
  ['人数与出生点不符','Player count does not match start positions'],
  ['人数超限','Player count is outside the allowed range'],
  ['阵营不兼容','Incompatible faction'],
  ['出生点无效','Invalid start position'],
  ['地图为空或超过 8 MiB','Map is empty or exceeds 8 MiB'],
  ['无效地图路径','Invalid map path'],
  ['地图已更改，请刷新','Map changed. Refresh the list.'],
  ['缺少 Digest 段，游戏可能无法列出此地图','Missing Digest section. The game may omit this map.'],
  ['缺少 Digest 段，游戏中可能显示为 No Name','Missing Digest section. The game may list this map as No Name.']
])

function showPreview(panel,id,map,en,message) {
  const canvas=document.createElement('canvas')
  canvas.width=360
  canvas.height=Math.min(360,Math.max(100,Math.round(360*map.h/map.w)))
  canvas.style.maxWidth='100%'
  const ctx=canvas.getContext('2d')
  if (map.preview) {
    const {width,height,rgb}=map.preview
    const source=document.createElement('canvas')
    source.width=width
    source.height=height
    const dc=source.getContext('2d'),image=dc.createImageData(width,height)
    for (let i=0,j=0;i<rgb.length;i+=3,j+=4) {
      image.data.set(rgb.subarray(i,i+3),j)
      image.data[j+3]=255
    }
    dc.putImageData(image,0,0)
    ctx.drawImage(source,0,0,canvas.width,canvas.height)
  }
  const sides=['random','allies','soviet',...(id==='mo'?['epsilon','foehn']:id==='yuri'?['yuri']:[])]
  const labels=en?{random:'Random',allies:'Allies',soviet:'Soviets',yuri:'Yuri',epsilon:'Epsilon',foehn:'Foehn'}:
    {random:'随机',allies:'盟军',soviet:'苏军',yuri:'尤里',epsilon:'厄普西隆',foehn:'焚风'}
  const players=map.starts.map(({u,v},i)=>{
    const x=Math.max(10,Math.min(canvas.width-10,(u+.5)*canvas.width/(2*map.w)))
    const y=Math.max(10,Math.min(canvas.height-10,(v+.5)*canvas.height/(2*map.h)))
    ctx.fillStyle='#efc182'
    ctx.beginPath()
    ctx.arc(x,y,10,0,Math.PI*2)
    ctx.fill()
    ctx.fillStyle='#101818'
    ctx.font='bold 14px system-ui'
    ctx.textAlign='center'
    ctx.fillText(i+1,x,y+5)
    const select=document.createElement('select')
    select.add(new Option(en?'Empty':'空位',''))
    for(const side of sides)select.add(new Option(labels[side],side))
    select.value=i<Math.max(map.min,2)?'random':''
    const label=document.createElement('label')
    label.append((en?'Start position ':'出生点 ')+(i+1),select)
    return {label,select}
  })
  const note=document.createElement('p')
  function check() {
    try {
      checkPlayers(id,map,players.map(({select},start)=>({side:select.value,start})).filter(p=>p.side))
      note.textContent=en?'Player count and factions are valid.':'人数与阵营检查通过。'
    } catch(e) { note.textContent=message(e.message) }
  }
  for (const p of players) p.select.onchange=check
  panel.replaceChildren(canvas,en?'Check positions and factions':'出生点与阵营预检',...players.map(p=>p.label),note)
  check()
}

export function mapButton(store,game,language='zh-CN') {
  const en=language==='en'
  function message(text) {
    if (!en || !text) return text
    return mapMessages.get(text) ?? text.replace(/^已存在 /,'Already imported as ')
      .replace(/^请选择 (\.mpr|\.yrm|\.map) 地图$/,'Choose a $1 map')
  }
  const t=(a,b)=>en?a:b
  const id=game==='mental-omega'?'mo':game
  const open=button(t('Custom maps','自制地图'),()=>{
    const {dialog,screen,rail}=consoleUI(t('Custom Maps','自制地图'),language,'maps')
    dialog.classList.add('map-console')
    const ext=extension(id)
    function node(tag,cls,text='') {
      const el=document.createElement(tag)
      el.className=cls
      el.textContent=text
      return el
    }
    const input=node('input','')
    input.type='file'
    input.multiple=input.hidden=true
    input.accept=ext
    const choose=()=>input.click()
    const area=node('div','map-area')
    const drop=button('',choose)
    drop.className='map-drop'
    const icon=node('span','map-symbol')
    icon.setAttribute('aria-hidden','true')
    drop.append(icon,node('strong','',t('Drop maps here','拖入地图文件')),
      node('span','',t('or click to browse','或点击选择文件')),
      node('small','',ext.toUpperCase()+'   /   '+t('8 MiB per map','每张上限 8 MiB')))
    const list=node('div','map-files'),panel=node('aside','map-preview')
    const readout=node('div','readout'),status=node('output','')
    status.setAttribute('aria-live','polite')
    readout.append(status,node('small','',id==='mo'?
      t('Local library only. Mental Omega matches require Ares.','仅保存到本地图库。心灵终结对局需要 Ares。'):
      t('Select a map to inspect the terrain and starting positions.','选择地图查看地形和出生位置。')))
    area.append(drop,list,panel)
    screen.append(area,readout,input)
    let selected,busy=false
    const actions=node('div','rail-actions')
    const upload=button(t('Import','导入'),choose)
    const refresh=button(t('Refresh','刷新'),()=>task(()=>render(selected?.path)))
    const remove=button(t('Delete','删除'),()=>task(async()=>{
      if(!selected || !confirm(t('Delete '+selected.path+'?','删除 '+selected.path+'？')))return
      await mapAction(store,id,selected,true)
      await render()
    }))
    actions.append(upload,refresh,remove)
    rail.append(actions,node('div','plating'),button(t('Back','返回'),()=>dialog.close()))
    async function task(fn) {
      if(busy)return
      busy=input.disabled=area.inert=actions.inert=true
      status.textContent=''
      try {await fn()}
      catch(e){status.textContent=message(e.message)}
      finally {
        busy=input.disabled=area.inert=actions.inert=false
        remove.disabled=!selected
      }
    }
    async function select(row,line) {
      selected=row
      for(const el of list.children)el.setAttribute('aria-pressed',String(el===line))
      panel.replaceChildren()
      if(row.error)panel.textContent=message(row.error)
      else {
        showPreview(panel,id,await mapAction(store,id,row),en,message)
        if(row.warning)panel.append(node('small','',message(row.warning)))
      }
    }
    async function render(path) {
      const rows=await listMaps(store,id)
      selected=undefined
      panel.replaceChildren()
      list.replaceChildren()
      area.classList.toggle('empty',!rows.length)
      list.hidden=panel.hidden=!rows.length
      for(const row of rows) {
        const line=button('',()=>task(()=>select(row,line)))
        line.title=row.path
        line.append(node('strong','',row.name||row.path),node('small','',row.error?row.path:
          [row.path,row.theater,row.max+t(' players',' 人')].join(' · ')))
        list.append(line)
      }
      if(rows.length) {
        const n=Math.max(0,rows.findIndex(row=>row.path===path))
        await select(rows[n],list.children[n])
        list.children[n].scrollIntoView({block:'nearest'})
      }
    }
    function add(files) {
      const batch=Array.from(files)
      if(!batch.length)return
      input.value=''
      return task(async()=>{
        const results=await importMaps(store,id,batch)
        await render(results.find(r=>r.path)?.path??selected?.path)
        status.textContent=results.map(r=>r.name+' · '+(message(r.error)||t('Imported as ','已导入 ')+r.path)).join('\n')
      })
    }
    input.onchange=()=>add(input.files)
    dialog.ondragover=e=>{e.preventDefault();drop.classList.add('over')}
    dialog.ondragleave=e=>{if(!dialog.contains(e.relatedTarget))drop.classList.remove('over')}
    dialog.ondrop=e=>{e.preventDefault();drop.classList.remove('over');add(e.dataTransfer.files)}
    dialog.onclose=()=>dialog.remove()
    document.body.append(dialog)
    dialog.showModal()
    task(()=>render())
  })
  open.id=game==='ra2'?'maps':'maps-'+game
  return open
}
