import {maps,playerPalette,seatColors} from './battle-maps.mjs'

// A known startup set contributes 70 points. The remaining points are real
// launcher / guest milestones. No clock or network speed estimates.
const phases={
  setup:[0,'Preparing game','准备游戏'],
  engine:[4,'Loading engine','加载引擎'],
  compile:[8,'Compiling engine','编译引擎'],
  rules:[12,'Preparing game rules','准备游戏规则'],
  launcher:[16,'Starting launcher','启动加载程序'],
  game:[20,'Initializing game','初始化游戏'],
  world:[24,'Loading battlefield','载入战场'],
  map:[29,'Rendering map','绘制地图'],
  ready:[30,'Ready','准备就绪']
}

export function meter(render){
  const pending=new Map()
  let total=0,verified=0,received=0,cached=0,phase='setup',count=false,reading=0,decoding=0,done=false
  function update(){
    if(done)return
    const points=phases[phase][0]
    const overall=total?points+70*verified/total:points*100/30
    const value=phase==='ready'?100:Math.min(99,Math.floor(overall))
    render({value,phase,received,cached,verified,total,count,reading,decoding})
  }
  return {
    stage(next){
      phase=next
      update()
      if(next==='ready')done=true
    },
    plan(entries,byCount=false){
      count=byCount
      for(const [key,size] of entries)if(!pending.has(key)){
        pending.set(key,size)
        total+=size
      }
      update()
    },
    transfer(bytes){received+=bytes;update()},
    activity(fetches,workers){reading+=fetches;decoding+=workers;update()},
    complete(key,hit=false){
      const size=pending.get(key)
      if(size){
        pending.delete(key)
        verified+=size
        if(hit)cached+=size
      }
      update()
    }
  }
}

export function loading(container,id,name,campaign,mission,language,signal){
  const t=(en,zh)=>language==='en'?en:zh
  const story=campaign.kind==='new'
  const label=story?t('Campaign','战役'):t('Skirmish','遭遇战')
  const title=story?mission||campaign.mission.replace(/\.map$/i,'').toUpperCase():
    campaign.random?t('Random map','随机地图'):campaign.name||maps[id]?.find(m=>m.id===campaign.map)?.name
  container.dataset.game=id
  container.dataset.loading=label
  const screen=document.createElement('div')
  screen.className='deployment'
  screen.innerHTML=`
    <div class="load-grid"></div>
    <div class="load-panel">
      <div class="load-mode"><i></i><b></b><span></span></div>
      <h2></h2>
      <div class="load-line"><strong aria-live="polite"></strong><em></em></div>
      <div class="load-track" role="progressbar" aria-valuemin="0" aria-valuemax="100"><div></div></div>
      <div class="load-info"><span></span><span></span></div>
    </div>`
  const q=s=>screen.querySelector(s)
  q('.load-mode b').textContent=name
  q('.load-mode span').textContent=label
  q('h2').textContent=title||label
  const bar=q('.load-track'),fill=bar.firstElementChild,status=q('strong'),percent=q('em')
  const info=q('.load-info')
  bar.setAttribute('aria-label',t('Loading progress','加载进度'))
  container.append(screen)
  const mib=n=>(n/1048576).toFixed(1)
  let current,frame,roster
  function paint(){
    frame=0
    const {phase,value,verified,total,count,received,cached,reading,decoding}=current
    screen.dataset.phase=phase
    const message=reading&&decoding?t('Downloading and unpacking','下载并解压资源'):
      reading?t('Downloading resources','下载资源'):decoding?t('Unpacking resources','解压资源'):
      (phase==='engine'&&total)||(count&&verified<total)?t('Verifying resources','校验资源'):t(...phases[phase].slice(1))
    if(roster) {
      const {rows,seat}=roster
      const ready=rows.filter(row=>row.value===100).length
      status.textContent=ready===rows.length?t('Starting game…','正在开局…'):
        rows[seat].value===100?t('Waiting for other players…','等待其他玩家加载…'):message
      percent.textContent=t('Ready ','已就绪 ')+ready+' / '+rows.length
    } else {
      if(status.textContent!==message)status.textContent=message
      percent.textContent=value+'%'
      bar.setAttribute('aria-valuenow',value)
      fill.style.transform='scaleX('+(value/100)+')'
    }
    info.firstChild.textContent=[
      received?t('Received ','已接收 ')+mib(received)+' MiB':'',
      cached?t('Cached ','来自缓存 ')+mib(cached)+' MiB':''
    ].filter(Boolean).join(' · ')
    info.lastChild.textContent=count?t('Files verified ','已校验文件 ')+verified+' / '+total:
      total?t('Verified ','已校验 ')+mib(verified)+' / '+mib(total)+' MiB':''
  }
  function close(){
    cancelAnimationFrame(frame)
    screen.remove()
    delete container.dataset.loading
  }
  signal.addEventListener('abort',close,{once:true})
  const progress=meter(state=>{
    if(signal.aborted)return
    current=state
    if(roster && state.value<100)roster.report(state.value)
    if(state.value===100){cancelAnimationFrame(frame);paint();close()}
    else if(!frame)frame=requestAnimationFrame(paint)
  })
  progress.multiplayer=(names,seat,report)=>{
    const mode=t('Multiplayer','多人游戏')
    q('.load-mode span').textContent=container.dataset.loading=mode
    screen.classList.add('multiplayer')
    const palette=playerPalette(id==='mental-omega')
    const list=document.createElement('div')
    list.className='load-players'
    const rows=names.map((name,i)=>{
      const row=document.createElement('div')
      row.className='load-player'
      row.style.setProperty('--player',palette[seatColors[i]])
      const label=document.createElement('strong'),number=document.createElement('b')
      const track=bar.cloneNode(true)
      label.textContent=name
      if(i===seat){
        const you=document.createElement('small')
        you.textContent=t('You','你')
        label.append(you)
      }
      label.title=label.textContent
      track.setAttribute('aria-label',name)
      track.setAttribute('aria-valuenow',0)
      number.textContent='0%'
      row.append(label,track,number)
      list.append(row)
      return {track,number,value:0}
    })
    bar.replaceWith(list)
    roster={rows,seat,report}
    cancelAnimationFrame(frame)
    paint()
    return (i,value)=>{
      if(signal.aborted)return
      const row=rows[i]
      row.value=value
      row.number.textContent=value+'%'
      row.track.setAttribute('aria-valuenow',value)
      row.track.firstElementChild.style.transform='scaleX('+(value/100)+')'
      if(!frame)frame=requestAnimationFrame(paint)
    }
  }
  progress.stage('setup')
  return progress
}
