// The directory handles membership and signaling only.
const games={ra2:'Red Alert 2',yuri:'Yuri’s Revenge','mental-omega':'Mental Omega'}
let directory='http://127.0.0.1:8942', nickname=''

function localOrigin(value) {
  const url=new URL(value.includes('://')?value:'http://'+value)
  if (!['http:','https:'].includes(url.protocol) || url.username || url.password ||
      url.href!==url.origin+'/' ||
      !/^(?:localhost|[a-z0-9-]+\.local|(?:127|10|192\.168|172\.(?:1[6-9]|2\d|3[01]))\.[\d.]+)$/.test(url.hostname))
    throw Error('address')
  return url.origin
}

export const lobbyCSS=`
dialog.lobby{width:min(38rem,94vw);padding:0;background:linear-gradient(130deg,color-mix(in srgb,var(--accent) 9%,#171b22),#171b22 44%);border-top:3px solid var(--accent);font-size:.96rem}
.lobby .body{padding:clamp(1rem,4vw,1.65rem);display:grid;gap:1rem;min-width:0;grid-template-columns:100%}
.lobby .row{display:flex;align-items:center;gap:.7rem;flex-wrap:wrap;justify-content:space-between}
.lobby h2{margin:.25rem 0 0;font-size:1.75rem}
.lobby .game{color:var(--accent);font-size:.78rem;letter-spacing:.1em;font-weight:750;text-transform:uppercase}
.lobby .light{font-size:.83rem;color:#c9d0db}
.lobby .light::before{content:"";display:inline-block;width:.46rem;height:.46rem;border-radius:50%;margin-right:.45rem;background:currentColor}
.lobby .ok,.lobby .ready{color:#8ae2b2}
.lobby .error{color:#ffb29c}
.lobby .hint,.lobby small{color:#b6bfcb;font-size:.85rem;line-height:1.5;overflow-wrap:anywhere}
.lobby label{margin:0;display:grid;grid-template-columns:100%;gap:.32rem;flex:1 1 10rem;font-size:.88rem;color:#dae0ea}
.lobby input{width:100%;min-width:0;background:#0d1016;font-size:.96rem;color:white;padding:.52rem .7rem}
.lobby .action{background:#e3e7ec;color:#10141b;font-weight:650}
.lobby button.action:enabled:hover{background:#fff}
.lobby .box{background:#080b107d;border:1px solid #ffffff1c;border-radius:6px;padding:.9rem;display:grid;gap:.8rem;grid-template-columns:100%}
.lobby .box>div+div{padding-top:.8rem;border-top:1px solid #ffffff1c}
.lobby .empty{text-align:center;padding:1rem .35rem;color:#b6bfcb}
.lobby .grow{flex:1 1 8rem;overflow-wrap:anywhere;min-width:0}
.lobby .stack{display:grid;gap:.8rem;grid-template-columns:100%}
.lobby .seat{font-size:.8rem;padding:.2rem .5rem;border:1px solid #ffffff26;color:#a7b4c7;border-radius:3px}
.lobby .host{font-size:.76rem;color:var(--accent);margin-left:.45rem;font-weight:650}
.lobby .tag{font-size:.84rem;font-weight:600}
.lobby .bottom{align-items:flex-end}
.lobby details{margin:0}
.lobby summary{font-size:.87rem;color:#c9d0db;overflow-wrap:anywhere}
.lobby details[open] summary{margin-bottom:.65rem}
.lobby .error:empty{display:none}
.lobby .foot{border-top:1px solid #ffffff20;padding-top:1rem}
.lobby .foot .hint{flex:1 1 13rem}
.lobby code{display:block;margin:.4rem 0;color:#e6ebf1}
`

