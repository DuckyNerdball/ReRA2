import {pairedCount,forgetHosts} from './paired-host.mjs'
import {maps,modes,playerPalette,colorNames,seatColors} from './battle-maps.mjs'

// The directory handles membership and signaling only.
const games={ra2:'Red Alert 2',yuri:'Yuri’s Revenge','mental-omega':'Mental Omega'}
const loopback='http://127.0.0.1:8942'
const multicast='http://rera2.local:8942'
let nickname=''

function localOrigin(value) {
  const url=new URL(value.includes('://')?value:'http://'+value)
  if (!['http:','https:'].includes(url.protocol) || url.username || url.password ||
      url.href!==url.origin+'/' ||
      !/^(?:localhost|[a-z0-9-]+\.local|(?:127|10|192\.168|172\.(?:1[6-9]|2\d|3[01]))\.[\d.]+)$/.test(url.hostname))
    throw Error('address')
  if(!url.port)url.port=8942
  return url.origin
}

function el(tag,cls='',text='') {
  const node=document.createElement(tag)
  node.className=cls
  node.textContent=text
  return node
}
function group(cls,...items) {
  const node=el('div',cls)
  node.append(...items)
  return node
}
function button(text,click,cls='') {
  const node=el('button',cls,text)
  node.type='button'
  node.onclick=click
  return node
}
function field(label,name,value,maxLength) {
  const node=el('label','',label)
  const input=el('input')
  Object.assign(input,{value,name,maxLength,autocomplete:'off',spellcheck:false})
  node.append(input)
  return node
}

