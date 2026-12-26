import {generate} from './random-map.mjs'
import {maps,modes} from './battle-maps.mjs'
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
  const catalog=maps[game].slice().sort((a,b)=>a.capacity-b.capacity || a.name.localeCompare(b.name,'en'))
  const yr=game==='yuri',defaultMap=yr?23:1
  const modeLabel=t('Game type','游戏类型')
  const types=modes.filter(m=>yr || m[0]!==9)
  const mode=select(modeLabel,types.map(([id,en,zh])=>[id,t(en,zh)]),1)
  const mapLabel=t('Battle map','作战地图')
  const map=select(mapLabel,catalog.map(m=>[m.id,m.name]),game==='ra2'?1:23)
  const faction=t(['America','Korea','France','Germany','Great Britain','Libya','Iraq','Cuba','Russia','Yuri'],
    ['美国','韩国','法国','德国','英国','利比亚','伊拉克','古巴','苏联','尤里']).slice(0,game==='ra2'?9:10)
  const palette=['#f6cf48','#ff5143','#4c97ff','#57c67d','#ff9535','#60e0e8','#bd78eb','#f595b8']
  const names=t(['Gold','Red','Blue','Green','Orange','Cyan','Purple','Pink'],['金','红','蓝','绿','橙','青','紫','粉'])
  const random=t('Random','随机')
  const ai=[[2,t('Easy AI','简单电脑')],[1,t('Normal AI','普通电脑')],[0,t('Brutal AI','冷酷电脑')]]
  const countLabel=t('Enemies','敌人数量'), allyLabel=t('Allies','盟友数量')
  const count=select(countLabel,[],1),allies=select(allyLabel,[],0)
  const options=el('div','','match-options')
  const sidebar=el('aside','','battlefield')
  const preview=el('div','','terrain'),caption=el('strong')
  const image=el('img')
  image.alt=''
  image.onerror=()=>image.hidden=true
  const create=el('button',t('Random Map','随机地图'),'random-map')
  sidebar.append(preview,caption)
  line(sidebar,modeLabel,mode)
  line(sidebar,mapLabel,map)
  sidebar.append(create)
  line(options,countLabel,count)
  if(yr)line(options,allyLabel,allies)
  const summary=el('small')
  options.prepend(summary)
  const columns=el('div','','player columns')
  for(const caption of ['',t('Players','玩家'),t('Side','国家'),t('Color','颜色'),...(yr?[t('Start','出生点'),t('Team','队伍')]:[])])
    columns.append(el('small',caption))
  roster.append(columns)
  const teamNames=[[-1,'—'],[0,'A'],[1,'B'],[2,'C'],[3,'D']]
  let generated,capacity
  function recount(){
    const active=slots.filter(slot=>!slot.row.hidden)
    const friends=active.filter((p,i)=>i && p.team.value!=='-1' && p.team.value===active[0].team.value).length
    count.value=String(active.length-1-friends)
    allies.value=String(friends)
    summary.textContent=t('Players','玩家')+'   '+active.length+' / '+capacity
    launch.disabled=friends===active.length-1
    summary.classList.toggle('invalid',launch.disabled)
    if(launch.disabled) summary.textContent=t('Add an enemy','请至少保留一个敌人')
  }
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
    const team=select(t('Team','队伍')+' '+(i+1),teamNames,-1)
    const position=select(t('Start','出生点')+' '+(i+1),[[-1,'?']],-1)
    team.onchange=recount
    position.onchange=()=>{
      for(const slot of slots) if(slot.position!==position && slot.position.value===position.value)
        slot.position.value='-1'
    }
    row.append(dot,level,side,color)
    if(yr)row.append(position,team)
    roster.append(row)
    return {row,level,side,color,team,position,paint,last:color.value}
  })
  function range(field,min,max,n) {
    field.replaceChildren()
    for(let i=min;i<=max;i++)field.add(new Option(String(i),i))
    field.value=String(Math.min(max,Math.max(min,n)))
  }
  function arrange(changed) {
    const teams=yr && mode.value!=='2'
    let n=Number(count.value)||1,f=teams?Number(allies.value):0
    if(changed===allies)n=Math.min(n,capacity-1-f)
    else f=Math.min(f,capacity-1-n)
    f=Math.max(f,0)
    n=Math.min(capacity-1,n)
    allies.disabled=!teams || capacity<3
    slots.forEach(({row,team,position},i)=>{
      row.hidden=i>n+f
      team.disabled=!teams
      team.value=teams && (f || mode.value==='9')?(i<=f?'0':'1'):'-1'
      if(row.hidden)position.value='-1'
    })
    recount()
  }
  count.onchange=()=>arrange(count)
  allies.onchange=()=>arrange(allies)
  function refresh(){
    const item=catalog.find(m=>m.id===Number(map.value))
    capacity=generated?.players??item.capacity
    caption.textContent=generated?'Frontier '+generated.seed:item.name
    range(count,1,capacity-1,Number(count.value)||1)
    range(allies,0,capacity-2,Number(allies.value))
    for(const {position} of slots) {
      position.replaceChildren(new Option('?',-1))
      for(let j=0;j<capacity;j++)position.add(new Option(String(j+1),j))
    }
    if(generated)preview.replaceChildren(draw(generated))
    else {
      preview.replaceChildren(image)
      image.hidden=false
      image.src='./map-previews/'+game+'/'+item.id+'.png'
    }
    arrange()
  }
  map.onchange=()=>{
    generated=undefined
    map.querySelector('option[value="-1"]')?.remove()
    refresh()
  }
  mode.onchange=()=>{
    const tag=types.find(m=>m[0]===Number(mode.value))[3]
    const previous=Number(map.value)
    map.replaceChildren(...catalog.filter(m=>m.tags.includes(tag)).map(m=>new Option(m.name,m.id)))
    if([...map.options].some(o=>Number(o.value)===previous))map.value=String(previous)
    map.onchange()
  }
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
    const players=slots.filter(s=>!s.row.hidden).map(({side,color,level,position,team})=>({
      country:side.value==='-1'?Math.floor(Math.random()*faction.length):Number(side.value),
      color:Number(color.value),ai:Number(level.value),position:Number(position.value),team:Number(team.value)
    }))
    const request=skirmishRequest(game,{map:generated?defaultMap:Number(map.value),mode:Number(mode.value),
      random:generated,credits:Number(credits.value),units:Number(units.value),speed:Number(pace.value),
      players,shortGame:short.checked,crates:crates.checked,redeploy:repack.checked,superWeapons:weapons.checked})
    dialog.close()
    start(game,request)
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
      const total=Number(count.value),friends=Number(allies.value)
      mode.value='1'
      mode.onchange()
      generated=value
      map.add(new Option('Frontier '+seed,-1))
      map.value='-1'
      refresh()
      count.value=String(Math.min(total,capacity-1))
      allies.value=String(Math.min(friends,capacity-2))
      arrange()
      editor.close()
    }
    editor.append(cancel,again,use)
    editor.onclose=()=>editor.remove()
    document.body.append(editor)
    render()
    editor.showModal()
  }
  const team=el('div')
  team.append(options,roster,rules)
  sidebar.append(launch)
  body.append(team,sidebar)
  dialog.append(head,body)
  document.body.append(dialog)
  dialog.onclose=()=>dialog.remove()
  mode.onchange()
  dialog.showModal()
}
