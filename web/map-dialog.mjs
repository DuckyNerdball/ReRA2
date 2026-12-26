import {listMaps,importMaps,mapAction,checkPlayers} from './maps.mjs'

function button(title,onclick) {
  return Object.assign(document.createElement('button'),{textContent:title,onclick})
}

function showPreview(panel,id,map) {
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
    select.add(new Option('空位',''))
    ;['随机','盟军','苏军','尤里'].slice(0,id==='ra2'?3:4).forEach((title,j)=>
      select.add(new Option(title,sides[j])))
    select.value=i<Math.max(map.min,2)?'random':''
    const label=document.createElement('label')
    label.append('出生点 '+(i+1),select)
    return {label,select}
  })
  const note=document.createElement('p')
  function check() {
    try {
      checkPlayers(id,map,players.map(({select},start)=>({side:select.value,start})).filter(p=>p.side))
      note.textContent='人数与阵营检查通过。请在游戏内设置对局。'
    } catch(e) { note.textContent=e.message }
  }
  for (const p of players) p.select.onchange=check
  panel.replaceChildren(canvas,'出生点与阵营预检',...players.map(p=>p.label),note)
  check()
}

export function mapButton(store) {
  const open=button('自制地图',()=>{
    const dialog=document.createElement('dialog')
    dialog.innerHTML=`
      <h2>遭遇战地图</h2>
      <label>游戏版本<select><option value="ra2">红色警戒 2</option>
        <option value="yuri">尤里的复仇</option></select></label>
      <p>拖入或多选地图。导入后重新启动对应版本，在遭遇战中选择地图。内置地图由游戏列出。</p>
      <input type="file" multiple style="max-width:95%">
      <output style="white-space:pre-line"></output>
      <div></div><aside></aside>`
    const [profile,input,status,list,panel]=dialog.querySelectorAll('select,input,output,div,aside')
    let busy=false
    async function task(fn) {
      if (busy) return
      busy=profile.disabled=input.disabled=list.inert=true
      status.textContent=''
      try { await fn(profile.value) }
      catch (e) { status.textContent=e.message }
      finally { busy=profile.disabled=input.disabled=list.inert=false }
    }
    async function render(id) {
      input.accept=id==='ra2'?'.mpr':'.yrm'
      panel.replaceChildren()
      list.replaceChildren()
      for (const row of await listMaps(store,id)) {
        const line=document.createElement('p')
        line.append(row.path+' · '+(row.error || [row.name,row.theater,row.max+' 人',row.warning].filter(Boolean).join(' · ')))
        if (!row.error) line.append(button('预览',()=>task(async()=>{
          showPreview(panel,id,await mapAction(store,id,row))
          panel.scrollIntoView({block:'nearest'})
        })))
        line.append(button('删除',()=>task(async()=>{
          if (!confirm('删除 '+row.path+'？')) return
          await mapAction(store,id,row,true)
          await render(id)
        })))
        list.append(line)
      }
      if (!list.children.length) list.textContent='尚无 '+input.accept+' 地图'
    }
    function add(files) {
      const batch=Array.from(files)
      return task(async id=>{
        const results=await importMaps(store,id,batch)
        input.value=''
        status.textContent=results.map(r=>r.name+' · '+(r.error||'已导入 '+r.path)).join('\n')
        await render(id)
      })
    }
    input.onchange=()=>add(input.files)
    dialog.ondragover=e=>e.preventDefault()
    dialog.ondrop=e=>{ e.preventDefault(); add(e.dataTransfer.files) }
    profile.onchange=()=>task(render)
    dialog.append(button('刷新',()=>task(render)),button('关闭',()=>dialog.close()))
    dialog.onclose=()=>dialog.remove()
    document.body.append(dialog)
    dialog.showModal()
    task(render)
  })
  open.id='maps'
  return open
}