// Both transports render the same directory and battle console. Only show
// identities published by the directory, never invent other lobby members.
function lobbyView({dialog,panel,game,profile,t,unavailable,network}) {
  const lan=network==='lan'
  const player=field(t('Your Name','你的昵称'),'player','',20)
  const name=player.querySelector('input')
  const heading=el('strong','room-heading')
  const me=el('strong','')
  const hosts=group('hosts')
  const players=group('glass people',group('self',me,el('span','',t('You','本人'))),hosts)
  const count=el('small')
  const list=group('glass box games')
  const browser=group('stack room-browser',
    group('column',group('caption',t('Players','玩家'),el('small','',t('You & hosts','自己与房主'))),players),
    group('column',group('caption',t('Games','游戏房间'),count),list))
  const room=group('stack battle')
  const error=el('div','error')
  error.setAttribute('role','alert')
  const feed=group('glass feed')
  feed.setAttribute('role','log')
  feed.setAttribute('aria-label',t('Lobby activity','大厅动态'))
  const entry=group('entry')
  const lower=group('lower',feed,entry)
  const status=el('div','readline',profile?
    t('1–8 players · Host selects the map · Build, train and command your forces.','1–8 人 · 房主选择地图 · 同步建造、生产和作战指令。'):
    unavailable||t('Rooms and ready checks only. Matches are not available yet.','仅可组房与准备，暂不能对战。'))
  const instrument=group('meter')
  const info=group('plate')
  const actions=group('orders')
  const close=button(t('Close','关闭'),()=>dialog.close(),'back')
  dialog.oncancel=e=>{
    if(inside) {
      e.preventDefault()
      close.click()
    }
  }
  const rail=group('rack',instrument,info,actions,group('slats'),close)
  panel.append(player,heading,browser,room,lower,error,status,rail)
  const announce=message=>{
    const time=new Date().toTimeString().slice(0,5)
    feed.append(group('message',el('time','',time),el('span','',message)))
    if(feed.childElementCount>50)feed.firstChild.remove()
    feed.scrollTop=feed.scrollHeight
  }
  function updateName(){me.textContent=name.value.trim()||t('Enter a name','请输入昵称')}
  name.addEventListener('input',updateName)
  let last,roster='',inside=false
  function directory(buttons) {
    if(inside)announce(t('Returned to lobby.','已返回大厅。'))
    inside=false
    last=undefined
    roster=''
    dialog.classList.remove('in-room')
    room.hidden=heading.hidden=true
    room.replaceChildren()
    browser.hidden=player.hidden=entry.hidden=false
    instrument.replaceChildren(el('h2','',t('Multiplayer','多人游戏')))
    info.replaceChildren(el('strong','',games[game]),el('span','',lan?t('LAN Lobby','局域网大厅'):t('Internet Lobby','互联网大厅')))
    actions.replaceChildren(...buttons)
    close.textContent=t('Close','关闭')
    close.onclick=()=>dialog.close()
    updateName()
  }
  function listings(rows,join,discovery) {
    const signature=JSON.stringify([rows,discovery])
    if(signature===last)return
    last=signature
    updateName()
    count.textContent=String(rows.length)
    hosts.replaceChildren()
    list.replaceChildren(el('div','selected',t('Lobby','大厅')))
    for(const r of rows) {
      hosts.append(group('member',el('span','',r.host),el('small','',t('Host','房主'))))
      const full=r.count>=r.capacity
      const enter=button(full?t('Full','已满'):t('Join','加入'),()=>join(r.id),'join')
      enter.disabled=full
      enter.dataset.full=String(full)
      list.append(group('listing',el('strong','',r.title),el('span','',(r.stun?'STUN · ':r.paired?t('Paired · ','已配对 · '):'')+r.count+' / '+r.capacity),enter))
    }
    if(!rows.length && discovery) {
      const message=discovery==='stun'?t('Trying STUN for a direct connection…','正在通过 STUN 尝试直连…'):
        discovery==='checking'?t('Checking the local connection…','正在验证局域网直连…'):
        discovery==='failed'?t('Local check failed. Retrying… You can also use Direct Connect with the host’s LAN IP.',
          '局域网验证失败，正在重试。也可用“直接连接”输入房主内网 IP。'):
        t('Searching for local rooms… If you use a VPN or TUN, allow LAN traffic and mDNS.',
          '正在搜索局域网房间… 如使用 VPN 或 TUN，请确保局域网流量和 mDNS 可用。')
      list.append(el('div','empty',message))
      return
    }
    if(!rows.length)list.append(el('div','empty',t('No rooms yet.','暂无房间。')))
    announce(rows.length?t('Games listed · ','当前房间数 · ')+rows.length:t('No rooms yet. Create a room to host a game.','暂无房间，可创建房间邀请其他玩家加入。'))
  }
  function offline(message) {
    last=undefined
    count.textContent=''
    hosts.replaceChildren()
    list.replaceChildren(el('div','empty',message))
  }
  let displayed
  function enter(title,scenario) {
    if(inside){
      heading.textContent=title
      if(scenario && displayed!==scenario.map)displayMap(scenario)
      return
    }
    inside=true
    dialog.classList.add('in-room')
    browser.hidden=player.hidden=entry.hidden=true
    room.hidden=heading.hidden=false
    heading.textContent=title
    close.textContent=t('Back','返回')
    close.onclick=()=>view.back()
    actions.replaceChildren()
    list.replaceChildren()
    if(scenario)displayMap(scenario)
    announce(title)
    if(scenario)announce(t('Other orders may end the game.','其他指令可能中断对局。'))
  }
  function displayMap(scenario) {
      displayed=scenario.map
      const img=el('img')
      img.alt=scenario.name??maps[game]?.[scenario.map]?.name??''
      if(scenario.pendingMap){
        img.alt=t('Host map · Download at start','房主地图 · 开局时接收')
        img.hidden=true
      }else if(scenario.custom){
        const id=game==='mental-omega'?'mo':game
        Promise.all([import('./map-dialog.mjs'),import('./maps.mjs')])
          .then(async([{mapPreview},{mapAction}])=>img.src=mapPreview(await mapAction(profile.mapStore,id,scenario.custom)).toDataURL())
          .catch(()=>{img.alt=scenario.name})
      }else if(game==='mental-omega'){
        import('./skirmish-ui.mjs').then(({omegaPreview})=>omegaPreview({id:scenario.map,capacity:Number(profile.catalog.maps[scenario.map].players)},undefined,profile.local))
          .then(canvas=>img.src=canvas.toDataURL()).catch(()=>{img.alt=scenario.name})
      }else img.src='./map-previews/'+game+'/'+scenario.map+'.png'
      instrument.replaceChildren(el('h2','',t('Battle','作战')),img)
      info.replaceChildren(el('strong','',img.alt),el('span','',games[game]))
  }
  function showRoom(title,players,buttons,preset,transfer,selectMap,setOptions) {
    const scenario=preset?.campaign
    enter(title,scenario)
    const names=players.map(p=>p.name+(p.ready?' ✓':'')).join(' · ')
    if(names!==roster)announce(t('Players · ','玩家 · ')+names)
    roster=names
    const table=group('box roster-table')
    const head=group('line',el('span','',t('Players','玩家')))
    if(scenario)head.append(el('span','',t('Side','国家')),el('span','',t('Color','颜色')))
    head.append(el('span','',t('Status','状态')))
    table.append(head)
    const slots=Math.max(scenario?preset.min:0,players.length)
    for(let i=0;i<slots;i++) {
      const p=players[i]
      if(!p){
        table.append(group('line vacant',el('span','',t('Open','空位')), el('span','','—'),el('span','','—'),el('span','',t('Waiting','等待中'))))
        continue
      }
      const who=group('who seat',el('strong','',p.name+(p.me?t(' (you)','（你）'):'')))
      if(p.host)who.append(el('small','host',t('Host','房主')))
      if(transfer && !p.me)who.append(button(t('Make host','移交房主'),()=>transfer(p.id),'transfer'))
      const row=group('row line',who)
      if(scenario) {
        // Fixed seat order matches duelPreset and lanTransport (host first).
        const mo=game==='mental-omega'
        const side=p.host?t('America','美国'):mo?t('Russia','苏俄'):t('Germany','德国')
        const swatch=el('i'),color=seatColors[i]
        swatch.style.background=playerPalette(mo)[color]
        row.append(group('nation',el('i',p.host?'us':mo?'ru':'de'),side),
          group('swatch',swatch,colorNames(mo,t)[color]))
      }
      row.append(el('span',p.ready?'ready':'waiting',p.ready?t('Ready','已准备'):t('Not ready','未准备')))
      table.append(row)
    }
    room.replaceChildren(table)
    if(scenario) {
      if(!preset.canStart && !scenario.pendingMap) {
        const range=preset.min===preset.max?preset.min:preset.min+'–'+preset.max
        table.append(el('div','hint',t('Players required for this map · ','当前地图需要的人数 · ')+range))
      }
      table.classList.add('fixed')
      const rules=group('rules')
      function change(key,value){
        // Wait for the authoritative revision before allowing another change.
        for(const control of room.querySelectorAll('input,select,button'))control.disabled=true
        for(const control of buttons)control.disabled=true
        setOptions({...preset.config.options,[key]:value})
      }
      for(const [label,value,key] of [
        [t('Short Game','快速游戏'),scenario.shortGame,'shortGame'],[t('Game Speed','游戏速度'),scenario.speed,'speed'],
        [t('MCV Repacks','基地车可收起'),scenario.redeploy,'redeploy'],[t('Credits','初始资金'),scenario.credits,'credits'],
        [t('Crates Appear','随机宝箱'),scenario.crates,'crates'],[t('Unit Count','初始单位'),scenario.units,'units'],
        [t('Superweapons','超级武器'),scenario.superWeapons,'superWeapons']
      ]) {
        if(typeof value==='boolean'){
          const state=value?t('On','开'):t('Off','关'),cls=value?'lamp on':'lamp'
          const lamp=setOptions?button(state,()=>change(key,!value),cls):el('b',cls,state)
          lamp.dataset.option=key
          if(setOptions){
            lamp.setAttribute('role','switch')
            lamp.setAttribute('aria-label',label)
            lamp.setAttribute('aria-checked',String(value))
          }
          rules.append(group('rule',label,lamp))
          continue
        }
        const output=el('output','number',value.toLocaleString('en-US'))
        output.dataset.option=key
        const row=group('rule',el('span','',label))
        if(setOptions && !(key==='units'&&preset.fixedUnits)){
          const slider=el('input')
          slider.type='range'
          slider.name=key
          slider.setAttribute('aria-label',label)
          const [min,max,step]=preset.ranges[key]
          Object.assign(slider,{min,max,step,value})
          slider.oninput=()=>output.value=slider.valueAsNumber.toLocaleString('en-US')
          slider.onchange=()=>{
            if(slider.valueAsNumber!==value)change(key,slider.valueAsNumber)
          }
          row.append(slider)
        }
        row.append(output)
        rules.append(row)
      }
      const labelFor=mode=>typeof mode==='string'?mode:t(...modes.find(row=>row[0]===mode).slice(1,3))
      const type=group('map-choice',el('span','',t('Game type','游戏类型')))
      const label=group('map-choice',el('span','',selectMap?t('Change Map','切换地图'):t('Battle Map','作战地图')))
      if(selectMap){
        const picker=el('select','room-mode')
        picker.setAttribute('aria-label',type.textContent)
        const first=new Map()
        for(const [key,item] of preset.choices)if(!first.has(item.mode)){
          first.set(item.mode,key)
          picker.add(new Option(labelFor(item.mode),String(item.mode)))
        }
        picker.value=String(scenario.mode)
        picker.onchange=()=>{
          const group=[...preset.choices].filter(([,item])=>String(item.mode)===picker.value)
          const [key]=group.find(([,item])=>item.id===scenario.map)??group[0]
          picker.value=String(scenario.mode)
          if(key!==preset.config.map)selectMap(key)
        }
        type.append(picker)
        const select=el('select','room-map')
        select.setAttribute('aria-label',label.textContent)
        const local=el('optgroup')
        local.label=t('Custom maps','自制地图')
        for(const [key,item] of preset.choices)if(item.mode===scenario.mode)
          (item.custom?local:select).append(new Option(item.name,key))
        if(local.childElementCount)select.prepend(local)
        select.value=preset.config.map
        select.onchange=()=>{
          const key=select.value
          select.value=preset.config.map
          if(key!==preset.config.map)selectMap(key)
        }
        label.append(select)
      }else {
        type.append(el('strong','room-mode',scenario.pendingMap?t('Custom map','自制地图'):labelFor(scenario.mode)))
        label.append(el('strong','room-map',scenario.pendingMap?t('Download at start','开局时接收'):scenario.name))
      }
      room.append(group('room-choices',type,label),rules)
    }
    actions.replaceChildren(...buttons)
  }
  announce((lan?'LAN':'Internet')+' · '+games[game])
  const onProgress=phase=>announce(phase==='saved'?t('Saved to Custom Maps','已保存到自制地图'):
    phase==='sending'?t('Sending map…','正在发送地图…'):t('Receiving map…','正在接收地图…'))
  const view={name,error,entry,lower,close,actions,announce,directory,listings,offline,enter,showRoom,onProgress}
  return view
}

