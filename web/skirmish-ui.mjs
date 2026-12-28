import {generate} from './random-map.mjs'
import {maps,modes} from './battle-maps.mjs'
import {skirmishRequest} from './skirmish.mjs'
import {listMaps as localMaps,mapAction,customModes} from './maps.mjs'
import {mapPreview} from './map-dialog.mjs'

export function openSkirmish(game,language,speed,start,omega,reason,local,library) {
  const t=(en,zh)=>language==='en'?en:zh
  function el(tag,caption='',cls='') {
    const node=document.createElement(tag)
    node.textContent=caption
    node.className=cls
    return node
  }
  const dialog=el('dialog','','match')
  dialog.dataset.game=game
  dialog.setAttribute('aria-label',t('Skirmish','遭遇战'))
  const mo=game==='mental-omega',yr=game==='yuri'||mo
  const close=el('button',t('Back','返回'),'back')
  const body=el('div','','match-body')
  const roster=el('div','','roster'), rules=el('div','','rules')
  function select(name,values,value) {
    const field=el('select')
    field.setAttribute('aria-label',name)
    for(const [id,label] of values) field.add(new Option(label,id))
    field.value=String(value)
    return field
  }
  function line(parent,name,field) {
    const label=el('label',name)
    label.append(field)
    parent.append(label)
    return field
  }
  const catalog=mo?omega.maps.map((m,id)=>({id,name:m.name,tags:m.modes,capacity:Number(m.players)})):
    maps[game].slice().sort((a,b)=>a.capacity-b.capacity || a.name.localeCompare(b.name,'en'))
  const defaultMap=yr?23:1
  const modeLabel=t('Game type','游戏类型')
  const types=mo?[...new Set(catalog.flatMap(m=>m.tags))].filter(tag=>!start || (tag!=='No Rush' && !tag.startsWith('Co-Op ')))
    .sort((a,b)=>Number(b==='Standard')-Number(a==='Standard'))
    .map(tag=>[tag,tag,tag==='Standard'?'标准模式':tag,tag]):modes.filter(m=>yr || m[0]!==9)
  const mode=select(modeLabel,types.map(([id,en,zh])=>[id,t(en,zh)]),mo?'Standard':1)
  const mapLabel=t('Battle map','作战地图')
  const map=select(mapLabel,[])
  map.size=14
  map.className="map-list"
  const faction=mo?t(['United States','Euro Alliance','Pacific Front','Russia','Confederation','China','PsiCorps','Scorpion Cell','Epsilon HQ','Haihead','Coronia','Last Bastion'],
    ['美国','欧洲联盟','太平洋阵线','苏俄','拉丁同盟','中国','心灵军团','天蝎组织','厄普西隆总部','海翼','科洛尼亚','最后堡垒']):
    t(['America','Korea','France','Germany','Great Britain','Libya','Iraq','Cuba','Russia','Yuri'],
    ['美国','韩国','法国','德国','英国','利比亚','伊拉克','古巴','苏联','尤里']).slice(0,yr?10:9)
  const flags=mo?['🇺🇸','🇪🇺','🌊','🇷🇺','★','🇨🇳','Ψ','♏','Ψ','◈','◈','◈']:['🇺🇸','🇰🇷','🇫🇷','🇩🇪','🇬🇧','🇱🇾','🇮🇶','🇨🇺','🇷🇺','Ψ']
  const palette=mo?['#00a8a8','#ef170a','#00ffff','#20ee11','#b45be5','#ffd800','#0096ff','#ff8400']:
    ['#f6cf48','#ff271a','#287ded','#31d955','#ff9535','#60e0e8','#bd78eb','#f595b8']
  const names=mo?t(['Teal','Red','Aqua','Lime','Purple','Yellow','Blue','Orange'],['蓝绿','红','水蓝','亮绿','紫','黄','蓝','橙']):
    t(['Gold','Red','Blue','Green','Orange','Cyan','Purple','Pink'],['金','红','蓝','绿','橙','青','紫','粉'])
  const random=t('Random','随机')
  const ai=[[2,t('Easy Enemy','简单电脑')],[1,t('Medium Enemy','普通电脑')],[0,t('Brutal Enemy','冷酷电脑')],[-1,t('None','无')]]
  const sidebar=el('aside','','rack')
  const preview=el('div','','terrain'),caption=el('strong')
  const large=el('div','','terrain large')
  const screen=el('div','','map-screen')
  const directory=el('div','','directory')
  const image=el('img')
  const create=el('button',t('Random Map','随机地图'),'random-map')
  const customize=el('button',t('Customize Battle','自定义作战'),'customize')
  const title=el('h2',t('Skirmish Game','遭遇战'))
  const plate=el('div','','plate'),type=el('strong'),mapName=el('span')
  plate.append(type,mapName)
  const filter=el('input','','map-search')
  filter.type='search'
  filter.placeholder=t('Find map…','搜索地图…')
  filter.setAttribute('aria-label',filter.placeholder)
  line(directory,modeLabel,mode)
  directory.append(filter,map)
  const detail=el('div','','map-detail')
  detail.append(large,caption)
  screen.append(directory,detail)
  const summary=el('div','','readline')
  summary.setAttribute('aria-live','polite')
  const columns=el('div','','player columns')
  for(const caption of [t('Players','玩家'),'',t('Side','国家'),t('Color','颜色'),...(yr?[t('Start','出生点'),t('Team','队伍')]:[])])
    columns.append(el('span',caption))
  roster.append(columns)
  const teamNames=[[-1,'—'],[0,'A'],[1,'B'],[2,'C'],[3,'D']]
  const libraryId=mo?'mo':game
  let generated,capacity,minimum,selectedMap=mo?undefined:String(defaultMap)
  function appendCustom(rows){
    for(const row of rows){
      const allowed=customModes(game,row)
      if(!allowed.length)continue
      // Keep local entries distinct from native indices and -1 (generated).
      const id=-2-catalog.length
      catalog.push({id,name:t('[Custom] ','[自制] ')+(row.name||row.path),allowed,capacity:row.max,
        min:Math.max(2,row.min),custom:{path:row.path,digest:row.digest}})
      if(row===library.selected){
        selectedMap=String(id)
        mode.value=String(allowed[0])
      }
    }
  }
  if(library?.rows)appendCustom(library.rows)
  const challenge=()=>mo && mode.value.startsWith('Challenge ')
  const tournament=()=>mode.value==='Tournament 2v2'
  const teamsAllowed=()=>yr && !['2','Free for All','Tournament 1v1'].includes(mode.value)
  function recount(){
    const active=slots.filter(slot=>slot.active)
    const friends=active.filter((p,i)=>i && p.team.value!=='-1' && p.team.value===active[0].team.value).length
    summary.textContent=reason || (challenge()?t('Scripted opponents','脚本指定敌军'):t('Players','玩家')+'   '+active.length+' / '+capacity)
    launch.disabled=!start || (!challenge() && friends===active.length-1) || (tournament() && (active.length!==4 || friends!==1))
    summary.classList.toggle('invalid',launch.disabled)
    if(start && launch.disabled) summary.textContent=tournament()?t('Two teams of two required','需要两队，每队两人'):t('Add an enemy','请至少保留一个敌人')
    if(minimum && active.length<minimum){
      launch.disabled=true
      summary.classList.add('invalid')
      summary.textContent=t('Minimum players: ','最少玩家数 ')+minimum
    }
  }
  const slots=Array.from({length:8},(_,i)=>{
    const row=el('div','','player')
    const side=select(t('Country','国家')+' '+(i+1),[[-1,random],...faction.entries()],i?(mo&&i===1?3:-1):0)
    const color=select(t('Color','颜色')+' '+(i+1),[...names.entries()],[2,1,0,3,4,5,6,7][i])
    const level=i?select(t('AI','电脑')+' '+i,ai,1):el('strong',t('[New Player]','[新玩家]'),'human')
    const flag=el('span','','flag')
    flag.setAttribute('aria-hidden','true')
    side.onchange=()=>{flag.textContent=flags[side.value]??'???'}
    side.onchange()
    color.className='paint'
    for(const option of color.options)option.style.setProperty('--tint',palette[option.value])
    function paint() {
      color.style.setProperty('--tint',palette[color.value])
      color.title=names[color.value]
    }
    paint()
    color.onchange=()=>{
      const other=slots.find(slot=>slot.color!==color && slot.last===color.value)
      if(other) {
        other.last=other.color.value=slots[i].last
        other.paint()
      }
      slots[i].last=color.value
      paint()
    }
    const team=select(t('Team','队伍')+' '+(i+1),teamNames,-1)
    const position=select(t('Start','出生点')+' '+(i+1),[[-1,'?']],-1)
    team.onchange=recount
    position.onchange=()=>{
      for(const slot of slots) if(slot.position!==position && slot.position.value===position.value)
        slot.position.value='-1'
    }
    if(i)level.onchange=()=>{
      slots[i].chosen=level.value
      activate(slots[i],level.value!=='-1')
      recount()
    }
    row.append(level,flag,side,color)
    if(yr)row.append(el('span',t('Start / Team','出生点 / 队伍'),'slot-label'),position,team)
    roster.append(row)
    return {row,level,side,color,team,position,paint,last:color.value,chosen:i<2?'1':'-1'}
  })
  function activate(slot,on) {
    slot.active=on
    slot.row.classList.toggle('empty',!on)
    if(slot.level.tagName==='SELECT'){
      if(!on)slot.level.value='-1'
      else if(slot.level.value==='-1')slot.level.value='1'
    }
    slot.side.disabled=slot.color.disabled=slot.position.disabled=!on
    slot.team.disabled=!on || !teamsAllowed() || tournament() || challenge()
    slot.position.disabled=!on || challenge() || ['Land Grab','Tournament 1v1'].includes(mode.value)
    if(slot.position.disabled)slot.position.value='-1'
    if(slot.level.tagName==='SELECT')slot.level.querySelector('[value="-1"]').disabled=tournament()
    if(!on)slot.team.value=slot.position.value='-1'
  }
  function refresh(){
    selectedMap=map.value
    const item=catalog.find(m=>m.id===Number(selectedMap))
    capacity=generated?.players??item.capacity
    minimum=item?.min
    caption.textContent=generated?'Frontier '+generated.seed:item.name
    type.textContent=mode.selectedOptions[0].text
    mapName.textContent=caption.textContent
    preview.replaceChildren()
    large.replaceChildren()
    function show(node){
      preview.replaceChildren(node)
      const copy=node.cloneNode(true)
      if(copy.tagName==='CANVAS')copy.getContext('2d').drawImage(node,0,0)
      large.replaceChildren(copy)
    }
    previewRequest?.abort()
    const {signal}=previewRequest=new AbortController()
    const unavailable=()=>{if(!signal.aborted)show(el('span',t('No preview','暂无预览')))}
    if(generated)show(draw(generated))
    else if(item.custom){
      mapAction(library.store,libraryId,item.custom).then(info=>{if(!signal.aborted)show(mapPreview(info))},unavailable)
    }
    else if(mo) {
      if(start)omegaPreview(item,signal,local).then(node=>{if(!signal.aborted)show(node)},unavailable)
      else unavailable()
    } else {
      image.alt=item.name
      image.onerror=unavailable
      image.src='./map-previews/'+game+'/'+item.id+'.png'
      show(image)
    }
    // Map filtering can temporarily select a smaller map. Keep the user's
    // slot choices and only submit the players that fit the selected map.
    slots.forEach((slot,i)=>{
      const {row,position,team,level}=slot
      const previous=Number(position.value)
      position.replaceChildren(new Option('?','-1'))
      for(let j=0;j<capacity;j++)position.add(new Option(String(j+1),j))
      if(previous>=0 && previous<capacity)position.value=String(previous)
      row.hidden=i>=capacity || (challenge() && i>0)
      const active=!row.hidden && (tournament() || slot.chosen!=='-1')
      if(i)level.value=slot.chosen
      const saved=slot.savedTeam??team.value
      activate(slot,active)
      if(tournament() || !teamsAllowed() || challenge() || row.hidden){
        slot.savedTeam=saved
        team.value=tournament() && active?(i<2?'0':'1'):'-1'
      }else{
        delete slot.savedTeam
        team.value=active?saved:'-1'
        if(active && mode.value==='9' && team.value==='-1')team.value=i?'1':'0'
      }
    })
    recount()
  }
  let previewRequest
  map.onchange=()=>{
    if(map.selectedIndex<0)return
    if(map.value!=='-1')generated=undefined
    refresh()
  }
  function listMaps(){
    const tag=types.find(m=>String(m[0])===mode.value)[3]
    const previous=selectedMap
    const term=filter.value.toLowerCase().trim()
    const items=catalog.filter(m=>(m.custom?m.allowed.includes(mo?mode.value:Number(mode.value)):m.tags.includes(tag))&&
      (m.name.toLowerCase().includes(term)||m.custom?.path.includes(term)))
    map.replaceChildren(...items.map(m=>new Option(m.name,m.id)))
    if(generated)map.add(new Option('Frontier '+generated.seed,-1))
    map.value=[...map.options].some(o=>o.value===previous)?previous:map.options[0]?.value
    if(map.selectedIndex<0)summary.textContent=t('No matching maps','未找到匹配的地图')
    else if(previous!==map.value || !capacity)map.onchange()
    else recount()
  }
  filter.oninput=listMaps
  mode.onchange=()=>{
    generated=undefined
    filter.value=''
    capacity=0
    listMaps()
  }
  function numbers(name,min,max,step,value){
    const slider=el('input')
    slider.type='range'
    slider.min=min
    slider.max=max
    slider.step=step
    slider.value=value
    slider.setAttribute('aria-label',name)
    const output=el('output')
    slider.oninput=()=>output.value=slider.value
    slider.oninput()
    line(rules,name,slider).parentElement.append(output)
    return slider
  }
  const credits=numbers(t('Credits','初始资金'),5000,mo?50000:10000,500,10000)
  const units=numbers(t('Unit Count','初始部队'),0,mo?50:10,1,mo?5:10)
  const pace=numbers(t('Game speed','游戏速度'),0,6,1,speed)
  function check(name,checked) {
    const input=el('input')
    input.type='checkbox'
    input.checked=checked
    return line(rules,name,input)
  }
  const short=check(t('Short game','快速游戏'),true)
  const repack=check(t('MCV repacks','基地重新部署'),true)
  const crates=check(t('Crates Appear','随机宝箱'),!mo)
  const weapons=check(t('Superweapons','超级武器'),false)
  rules.prepend(pace.parentElement)
  const launch=el('button',t('Start Game','开始游戏'),'start-battle')
  launch.onclick=event=>{
    const players=slots.filter(s=>s.active).map(({side,color,level,position,team})=>({
      country:side.value==='-1'?Math.floor(Math.random()*faction.length):Number(side.value),
      color:Number(color.value),ai:Number(level.value??1),position:Number(position.value),team:Number(team.value)
    }))
    const settings={map:generated?defaultMap:Number(map.value),mode:mo?mode.value:Number(mode.value),
      random:generated,credits:Number(credits.value),units:Number(units.value),speed:Number(pace.value),
      players,shortGame:short.checked,crates:crates.checked,redeploy:repack.checked,superWeapons:weapons.checked}
    const item=catalog.find(m=>m.id===settings.map)
    const request=mo||item.custom?{...settings,kind:'skirmish',game,name:item.name}:skirmishRequest(game,settings)
    if(item.custom){
      request.custom=item.custom
      delete request.map
    }
    dialog.close()
    // Keep the actual roster, map, generated terrain and rules for the return trip.
    start(game,request,{capture:event.isTrusted && event.pointerType==='mouse',restore(){
      document.body.append(dialog)
      dialog.showModal()
      if(mo && !preview.firstChild)refresh()
      launch.focus()
    }})
  }
  function draw(settings){
    const {rgb,w,starts}=generate(settings)
    const canvas=el('canvas')
    canvas.width=2*w;canvas.height=w
    const ctx=canvas.getContext('2d'),pixels=ctx.createImageData(2*w,w)
    for(let k=0;k<rgb.length;k+=3)pixels.data.set([rgb[k],rgb[k+1],rgb[k+2],255],k/3*4)
    ctx.putImageData(pixels,0,0)
    ctx.textAlign='center'
    ctx.font='bold '+Math.round(w*.105)+'px sans-serif'
    starts.forEach(([x,y],i)=>{
      ctx.fillStyle='#851c1b';ctx.beginPath();ctx.arc(x,y,w*.07,0,Math.PI*2);ctx.fill()
      ctx.fillStyle='white';ctx.fillText(i+1,x,y+w*.037)
    })
    return canvas
  }
  create.onclick=()=>{
    const editor=el('dialog','','generator')
    editor.append(el('h2',t('Random Map','随机地图')))
    editor.append(el('small',t('Creates a Battle map for this match.','为本局生成一张作战模式地图。')))
    const output=el('div','','terrain'),fields={}
    editor.append(output)
    function field(key,label,values,initial) {
      fields[key]=line(editor,label,select(label,values,generated?.[key]??initial))
      fields[key].onchange=render
    }
    function render(){
      const data=Object.fromEntries(Object.entries(fields).map(([k,input])=>[k,k==='climate'?input.value:Number(input.value)]))
      data.seed=seed
      output.replaceChildren(draw(data))
      return data
    }
    const roll=()=>crypto.getRandomValues(new Uint32Array(1))[0]
    let seed=generated?.seed??roll()
    field('terrain',t('Terrain','地形'),[[0,t('Plains','平原')],[1,t('Forest','森林')],[2,t('Woodland','疏林')]],2)
    field('light',t('Time of day','时间'),[[1,t('Afternoon','午后')],[.85,t('Dawn','清晨')],[.65,t('Dusk','黄昏')]],1)
    field('climate',t('Climate','气候'),[['TEMPERATE',t('Temperate','温带')],['SNOW',t('Snow','雪地')]],'TEMPERATE')
    field('size',t('Map size','地图大小'),[[68,t('Small','小')],[88,t('Medium','中')],[112,t('Large','大')]],88)
    field('ore',t('Resources','资源'),[[3,t('Sparse','少')],[5,t('Moderate','中')],[7,t('Rich','多')]],5)
    field('players',t('Players','玩家人数'),Array.from({length:7},(_,i)=>[i+2,i+2]),capacity)
    const again=el('button',t('Generate Map','生成地图')),cancel=el('button',t('Cancel','取消'))
    const use=el('button',t('Use Map','使用地图'),'start-battle')
    again.onclick=()=>{seed=roll();render()}
    cancel.onclick=()=>editor.close()
    use.onclick=()=>{
      const value=render()
      mode.value='1'
      mode.onchange()
      generated=value
      map.add(new Option('Frontier '+seed,-1))
      map.value='-1'
      refresh()
      editor.close()
      choose(false)
    }
    editor.append(cancel,again,use)
    editor.onclose=()=>editor.remove()
    document.body.append(editor)
    render()
    editor.showModal()
  }
  const meter=el('div','','meter'),orders=el('div','','orders')
  meter.append(title,preview)
  orders.append(launch,customize,create)
  sidebar.append(meter,plate,orders,el('div','','slats'),close)
  const field=el('div','','battlefield')
  field.append(screen,sidebar)
  body.append(roster,rules)
  dialog.append(body,field,summary)
  function choose(open){
    screen.hidden=!open
    body.hidden=open
    create.hidden=!open||mo
    launch.hidden=open||!start
    customize.hidden=open
    title.textContent=open?t('Battle Maps','作战地图'):t('Skirmish Game','遭遇战')
    if(open && dialog.open){
      map.focus()
      map.selectedOptions[0]?.scrollIntoView({block:'nearest'})
    }
    else if(dialog.open)customize.focus()
  }
  customize.onclick=()=>choose(true)
  map.ondblclick=()=>{if(start && map.selectedIndex>=0)choose(false)}
  map.onkeydown=e=>{if(e.key==='Enter' && start && map.selectedIndex>=0)choose(false)}
  close.onclick=()=>{
    if(!screen.hidden&&start){
      if(!map.value){filter.value='';listMaps()}
      choose(false)
    }else dialog.close()
  }
  dialog.oncancel=e=>{
    if(!screen.hidden&&start){e.preventDefault();close.click()}
  }
  document.body.append(dialog)
  dialog.onclose=()=>{if(!dialog.open){previewRequest?.abort();dialog.remove()}}
  mode.onchange()
  choose(!start)
  dialog.showModal()
  if(library && !library.rows){
    localMaps(library.store,libraryId).then(rows=>{
      if(!dialog.open || !rows.length)return
      appendCustom(rows)
      listMaps()
    },()=>{summary.textContent=t('Could not read custom maps','无法读取自制地图')})
  }
}

