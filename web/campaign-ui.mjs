import {campaigns,campaignRequest} from './campaign.mjs'

function el(tag,cls='',text='') {
  const node=document.createElement(tag)
  node.className=cls
  node.textContent=text
  return node
}

export function campaignUI(game,title,profile,available,start,language,reason) {
  const en=language==='en',t=(a,b)=>en?a:b
  const sides=en?{all:'Allied',sov:'Soviet',trn:'Training'}:{all:'盟军',sov:'苏军',trn:'训练'}
  const entries=profile?.catalog?.missions ?? (campaigns[game]??[])
    .filter(id=>available.includes(id)).map(id=>{
      const key=id.slice(0,5),group=sides[key.slice(0,3)]
      const {name,brief,loadmsg,loadbrief}=profile?.briefings?.[key]??{}
      return {id,group,name:key.slice(3)+'   '+(name?.replace(/^Operation: */i,'')||group),
        location:loadmsg?.split(' - Location: ')[1],
        brief:loadbrief?brief?.split(/Objective 1:/i)[0].trim():brief,objectives:loadbrief}
    })
  if(!entries.length)return
  const dialog=el('dialog','missions')
  dialog.dataset.game=game
  const preview=game==='mental-omega' && !!reason
  const heading=preview?t('Mission briefings','战役简报'):t('Campaign','战役')
  dialog.setAttribute('aria-label',heading)
  const sheet=el('div','dossier'),head=el('div','match-head'),brand=el('div')
  const back=el('button','return',t('← Back','← 返回'))
  back.onclick=()=>dialog.close()
  brand.append(el('small','',title),el('h2','',heading))
  head.append(brand,back)
  const left=el('label','directory'),list=el('select')
  list.name='mission'
  list.size=18
  let group
  for(const mission of entries) {
    if(group?.label!==mission.group) {
      group=el('optgroup')
      group.label=mission.group
      list.append(group)
    }
    group.append(new Option(mission.name,mission.id))
  }
  left.append(el('span','kicker',t('Missions','单人任务')+'  /  '+entries.length),list)
  const right=el('div','dispatch'),paper=el('div','paper'),tools=el('div','orders')
  if(!preview) {
    const difficulty=el('select'),level=el('label','level',t('Difficulty','难度'))
    difficulty.name='difficulty'
    ;(en?['Easy','Normal','Hard']:['简单','普通','困难']).forEach((s,i)=>difficulty.add(new Option(s,i,i===1,i===1)))
    level.append(difficulty)
    const launch=el('button','launch',t('Start mission','开始任务'))
    launch.disabled=difficulty.disabled=!!reason
    launch.onclick=()=>start(game,game==='mental-omega'
      ? {game,kind:'new',mission:list.value,difficulty:Number(difficulty.value)}
      : campaignRequest(game,{mission:list.value,difficulty:Number(difficulty.value)}))
    tools.append(level,launch)
  }
  if(reason)tools.append(el('small','notice',reason))
  right.append(paper,tools)
  sheet.append(head,left,right)
  dialog.append(sheet)
  list.onchange=()=>{
    const item=entries[list.selectedIndex]
    paper.replaceChildren(el('div','kicker',item.group),el('h3','',item.name.replace(/^\d\d +/,'')))
    if(item.location)paper.append(el('div','location',item.location))
    if(item.brief)paper.append(el('p','',item.brief))
    if(item.objectives && item.objectives!==item.brief)
      paper.append(el('h4','kicker',t('Objectives','任务目标')),el('p','objectives',item.objectives))
    paper.scrollTop=0
  }
  list.selectedIndex=0
  list.onchange()
  return {dialog,tools,list}
}

// The local MO catalog can be browsed even when the extension runtime is unavailable.
export function omegaMaps(catalog,language,reason,start) {
  const t=(a,b)=>language==='en'?a:b
  const page=el('dialog','missions'),sheet=el('div','dossier')
  page.dataset.game='mental-omega'
  const head=el('div','match-head'),back=el('button','return',t('← Back','← 返回'))
  back.onclick=()=>page.close()
  head.append(el('h2','',t('Skirmish maps','遭遇战地图')),back)
  const left=el('label','directory'),list=el('select'),mode=el('select')
  left.append(el('span','kicker',t('Maps','地图')),list)
  list.size=18
  const right=el('div','dispatch'),paper=el('div','paper'),level=el('label','level',t('Game type','游戏类型'))
  level.append(mode)
  const maps=catalog.maps
  for(const name of new Set(maps.flatMap(m=>m.modes)))
    if(!start || name==='Standard')mode.add(new Option(name))
  mode.value=maps.some(m=>m.modes.includes('Standard'))?'Standard':mode.options[0].value
  list.onchange=()=>{
    const m=maps[Number(list.value)]
    paper.replaceChildren(el('div','kicker','Mental Omega'),el('h3','',m.name),
      el('p','',t('Players','玩家人数')+' · '+m.players),el('p','',m.modes.join('  /  ')))
  }
  mode.onchange=()=>{
    list.replaceChildren()
    maps.forEach((m,i)=>{if(m.modes.includes(mode.value))list.add(new Option(m.name,i))})
    list.selectedIndex=0
    list.onchange()
  }
  mode.onchange()
  right.append(level,paper)
  if(start){
    const launch=el('button','launch',t('Start game','开始游戏'))
    launch.onclick=()=>start('mental-omega',{game:'mental-omega',kind:'skirmish',
      map:Number(list.value),mode:mode.value,name:maps[Number(list.value)].name})
    right.append(el('small','notice',t('Standard · 1 AI opponent','标准模式 · 1 名电脑对手')),launch)
  }else right.append(el('small','notice',reason))
  sheet.append(head,left,right)
  page.append(sheet)
  document.body.append(page)
  page.onclose=()=>page.remove()
  page.showModal()
}