export function openLobby(game,language='en',{profile,startMatch,assist=false,mountInternet,unavailable}={}) {
  if (!Object.hasOwn(games,game)) throw Error('Unknown game')
  const t=(en,zh)=>language==='zh-CN'?zh:en
  const dialog=el('dialog','lobby')
  const title=t('Multiplayer','多人游戏')
  dialog.lang=language
  dialog.dataset.game=game
  dialog.setAttribute('aria-label',title)
  const light=el('span','light')
  light.setAttribute('aria-live','polite')
  const tabs=group('networks')
  tabs.setAttribute('role','tablist')
  tabs.setAttribute('aria-label',title)
  const key='rera2.network.'+game
  let active,dispose
  const panels=group('panels')
  const drafts={}
  function lock(busy) {
    for(const tab of tabs.children)tab.disabled=tab!==active && (busy || (tab.dataset.network==='internet' && !profile))
  }
  function select(tab) {
    if(!dialog.open || tab.disabled || tab===active)return
    if(active) {
      dispose()
      try { localStorage.setItem(key,tab.dataset.network) } catch {}
    }
    active=tab
    const network=tab.dataset.network
    for(const item of tabs.children) {
      item.setAttribute('aria-selected',String(item===tab))
      item.tabIndex=item===tab?0:-1
      item.panel.hidden=item!==tab
      item.panel.replaceChildren()
    }
    lock(false)
    dialog.classList.toggle('internet',network==='internet')
    light.className='light'
    light.textContent=t('Connecting…','连接中…')
    const mount=network==='lan'?mountLAN:mountInternet
    const view=lobbyView({dialog,panel:tab.panel,game,profile,t,network,unavailable})
    dispose=mount({dialog,panel:tab.panel,light,lock,game,profile,startMatch,assist,t,view})
    const {name}=view
    if(drafts[network]!==undefined) {
      name.value=drafts[network]
      name.dispatchEvent(new Event('input'))
    }
    name.addEventListener('input',()=>{drafts[network]=name.value})
    tab.focus()
  }
  for(const network of ['lan','internet']) {
    const tab=button(network==='lan'?t('LAN','局域网'):t('Internet','互联网'),()=>select(tab))
    tab.dataset.network=network
    tab.id=game+'-'+network+'-tab'
    tab.setAttribute('role','tab')
    tab.panel=group('stack')
    tab.panel.id=game+'-'+network+'-panel'
    tab.panel.setAttribute('role','tabpanel')
    tab.panel.setAttribute('aria-labelledby',tab.id)
    tab.setAttribute('aria-controls',tab.panel.id)
    panels.append(tab.panel)
    tabs.append(tab)
  }
  tabs.onkeydown=e=>{
    if(!['ArrowLeft','ArrowRight','Home','End'].includes(e.key))return
    e.preventDefault()
    const first=tabs.firstChild,last=tabs.lastChild
    select(e.key==='Home'?first:e.key==='End'?last:active===first?last:first)
  }
  dialog.append(tabs,light,panels)
  function cleanup() {
    window.removeEventListener('pagehide',cleanup)
    dispose?.()
    dispose=null
    dialog.remove()
  }
  window.addEventListener('pagehide',cleanup)
  dialog.onclose=cleanup
  document.body.append(dialog)
  dialog.showModal()
  let remembered
  try { remembered=localStorage.getItem(key) } catch {}
  select(profile && remembered==='internet'?tabs.lastChild:tabs.firstChild)
  return dialog
}