export function openLobby(game,language='en',profile,startMatch,assist=false) {
  if (!Object.hasOwn(games,game)) throw Error('Unknown game')
  const t=(en,zh)=>language==='zh-CN'?zh:en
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
  const token=Array.from(crypto.getRandomValues(new Uint8Array(16)),b=>b.toString(16).padStart(2,'0')).join('')
  const dialog=el('dialog','lobby')
  const title=t('LAN lobby','局域网大厅')
  dialog.lang=language
  dialog.dataset.game=game
  dialog.setAttribute('aria-label',title)
  const light=el('span','light',t('Connecting…','连接中…'))
  light.setAttribute('aria-live','polite')
  const heading=group('row',group('',el('div','game',games[game]),el('h2','',title)),light)
  const player=field(t('Player name','玩家昵称'),'player',nickname||t('Player ','玩家 ')+token.slice(0,4),20)
  const name=player.querySelector('input')
  const titleField=field(t('Room name','房间名称'),'title','',36)
  const roomTitle=titleField.querySelector('input')
  const suggestion=()=>name.value.trim()+t('’s room','的房间')
  name.oninput=()=>{roomTitle.placeholder=suggestion()}
  name.oninput()
  const create=button(t('Create room','创建房间'),()=>join(),'action')
  const count=el('small')
  const list=el('div','box')
  const browser=group('stack',player,group('row',el('strong','',t('Rooms','房间列表')),count),list,
    group('row bottom',titleField,create))
  const roomPanel=el('div','stack')
  roomPanel.hidden=true
  const error=el('div','error')
  error.setAttribute('role','alert')
  const details=el('details')
  const summary=el('summary','',t('Directory settings','目录设置'))
  const server=field(t('LAN directory address','局域网目录地址'),'server',directory,100)
  const address=server.querySelector('input')
  const connect=button(t('Connect','连接'),reconnect)
  const guide=el('div','hint',t('Start the directory on this computer with','在本机启动目录服务'))
  guide.append(el('code','','python3 tools/lan.py'),
    t('For other devices, add ','跨设备时，在服务端加上 '),el('span','','--bind 192.168.1.20'),
    t(' using the host’s actual LAN address. Everyone connects to that address on port 8942. Use a trusted network only.',
      '，换成主机实际内网地址。所有玩家连接该地址的 8942 端口。仅限可信网络。'))
  details.append(summary,group('stack',group('row bottom',server,connect),guide))
  const close=button(t('Close','关闭'),()=>dialog.close())
  const foot=group('row foot',el('span','hint',profile?t(
    'Two players · Fixed map · Vehicle movement and MCV deployment only.',
    '双人固定地图，目前仅支持车辆移动与基地车展开。'):t(
    'Rooms and ready checks only. Matches are not available yet.',
    '目前支持组房和准备，暂不能开始对战。')),close)
  dialog.append(el('style','',lobbyCSS),group('body',heading,error,browser,roomPanel,details,foot))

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
  let origin=directory,room,online=false,pending=false,closed=false,joining=false,timer,controller,previous
  let preset,connection,playing=false,cloud,tried=false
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
    else send('create',{...version,name:nickname,title:roomTitle.value.trim()||suggestion()})
  }
  function reconnect() {
    if (room || pending) return
    try {
      origin=directory=localOrigin(address.value.trim())
    } catch {
      error.textContent=t('Use a local address, e.g. http://192.168.1.20:8942','请输入本地地址，例如 http://192.168.1.20:8942')
      return
    }
    cloud?.close()
    cloud=null
    tried=true
    address.value=origin
    online=false
    previous=undefined
    light.className='light'
    light.textContent=t('Connecting…','连接中…')
    error.textContent=''
    details.open=false
    send('list')
  }
  function controls() {
    for (const b of dialog.querySelectorAll('button')) {
      if (b!==close) b.disabled=pending || (b!==connect && !online) || b.dataset.full==='true'
    }
    name.disabled=roomTitle.disabled=address.disabled=pending
  }
  function showRooms(rooms) {
    count.textContent=String(rooms.length)
    list.replaceChildren()
    if (!rooms.length) list.append(el('div','empty',t('No rooms yet. Create one below.','暂无房间，在下方创建一个吧。')))
    for (const r of rooms) {
      const full=r.count>=r.capacity
      const enter=button(full?t('Full','已满'):t('Join','加入'),()=>join(r.id))
      enter.dataset.full=String(full)
      list.append(group('row',group('grow',el('strong','',r.title),el('div','hint',t('Host · ','房主 · ')+r.host)),
        el('span','seat',r.count+' / '+r.capacity),enter))
    }
  }
  function showRoom(r) {
    const me=r.players.find(p=>p.me)
    const roster=el('div','box')
    const membership={room:r.id,revision:r.revision}
    for (const [i,p] of r.players.entries()) {
      const player=el('strong','grow',p.name+(p.me?t(' (you)','（你）'):''))
      if (p.host) player.append(el('span','host',t('HOST','房主')))
      const row=group('row',el('span','seat','0'+(i+1)),player,
        el('span',p.ready?'tag ready':'hint',p.ready?t('Ready','已准备'):t('Waiting','未准备')))
      if (me.host && !p.me) row.append(button(t('Make host','移交房主'),()=>send('transfer',{...membership,player:p.id})))
      roster.append(row)
    }
    const ready=button(me.ready?t('Cancel ready','取消准备'):t('Ready up','准备'),
      ()=>send('ready',{...membership,ready:!me.ready}),'action')
    const leave=button(t('Leave room','离开房间'),()=>send('leave'))
    roomPanel.replaceChildren(group('row',el('strong','grow',r.title),el('span','seat',r.count+' / '+r.capacity)),roster,
      el('div','hint',t('Everyone must ready up again when players or the host change.','成员或房主变化后，所有玩家需重新准备。')),
      group('row',leave,ready))
    if(me.host && preset && r.build===preset.config.build && r.count===2 && r.players.every(p=>p.ready))
      roomPanel.lastChild.append(button(t('Start game','开始游戏'),()=>send('start',membership),'action start'))
  }
  async function connectMatch(r) {
    roomPanel.replaceChildren(el('div','hint',t('Connecting to player…','正在连接对方…')))
    let disconnect
    function end() {
      if(playing)return disconnect?.()
      if(closed)return
      error.textContent=t('Direct connection failed. Check your LAN and try again.','直连失败，请检查局域网后重试。')
      connection=null
      send('leave')
    }
    try {
      const [{duel},{lanTransport}]=await Promise.all([import('./online-duel.mjs'),import('./lan-duel.mjs')])
      if(closed)return
      connection=duel(preset,{transport:lanTransport(r,post),onRoom:()=>{},onEnd:end,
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
    if (data.room) showRoom(data.room)
    else showRooms(data.rooms)
    previous=state
    room=data.room
    browser.hidden=details.hidden=!!room
    roomPanel.hidden=!room
    close.textContent=room?t('Leave and close','离开并关闭'):t('Close','关闭')
  }
  function post(op,fields,options) {
    if(cloud) {
      if(op==='leave') {
        cloud.close()
        cloud=null
        tried=false
        return Promise.resolve(Response.json({rooms:[]}))
      }
      return cloud.post(op,fields).then(data=>Response.json(data))
    }
    return fetch(origin+'/lan/v1',{method:'POST',headers:{'Content-Type':'application/json'},
      credentials:'omit',referrerPolicy:'no-referrer',redirect:'error',cache:'no-store',
      body:JSON.stringify({game,token,op,...fields}),...options})
  }
  async function send(op,fields) {
    if (closed || pending) return
    clearTimeout(timer)
    controller?.abort()
    const current=controller=new AbortController()
    const timeout=setTimeout(()=>current.abort(),4500)
    pending=op!=='list'
    joining=op==='join' || op==='create'
    if (pending && op!=='leave') error.textContent=''
    controls()
    let delay=1500
    try {
      const response=await post(op,fields,{signal:current.signal,keepalive:joining})
      if (response.status===403) throw Error('origin')
      const data=await response.json()
      if (closed || current!==controller) return
      if (data.error) {
        error.textContent=errors[data.error]||errors.invalid
        delay=op==='list'?4000:100
        return
      }
      if (!response.ok) throw Error('offline')
      if (!online) error.textContent=''
      if(!cloud && op!=='leave')tried=true
      if (room && !data.room && op!=='leave') error.textContent=errors.missing
      render(data)
      online=true
      light.className='light ok'
      light.textContent=cloud?t('LAN · Assisted discovery','局域网 · 云端辅助发现'):t('Connected','已连接')
    } catch (e) {
      if (current!==controller || closed) return
      if(assist && profile && !tried && op==='list' && !room && !current.signal.aborted) {
        tried=true
        clearTimeout(timeout)
        light.textContent=t('Trying assisted discovery…','尝试云端辅助发现…')
        try {
          const [{discover},{duelPreset}]=await Promise.all([import('./lan-discovery.mjs'),import('./online-duel.mjs')])
          preset=await duelPreset(game,profile)
          if(closed||current!==controller)return
          const service=await discover(game,preset.config.build)
          if(closed||current!==controller){service.close();return}
          cloud=service
          delay=1
          return
        } catch {}
      }
      online=false
      previous=undefined
      light.className='light error'
      light.textContent=t('Offline','未连接')
      error.textContent=e.message==='origin'?t('Launcher origin denied. Check --allow-origin.','启动页来源被拒绝，请检查 --allow-origin。'):
        t('Directory unreachable. Check the service and network permissions.','无法访问目录，请检查服务和本地网络权限。')
      if (!room) {
        list.replaceChildren(el('div','empty',t('Waiting for the directory…','等待目录连接…')))
        count.textContent=''
        details.open=true
      }
      // A failed initial probe may be a denied LAN permission. Wait for Connect.
      delay=room?5000:0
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
    window.removeEventListener('pagehide',cleanup)
    dialog.remove()
  }
  window.addEventListener('pagehide',cleanup)
  dialog.onclose=cleanup
  document.body.append(dialog)
  dialog.showModal()
  send('list')
  return dialog
}
