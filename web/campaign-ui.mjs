import {campaigns,campaignRequest} from './campaign.mjs'

// A menu-only AOT package must not advertise gameplay. The deployment
// explicitly lists scenarios whose translated paths are available.
export function campaignUI(card,game,available,start,language='zh-CN') {
  const en=language==='en'
  if (!Object.hasOwn(campaigns,game) || !Array.isArray(available)) return
  const missions=campaigns[game].filter(name=>available.includes(name))
  if (!missions.length) return
  const label=document.createElement('label')
  const select=document.createElement('select')
  const launch=document.createElement('button')
  label.textContent=en?'Campaign':'战役'
  select.name='mission'
  for (const name of missions) {
    const side=(en?{all:'Allied',sov:'Soviet',trn:'Training'}:{all:'盟军',sov:'苏军',trn:'训练'})[name.slice(0,3)]
    select.add(new Option(en?side+' · '+Number(name.slice(3,5)):side+' · 第 '+Number(name.slice(3,5))+' 关',name))
  }
  label.append(select)
  launch.textContent=en?'Start campaign':'进入战役'
  const level=document.createElement('label')
  level.textContent=en?'Difficulty':'难度'
  const difficulty=document.createElement('select')
  difficulty.name='difficulty'
  const levels=en?['Easy','Normal','Hard']:['简单','普通','困难']
  levels.forEach((name,i)=>difficulty.add(new Option(name,String(i),i===1,i===1)))
  level.append(difficulty)
  launch.className='launch'
  launch.onclick=()=>start(game,campaignRequest(game,{mission:select.value,difficulty:Number(difficulty.value)}))
  card.append(label,level,launch)
}