// MO's local profile indexes packed file names instead of pre-rendered PNGs.
export async function omegaPreview(item,signal,local){
  const {parseMap}=await import('./maps.mjs')
  const index=await (await fetch('./omega/files.json',{signal})).json()
  const files=new Map([...index.base,...index.patch])
  async function read(path){
    if(local)return (await local.handle('mental-omega',{path})?.getFile()).text()
    const id=files.get(path)
    if(!Number.isInteger(id))throw Error('No local map')
    return (await fetch('./omega/files/'+id+'.bin',{signal})).text()
  }
  const ini=await read('ini/mentalomegamaps.ini')
  const sections=[...ini.matchAll(/^\[(MapsMO[\\/][^\]]+)\]/gim)]
  const path=sections[item.id]?.[1]?.replaceAll('\\','/').toLowerCase()
  const text=await read(path+'.map')
  const {preview:{width,height,rgb},starts,w,h}=parseMap('mo',text,true)
  const canvas=document.createElement('canvas')
  canvas.width=width
  canvas.height=height
  const ctx=canvas.getContext('2d')
  const pixels=ctx.createImageData(width,height)
  for(let k=0;k<rgb.length;k+=3)pixels.data.set([rgb[k],rgb[k+1],rgb[k+2],255],k/3*4)
  ctx.putImageData(pixels,0,0)
  const radius=Math.max(5,width*.038)
  ctx.textAlign='center'
  ctx.textBaseline='middle'
  ctx.font='bold '+Math.round(radius*1.5)+'px sans-serif'
  starts.slice(0,item.capacity).forEach(({u,v},i)=>{
    const x=width*u/(2*w),y=height*v/(2*h)
    ctx.fillStyle='#860a08'
    ctx.beginPath()
    ctx.arc(x,y,radius,0,2*Math.PI)
    ctx.fill()
    ctx.stroke()
    ctx.fillStyle='#ffeb3a'
    ctx.fillText(i+1,x,y)
  })
  return canvas
}
