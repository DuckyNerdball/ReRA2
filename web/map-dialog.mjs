import {consoleUI} from './console-ui.mjs'
import {importExtensions,listMaps,importMaps,mapAction,customModes} from './maps.mjs'

function button(title,onclick) {
  return Object.assign(document.createElement('button'),{textContent:title,onclick})
}

const mapMessages=new Map([
  ['未知版本','Unknown game version'],
  ['地图数据损坏或不完整','Map data is corrupt or incomplete'],
  ['地图包损坏或缺少多人地图目录','Invalid or unsupported multiplayer map pack'],
  ['地图包超过 64 MiB','Map pack exceeds 64 MiB'],
  ['地图需要尤里的复仇','Open this map in Yuri’s Revenge'],
  ['地图需要心灵终结','Open this map in Mental Omega'],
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

export function mapPreview(map) {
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
  map.starts.forEach(({u,v},i)=>{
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
  })
  return canvas
}

export function mapButton(store,game,language='zh-CN',play,reason,playYuri) {
  const en=language==='en'
  function message(text) {
    if (!en || !text) return text
    return mapMessages.get(text) ?? text.replace(/^已存在 /,'Already imported as ')
      .replace(/^请选择 (.+) 地图$/,'Choose a $1 map')
  }
  const t=(a,b)=>en?a:b
  const id=game==='mental-omega'?'mo':game
  const open=button(t('Custom maps','自制地图'),()=>{
    const {dialog,screen,rail}=consoleUI(t('Custom Maps','自制地图'),language,'maps')
    dialog.classList.add('map-console')
    const extensions=importExtensions(id)
    function node(tag,cls,text='') {
      const el=document.createElement(tag)
      el.className=cls
      el.textContent=text
      return el
    }
    const input=node('input','')
    input.type='file'
    input.multiple=input.hidden=true
    input.accept=extensions.join(',')
    const choose=()=>input.click()
    const area=node('div','map-area')
    const drop=button('',choose)
    drop.className='map-drop'
    const icon=node('span','map-symbol')
    icon.setAttribute('aria-hidden','true')
    drop.append(icon,node('strong','',t('Drop maps here','拖入地图文件')),
      node('span','',t('or click to browse','或点击选择文件')),
      node('small','',extensions.join(' · ').toUpperCase()))
    const list=node('div','map-files'),panel=node('aside','map-preview')
    const readout=node('div','readout'),status=node('output','')
    status.setAttribute('aria-live','polite')
    const instructions=play?t('Select Play to set up a skirmish, or choose this map when hosting a multiplayer game.',
      '点击「游玩」进入遭遇战，也可以在多人游戏建房后选择这张地图。'):reason
    const hint=node('small','',instructions)
    readout.append(status,hint)
    area.append(drop,list,panel)
    screen.append(area,readout,input)
    let selected,rows,busy=false
    const actions=node('div','rail-actions')
    const upload=button(t('Import','导入'),choose)
    const refresh=button(t('Refresh','刷新'),()=>task(()=>render(selected?.path)))
    const remove=button(t('Delete','删除'),()=>task(async()=>{
      if(!selected || !confirm(t('Delete '+selected.path+'?','删除 '+selected.path+'？')))return
      await mapAction(store,id,selected,true)
      await render()
    }))
    const playLabel=t('Play','游玩')
    const launch=button(playLabel,()=>task(async()=>{
      if(selected.requiresYuri){
        const {file}=await mapAction(store,id,selected)
        const [result]=await importMaps(store,'yuri',[new File([file],selected.path)])
        const library=await listMaps(store,'yuri')
        const copy=library.find(row=>row.digest===selected.digest)
        if(!copy)throw Error(result.error||'地图已更改，请刷新')
        if(!dialog.open)return
        playYuri(library,copy)
      }else play(rows,selected)
      dialog.close()
    }))
    launch.className='play-map'
    launch.disabled=true
    if(play || playYuri)actions.append(launch)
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
      launch.disabled=true
      launch.textContent=playLabel
      hint.textContent=instructions
      for(const el of list.children)el.setAttribute('aria-pressed',String(el===line))
      panel.replaceChildren()
      if(row.error)panel.textContent=message(row.error)
      else {
        const info=await mapAction(store,id,row)
        panel.append(mapPreview(info))
        if(info.requiresYuri){
          hint.textContent=t("This map uses a faction unavailable in Mental Omega. Try Yuri’s Revenge.",
            '心灵终结没有这张地图需要的阵营，请用尤里复仇打开。')
          launch.textContent=t('Copy to Yuri','复制到尤里复仇')
          launch.disabled=!playYuri
        }else if(!customModes(game,info).length){
          hint.textContent=t('No supported skirmish mode for this map.','这张地图没有可用的遭遇战模式。')
        }else launch.disabled=!play
        if(row.warning && !play)panel.append(node('small','',message(row.warning)))
      }
    }
    async function render(path) {
      rows=await listMaps(store,id)
      launch.disabled=true
      launch.textContent=playLabel
      hint.textContent=rows.length?instructions:id==='mo'?t('Import a multiplayer map (up to 8 MiB).','请导入多人地图，每张上限 8 MiB。'):
        t('Import multiplayer maps (8 MiB each) or map packs (64 MiB each).','请导入多人地图（每张上限 8 MiB）或地图包（每包上限 64 MiB）。')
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
        status.textContent=results.filter(r=>r.error).map(r=>r.name+' · '+message(r.error)).join('\n')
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
