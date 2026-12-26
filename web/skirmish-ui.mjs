import {maps} from './battle-maps.mjs'
import {skirmishRequest} from './skirmish.mjs'

export function openSkirmish(game,language,speed,start) {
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
  const head=el('div','','match-head')
  const close=el('button',t('Back','返回'))
  close.onclick=()=>dialog.close()
  const title=el('div')
  title.append(el('small',game==='ra2'?'RED ALERT 2':'YURI’S REVENGE'),el('h2',t('Skirmish','遭遇战')))
  head.append(title,close)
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
  const catalog=maps[game]
  const mapLabel=t('Battle map','作战地图')
  const map=select(mapLabel,catalog.map(m=>[m.id,m.name]),game==='ra2'?1:23)
  const faction=t(['America','Korea','France','Germany','Great Britain','Libya','Iraq','Cuba','Russia','Yuri'],
    ['美国','韩国','法国','德国','英国','利比亚','伊拉克','古巴','苏联','尤里']).slice(0,game==='ra2'?9:10)
  const palette=['#f6cf48','#ff5143','#4c97ff','#57c67d','#ff9535','#60e0e8','#bd78eb','#f595b8']
  const names=t(['Gold','Red','Blue','Green','Orange','Cyan','Purple','Pink'],['金','红','蓝','绿','橙','青','紫','粉'])
  const random=t('Random','随机')
  const ai=[[2,t('Easy AI','简单电脑')],[1,t('Normal AI','普通电脑')],[0,t('Brutal AI','冷酷电脑')]]
  const countLabel=t('Opponents','对手数量')
  const count=select(countLabel,[],1)
  const options=el('div','','match-options')
  line(options,mapLabel,map)
  line(options,countLabel,count)
  const slots=Array.from({length:8},(_,i)=>{
    const row=el('div','','player')
    const side=select(t('Country','国家')+' '+(i+1),[[-1,random],...faction.entries()],i?-1:0)
    const color=select(t('Color','颜色')+' '+(i+1),[...names.entries()],[2,1,0,3,4,5,6,7][i])
    const level=i?select(t('AI','电脑')+' '+i,ai,1):el('strong',t('You','玩家'))
    const dot=el('span')
    function paint() {dot.style.background=palette[color.value]}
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
    row.append(dot,level,side,color)
    roster.append(row)
    return {row,level,side,color,paint,last:color.value}
  })
  count.onchange=()=>slots.forEach(({row},i)=>row.hidden=i>Number(count.value))
  map.onchange=()=>{
    const max=catalog.find(m=>m.id===Number(map.value)).capacity-1
    const n=Math.min(Number(count.value)||1,max)
    count.replaceChildren()
    for(let i=1;i<=max;i++) count.add(new Option(String(i),i))
    count.value=String(n)
    count.onchange()
  }
  map.onchange()
  const numbers=(name,values,value)=>line(rules,name,select(name,values.map(n=>[n,n]),value))
  const credits=numbers(t('Credits','初始资金'),[5000,6000,7000,8000,9000,10000],10000)
  const units=numbers(t('Starting units','初始部队'),Array.from({length:11},(_,i)=>i),10)
  const pace=numbers(t('Game speed','游戏速度'),[0,1,2,3,4,5,6],speed)
  function check(name,checked) {
    const input=el('input')
    input.type='checkbox'
    input.checked=checked
    return line(rules,name,input)
  }
  const short=check(t('Short game','快速游戏'),true)
  const repack=check(t('MCV repacks','基地重新部署'),true)
  const crates=check(t('Crates','升级工具箱'),true)
  const weapons=check(t('Superweapons','超级武器'),false)
  const launch=el('button',t('Start battle','开始游戏'),'start-battle')
  launch.onclick=()=>{
    const players=slots.slice(0,Number(count.value)+1).map(({side,color,level})=>({
      country:side.value==='-1'?Math.floor(Math.random()*faction.length):Number(side.value),
      color:Number(color.value),ai:Number(level.value)
    }))
    const request=skirmishRequest(game,{map:Number(map.value),credits:Number(credits.value),
      units:Number(units.value),speed:Number(pace.value),players,shortGame:short.checked,
      crates:crates.checked,redeploy:repack.checked,superWeapons:weapons.checked})
    dialog.close()
    start(game,request)
  }
  const team=el('div')
  team.append(options,roster)
  rules.append(launch)
  body.append(team,rules)
  dialog.append(head,body)
  document.body.append(dialog)
  dialog.onclose=()=>dialog.remove()
  dialog.showModal()
}
