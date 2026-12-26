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
  select.add(new Option(en?'Original campaign':'原版连续战役',''))
  for (const name of missions) {
    const side=(en?{all:'Allied',sov:'Soviet',trn:'Training'}:{all:'盟军',sov:'苏军',trn:'训练'})[name.slice(0,3)]
    select.add(new Option(en?side+' · '+Number(name.slice(3,5)):side+' · 第 '+Number(name.slice(3,5))+' 关',name))
  }
  label.append(select)
  launch.textContent=en?'Start campaign':'进入战役'
  launch.onclick=()=>start(game,campaignRequest(game,select.value?{mission:select.value}:{}))
  card.append(label,launch)
}