function mountLAN({dialog,panel,light,lock,game,profile,startMatch,assist,t,view}) {
  const newToken=()=>Array.from(crypto.getRandomValues(new Uint8Array(16)),b=>b.toString(16).padStart(2,'0')).join('')
  let token=newToken()
  const {name,error,close}=view
  name.value=nickname||t('Player ','玩家 ')+token.slice(0,4)
  const titleField=field(t('Room name','房间名称'),'title','',36)
  const roomTitle=titleField.querySelector('input')
  const suggestion=()=>name.value.trim()+t('’s room','的房间')
  name.oninput=()=>{roomTitle.placeholder=suggestion()}
  name.oninput()
  const create=button(t('Create room','创建房间'),()=>join(),'action')
  const refresh=button(t('Refresh','刷新'),()=>cloud?reconnect(true,webIP):send('list'),'refresh')
  const details=el('details')
  const direct=t('Direct Connect','直接连接')
  const summary=el('summary','',direct)
  const server=field(t('Host IP address','主机 IP 地址'),'server','',100)
  const address=server.querySelector('input')
  address.placeholder='192.168.1.20'
  const web=assist&&profile
  const connect=button(web?t('Local lobby','本地大厅'):t('Connect','连接'),()=>reconnect(false))
  const browserHost=button(t('Web host','网页房主'),()=>{
    try {
      const ip=new URL(localOrigin(address.value.trim())).hostname
      if(!/^(10|192\.168|172\.(1[6-9]|2\d|3[01]))\./.test(ip))throw Error()
      reconnect(true,ip)
    }catch{error.textContent=t('Enter a private IPv4 address.','请输入房主的内网 IPv4 地址。')}
  },'web-host')
  const automatic=button(t('Auto discover','自动发现'),()=>reconnect(true),'auto')
  const guide=el('div','hint',t('Enter the lobby IP shown on the host’s screen. Use a trusted LAN.','输入房主画面上显示的大厅 IP。请使用可信局域网。'))
  if(web)guide.textContent=t('For two web players, enter the host’s LAN IPv4 and select Web host. For a download launcher, use Local lobby.',
    '双方都用网页时，输入房主电脑的内网 IPv4，选择“网页房主”。连接下载版大厅请选择“本地大厅”。')
  details.append(summary,group('stack',group('row bottom',server,...(web?[browserHost]:[]),connect,automatic),guide))
  const configure=button(direct,()=>{
    details.open=!details.open
    if(details.open)address.focus()
  },'configure')
  const buttons=[create,refresh,configure]
  const remember=el('input')
  remember.type='checkbox'
  remember.name='rememberHost'
  if(web){
    const forget=button(t('Forget paired hosts','清除已配对房主'),()=>{
      forgetHosts()
      forget.hidden=!pairedCount()
      remember.checked=false
      reconnect(true)
    },'forget-hosts')
    forget.hidden=!pairedCount()
    const label=el('label')
    label.append(remember,t(' Remember this web host on this device for LAN and Internet',' 在此设备记住网页房主，供局域网和互联网联机使用'))
    details.append(group('bottom pairing',label,forget))
  }
  view.entry.append(titleField)
  view.lower.append(details)
  view.directory(buttons)
  for(const input of [name,roomTitle])input.onkeydown=e=>{
    if(e.key==='Enter'&&!e.isComposing)create.click()
  }
  address.onkeydown=e=>{if(e.key==='Enter')(web?browserHost:connect).click()}

  const errors={
    build:t('Game builds must match.','双方的游戏版本必须一致。'),
    full:t('That room is full.','房间已满。'),
    missing:t('Room unavailable or membership expired.','房间已关闭或成员资格已过期。'),
    name:t('That name is taken. Choose another name.','房间内已有人使用此昵称，请更换。'),
    stale:t('The roster changed. Check the players and try again.','成员或房主有变化，请查看后重试。'),
    busy:t('Directory busy. Try again shortly.','目录繁忙，请稍后重试。'),
    invalid:t('Check the player and room names.','请检查昵称和房间名称。'),
    member:t('Already in a room.','已加入房间。')
  }
  let origin=loopback,manual=false,room,online=false,pending=false,closed=false,joining=false,timer,controller,previous
  let preset,connection,playing=false,cloud,hostIP,webIP,search=true
  view.back=()=>{
    if(connection)connection.close()
    else send('leave')
  }
  async function join(id) {
    if (!name.value.trim()) {
      error.textContent=t('Enter a player name.','请输入昵称。')
      return name.focus()
    }
    nickname=name.value.trim()
    if(profile && !preset) {
      try {
        const {duelPreset}=await import('./online-duel.mjs')
        preset=await duelPreset(game,profile)
      } catch {
        error.textContent=t('Game setup failed.','游戏配置失败。')
        return
      }
    }
    const version=preset?{build:preset.config.build}:{}
    if (id) send('join',{...version,name:nickname,room:id})
    else send('create',{...version,...(preset?{capacity:8}:{}),name:nickname,title:roomTitle.value.trim()||suggestion()})
  }
  function reconnect(auto,ip) {
    if (room || pending) return
    try {
      origin=auto?loopback:localOrigin(address.value.trim())
    } catch {
      error.textContent=t('Enter a local IP, e.g. 192.168.1.20','请输入内网 IP，例如 192.168.1.20')
      return
    }
    cloud?.close()
    cloud=null
    webIP=ip
    manual=!auto
    search=auto
    token=newToken()
    hostIP=null
    if(auto&&!ip)address.value=''
    online=false
    previous=undefined
    light.className='light'
    light.textContent=t('Connecting…','连接中…')
    error.textContent=''
    details.open=false
    send('list')
  }
  function controls() {
    lock(!!room || pending)
    close.disabled=!!room && pending
    for (const b of panel.querySelectorAll('button')) {
      if (b!==close) b.disabled=pending || (!online && ![connect,browserHost,automatic,configure,refresh].includes(b)) || b.dataset.full==='true'
    }
    for(const picker of panel.querySelectorAll('.room-choices select,.rules input'))picker.disabled=pending
    name.disabled=roomTitle.disabled=address.disabled=pending
  }
  function showRoom(r) {
    const selected=preset?.select(r.map??preset.config.map,r.count,r.options)
    const me=r.players.find(p=>p.me)
    const membership={room:r.id,revision:r.revision}
    const controls=[button(me.ready?t('Cancel ready','取消准备'):t('Ready up','准备'),
      ()=>send('ready',{...membership,ready:!me.ready}),'action')]
    if(me.host && preset && r.build===preset.config.build && selected.canStart && r.players.every(p=>p.ready))
      controls.unshift(button(t('Start game','开始游戏'),()=>send('start',membership),'action start'))
    view.showRoom(r.title,[...r.players].sort((a,b)=>Number(b.host)-Number(a.host)),controls,selected,
      me.host?player=>send('transfer',{...membership,player}):null,
      me.host&&!r.session?map=>send('map',{...membership,map}):null,
      me.host&&!r.session?options=>send('options',{...membership,options}):null)
  }
  async function connectMatch(r) {
    view.actions.replaceChildren()
    view.announce(t('Connecting to player…','正在连接对方…'))
    let disconnect
    function end(reason) {
      if(playing)return disconnect?.()
      if(closed || room!==r)return
      if(reason!=='left')error.textContent=reason==='map-transfer'?t('Map transfer failed. Check the host map.','地图传输失败，请检查房主地图。'):
        t('Direct connection failed. Check your LAN and try again.','直连失败，请检查局域网后重试。')
      connection=null
      send('leave')
    }
    try {
      const [{duel},{lanTransport}]=await Promise.all([import('./online-duel.mjs'),import('./lan-duel.mjs')])
      if(closed || room!==r || pending)return
      connection=duel(preset.select(r.map??preset.config.map),{transport:lanTransport(r,post,cloud?.takePort,cloud?.hostIP),onRoom:()=>{},onEnd:end,onProgress:view.onProgress,
        onStart(campaign,bind) {
          disconnect=startMatch(campaign,bind)
          playing=true
          dialog.close()
        }
      })
    } catch { end() }
  }
  function render(data) {
    const state=JSON.stringify(data)
    if (state===previous) return
    if (data.room) {
      showRoom(data.room)
      if(!room&&hostIP)view.announce(t('Lobby IP · ','大厅 IP · ')+hostIP)
    }
    else {
      if(room)view.directory(buttons)
      view.listings(data.rooms,join,cloud && data.discovery)
    }
    previous=state
    room=data.room
    details.hidden=!!room
    if(room)details.open=false
  }
  function post(op,fields,options) {
    if(cloud) {
      if(op==='leave') {
        cloud.close()
        cloud=null
        search=true
        return Promise.resolve(Response.json({rooms:[]}))
      }
      return cloud.post(op,fields).then(data=>Response.json(data))
    }
    return request(origin,op,fields,options)
  }
  function request(base,op,fields,options) {
    return fetch(base+'/lan/v1',{method:'POST',headers:{'Content-Type':'application/json'},
      credentials:'omit',referrerPolicy:'no-referrer',redirect:'error',cache:'no-store',
      body:JSON.stringify({game,token,op,...fields}),...options})
  }
  // Only probe known endpoints. Never broadcast player names or scan addresses.
  async function findDirectory(signal) {
    for(const base of webIP?[]:[loopback,multicast]) {
      signal.throwIfAborted()
      const limit=new AbortController()
      const abort=()=>limit.abort()
      const timer=setTimeout(abort,base===loopback?3500:2500)
      signal.addEventListener('abort',abort,{once:true})
      try {
        let target=base
        for(;;) {
          limit.signal.throwIfAborted()
          const response=await request(target,'list',{}, {signal:limit.signal})
          if(!response.ok)throw Error('offline')
          const data=await response.json()
          if(!Array.isArray(data.rooms))throw Error('protocol')
          if(data.initializing) {
            await new Promise(resolve=>setTimeout(resolve,200))
            continue
          }
          if(target===loopback&&data.leader) {
            const next=localOrigin(data.leader)
            if(next===loopback)throw Error('invalid leader')
            signal.throwIfAborted()
            target=next
            token=newToken()
            continue
          }
          signal.throwIfAborted()
          // Older local-only launchers cannot advertise rooms to another computer.
          if(assist && target===loopback && data.address==null && (location.port==='8940'||location.protocol==='https:'))break
          origin=target
          hostIP=data.address
          return Response.json(data)
        }
      } catch {
        signal.throwIfAborted()
      } finally {
        clearTimeout(timer)
        signal.removeEventListener('abort',abort)
      }
    }
    if(!assist||!profile)throw Error('offline')
    light.textContent=t('Finding nearby games…','正在寻找局域网房间…')
    const [{discover},{duelPreset}]=await Promise.all([import('./lan-discovery.mjs'),import('./online-duel.mjs')])
    preset??=await duelPreset(game,profile)
    signal.throwIfAborted()
    const service=await discover(game,preset.config.build,signal,webIP,remember.checked)
    if(signal.aborted){service.close();signal.throwIfAborted()}
    cloud=service
    if(!webIP&&service.allowStun)view.announce(t(
      'If LAN checks fail, peers sharing your public exit may see your public IP via STUN. Only join trusted rooms.',
      '局域网验证失败时，STUN 可能向同一公网出口的玩家提供你的公网地址。请只加入可信房间。'))
    return post('list',{})
  }
  async function send(op,fields) {
    if (closed || pending) return
    clearTimeout(timer)
    controller?.abort()
    const current=controller=new AbortController()
    const searching=search && !manual && !room && op==='list'
    const timeout=setTimeout(()=>current.abort(),searching?15000:4500)
    pending=op!=='list'
    joining=op==='join' || op==='create'
    if (pending && op!=='leave') error.textContent=''
    controls()
    let delay=1500
    try {
      const response=searching?await findDirectory(current.signal):
        await post(op,fields,{signal:current.signal,keepalive:joining})
      if (response.status===403) throw Error('origin')
      const data=await response.json()
      if (closed || current!==controller) return
      if(op==='join'&&typeof data.paired==='boolean'){
        view.announce(data.paired?t('Web host paired.','已配对网页房主。'):t('Joined without saving this host.','已加入，未能保存此房主。'))
        details.querySelector('.forget-hosts').hidden=!pairedCount()
      }
      if (data.error && op==='leave')throw Error('leave')
      if (data.error) {
        if(op==='options')previous=undefined
        error.textContent=errors[data.error]||errors.invalid
        delay=op==='list'?4000:100
        return
      }
      if (!response.ok) throw Error('offline')
      if (!online) error.textContent=''
      if(searching)search=false
      if(op==='leave'&&search){
        render(data)
        online=false
        delay=1
        return
      }
      if(!manual&&!room&&op==='list'&&origin===loopback&&data.leader){
        search=true
        online=false
        delay=1
        return
      }
      if(data.address)hostIP=data.address
      if (room && !data.room && op!=='leave') error.textContent=errors.missing
      render(data)
      online=true
      light.className='light ok'
      light.textContent=cloud&&webIP?t('Web host · ','网页房主 · ')+webIP:cloud?t('LAN · Assisted discovery','局域网 · 云端辅助发现'):manual?t('Direct','直连'):t('Connected','已连接')
    } catch (e) {
      if (current!==controller || closed) return
      if(op==='leave'||(room && op==='list' && !online)) {
        // A lost reply must not trap the player in a stale room on reconnect.
        unregister()
        token=newToken()
        render({rooms:[]})
      }
      online=false
      previous=undefined
      light.className='light error'
      light.textContent=t('Offline','未连接')
      error.textContent=manual?t('Check the host IP and local network permission.','请检查主机 IP 和本地网络权限。'):
        t('Allow local network access or start a download launcher on this LAN.','请允许本地网络访问，或在同一局域网启动下载版。')
      if (!room) {
        cloud?.close()
        cloud=null
        hostIP=null
        search=!manual
        token=newToken()
        view.offline(t('No lobby found. Refresh or use Direct Connect.','未发现大厅，请刷新或使用直接连接。'))
        if(manual)details.open=true
      }
      delay=room?5000:manual?0:8000
    } finally {
      clearTimeout(timeout)
      if (closed && current===controller && joining) unregister()
      if (!closed && current===controller) {
        joining=false
        pending=false
        controls()
        if(room?.session && op!=='leave' && online)connectMatch(room)
        else if (delay) timer=setTimeout(()=>send('list'),delay)
      }
    }
  }
  function unregister() {
    post('leave',{}, {keepalive:true}).catch(()=>{})
  }
  function cleanup() {
    if (closed) return
    closed=true
    cloud?.close()
    if(!playing)connection?.close()
    clearTimeout(timer)
    // Finish admission first so a late join cannot arrive after leave.
    if (!joining) {
      controller?.abort()
      if (room) unregister()
    }
  }
  send('list')
  return cleanup
}
