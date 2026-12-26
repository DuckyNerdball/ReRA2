import {listMaps,importMaps,mapAction,checkPlayers} from './maps.mjs'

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
  const sides=['random','allies','soviet','yuri']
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
    ;(en?['Random','Allies','Soviets','Yuri']:['随机','盟军','苏军','尤里']).slice(0,id==='ra2'?3:4).forEach((title,j)=>
      select.add(new Option(title,sides[j])))
    select.value=i<Math.max(map.min,2)?'random':''
    const label=document.createElement('label')
    label.append((en?'Start position ':'出生点 ')+(i+1),select)
    return {label,select}
  })
  const note=document.createElement('p')
  function check() {
    try {
      checkPlayers(id,map,players.map(({select},start)=>({side:select.value,start})).filter(p=>p.side))
      note.textContent=en?'Player count and factions are valid. Set up the match in the game.':'人数与阵营检查通过。请在游戏内设置对局。'
    } catch(e) { note.textContent=message(e.message) }
  }
  for (const p of players) p.select.onchange=check
  panel.replaceChildren(canvas,en?'Check positions and factions':'出生点与阵营预检',...players.map(p=>p.label),note)
  check()
}

export function mapButton(store,language='zh-CN') {
  const en=language==='en'
  function message(text) {
    if (!en || !text) return text
    return mapMessages.get(text) ?? text.replace(/^已存在 /,'Already imported as ')
      .replace(/^请选择 (\.mpr|\.yrm) 地图$/,'Choose a $1 map')
  }
  const open=button(en?'Custom maps':'自制地图',()=>{
    const dialog=document.createElement('dialog')
    dialog.lang=language
    const heading=document.createElement('h2'),label=document.createElement('label')
    const profile=document.createElement('select'),intro=document.createElement('p')
    const input=document.createElement('input'),status=document.createElement('output')
    const list=document.createElement('div'),panel=document.createElement('aside')
    heading.textContent=en?'Skirmish maps':'遭遇战地图'
    profile.add(new Option(en?'Red Alert 2':'红色警戒 2','ra2'))
    profile.add(new Option(en?"Yuri's Revenge":'尤里的复仇','yuri'))
    label.append(en?'Game':'游戏版本',profile)
    intro.textContent=en?
      'Drop maps here or choose multiple files. Restart the selected game to find them alongside built-in maps in Skirmish.':
      '拖入或多选地图。导入后重新启动对应版本，在遭遇战中选择地图。内置地图由游戏列出。'
    input.type='file'
    input.multiple=true
    input.style.maxWidth='95%'
    input.setAttribute('aria-label',en?'Import maps':'导入地图')
    status.style.whiteSpace='pre-line'
    dialog.append(heading,label,intro,input,status,list,panel)
    let busy=false
    async function task(fn) {
      if (busy) return
      busy=profile.disabled=input.disabled=list.inert=true
      status.textContent=''
      try { await fn(profile.value) }
      catch (e) { status.textContent=message(e.message) }
      finally { busy=profile.disabled=input.disabled=list.inert=false }
    }
    async function render(id) {
      input.accept=id==='ra2'?'.mpr':'.yrm'
      panel.replaceChildren()
      list.replaceChildren()
      for (const row of await listMaps(store,id)) {
        const line=document.createElement('p')
        line.append(row.path+' · '+(message(row.error) || [row.name,row.theater,row.max+(en?' players':' 人'),message(row.warning)].filter(Boolean).join(' · ')))
        if (!row.error) line.append(button(en?'Preview':'预览',()=>task(async()=>{
          showPreview(panel,id,await mapAction(store,id,row),en,message)
          panel.scrollIntoView({block:'nearest'})
        })))
        line.append(button(en?'Delete':'删除',()=>task(async()=>{
          if (!confirm(en?'Delete '+row.path+'?':'删除 '+row.path+'？')) return
          await mapAction(store,id,row,true)
          await render(id)
        })))
        list.append(line)
      }
      if (!list.children.length) list.textContent=en?'No '+input.accept+' maps yet':'尚无 '+input.accept+' 地图'
    }
    function add(files) {
      const batch=Array.from(files)
      return task(async id=>{
        const results=await importMaps(store,id,batch)
        input.value=''
        status.textContent=results.map(r=>r.name+' · '+(message(r.error)||(en?'Imported as ':'已导入 ')+r.path)).join('\n')
        await render(id)
      })
    }
    input.onchange=()=>add(input.files)
    dialog.ondragover=e=>e.preventDefault()
    dialog.ondrop=e=>{ e.preventDefault(); add(e.dataTransfer.files) }
    profile.onchange=()=>task(render)
    dialog.append(button(en?'Refresh':'刷新',()=>task(render)),button(en?'Close':'关闭',()=>dialog.close()))
    dialog.onclose=()=>dialog.remove()
    document.body.append(dialog)
    dialog.showModal()
    task(render)
  })
  open.id='maps'
  return open
}
