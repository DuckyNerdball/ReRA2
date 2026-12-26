import {lobbyCSS} from './lobby.mjs'
import {listRooms} from './online-room.mjs'
import {duel,duelPreset} from './online-duel.mjs'
import {maps} from './battle-maps.mjs'

function el(tag,cls,...children) {
  const node=document.createElement(tag)
  node.className=cls
  node.append(...children)
  return node
}
const row=(...nodes)=>el('div','row',...nodes)
function button(cls,label,action) {
  const node=el('button',cls,label)
  node.type='button'
  node.onclick=action
  return node
}

export function openInternet(game,profile,language,start) {
  const t=(en,zh)=>language==='zh-CN'?zh:en
  const title=t('Internet lobby','网际大厅')
  const status=el('span','light')
  status.setAttribute('aria-live','polite')
  const name=el('input','')
  name.value='Player_'+crypto.randomUUID().slice(0,5)
  name.maxLength=20
  name.autocomplete='off'
  const label=el('label','',t('Player name','玩家昵称'),name)
  const error=el('div','error')
  error.setAttribute('role','alert')
  const list=el('div','box')
  const refresh=button('refresh',t('Refresh','刷新'),load)
  const create=button('create action',t('Create room','创建房间'),()=>join())
  const rooms=el('div','stack',el('div','row bottom',label,create),
    row(el('strong','',t('Rooms','房间列表')),refresh),list)
  const preview=el('img','')
  preview.alt=''
  preview.src='./map-previews/'+game+'/0.png'
  const map=row(preview,el('div','grow',el('strong','',maps[game][0].name),
    el('div','hint',t('Battle · Speed 4 · $10,000','作战 · 速度 4 · 资金 10,000'))))
  const room=el('div','stack')
  room.hidden=true
  const notice=t('Two-player preview. Only vehicle movement and MCV deployment are synchronized. Other orders can end the session.',
    '双人测试仅同步车辆移动和基地车展开，其他指令可能中断对局。')
  const back=button('back',t('Close','关闭'),()=>dialog.close())
  const heading=row(el('div','',el('div','game',game==='ra2'?'Red Alert 2':'Yuri’s Revenge'),el('h2','',title)),status)
  const dialog=el('dialog','lobby internet',el('style','',lobbyCSS+`
    .internet img{width:7rem;height:4.5rem;object-fit:contain;background:#080b10}
    .internet .box{max-height:30vh;overflow:auto}
    .internet .box button{min-width:5rem}
    .internet .stack[hidden]{display:none}
  `),el('div','body',heading,map,error,rooms,room,el('div','row foot',el('span','hint',notice),back)))
  dialog.lang=language
  dialog.dataset.game=game
  dialog.setAttribute('aria-label',title)
  let preset,client,request,timer,deadline,playing=false,disconnect
  function cancel() {
    clearTimeout(timer)
    request?.abort()
  }
  async function load() {
    cancel()
    if(!dialog.open||client)return
    request=new AbortController()
    const {signal}=request
    const timeout=setTimeout(()=>request?.signal===signal&&request.abort(),8000)
    refresh.disabled=true
    try {
      preset??=await duelPreset(game,profile)
      if(signal.aborted)return
      const rows=await listRooms(game,preset.config.build,signal)
      if(request.signal!==signal || !dialog.open || client)return
      list.replaceChildren()
      for(const item of rows) {
        if(item.map!==preset.config.map||item.game!==game||item.build!==preset.config.build)continue
        const joinButton=button('join',t('Join','加入'),()=>join(item.session))
        joinButton.disabled=item.count!==1
        list.append(row(el('strong','grow',item.host),el('span','seat',item.count+' / 2'),joinButton))
      }
      if(!list.childElementCount)list.append(el('div','empty',t('No rooms yet','暂无房间')))
      status.textContent=t('Connected','已连接')
      create.disabled=false
    } catch {
      if(request.signal!==signal||!dialog.open||client)return
      create.disabled=true
      list.replaceChildren(el('div','empty',t('Directory unavailable. Check the server and retry.','大厅服务暂不可用，请检查服务器后重试。')))
      status.textContent=t('Offline','未连接')
    } finally {
      clearTimeout(timeout)
      if(request.signal===signal && dialog.open && !client) {
        refresh.disabled=false
        timer=setTimeout(load,6000)
      }
    }
  }
  function join(session) {
    error.textContent=''
    const player=name.value.trim()
    if(!/^[A-Za-z0-9_-]{1,20}$/.test(player)){
      error.textContent=t('Use letters A–Z, numbers, _ or - for the name.','昵称请使用英文字母、数字、下划线或短横线。')
      name.focus()
      return
    }
    cancel()
    list.replaceChildren()
    rooms.hidden=true
    room.hidden=false
    room.replaceChildren()
    status.textContent=t('Connecting…','连接中…')
    function ended(reason) {
      clearTimeout(deadline)
      client=undefined
      if(playing) {
        if(reason!=='left')disconnect?.()
        return
      }
      if(!dialog.open)return
      rooms.hidden=false
      room.hidden=true
      if(reason!=='left')error.textContent=t('Connection ended. Check the roster or try another name.','连接已断开，请检查房间或更换昵称后重试。')
      load()
    }
    try {
      client=duel(preset,{name:player,session,onEnd:ended,
        openPeer:location.hostname==='127.0.0.1'?()=>new RTCPeerConnection({iceServers:[]}):undefined,
        onRoom(m){
          clearTimeout(deadline)
          const linking=m.op==='start'
          status.textContent=linking?t('Linking…','正在建立直连…'):t('In room','房间内')
          const seats=el('div','box')
          for(const [i,p] of m.players.entries())seats.append(row(
            el('span','seat',i?t('Guest','客人'):t('Host','房主')),
            el('strong','grow',p.name+(i===m.seat?t(' (you)','（你）'):'')),
            el('span',p.ready?'ok':'hint',p.ready?t('Ready','已准备'):t('Not ready','未准备'))))
          if(m.players.length===1)seats.append(el('div','empty',t('Waiting for a player…','等待玩家加入…')))
          const controls=row(button('leave',t('Leave','离开房间'),()=>client.close()))
          if(!linking) {
            const ready=m.players[m.seat].ready
            controls.append(button('ready',ready?t('Cancel ready','取消准备'):t('Ready','准备'),()=>client.ready(!ready)))
            if(m.seat===0) {
              const launch=button('start action',t('Start','开始'),()=>client.start())
              launch.disabled=m.players.length!==2||!m.players.every(p=>p.ready)
              controls.append(launch)
            }
          } else deadline=setTimeout(()=>client?.close(),30000)
          room.replaceChildren(seats,controls)
        },
        onStart(campaign,bind){
          if(!dialog.open)return client.close()
          clearTimeout(deadline)
          playing=true
          dialog.close()
          disconnect=start(campaign,bind)
        }
      })
      deadline=setTimeout(()=>client?.close(),12000)
    } catch { ended('failed') }
  }
  dialog.onclose=()=>{
    cancel()
    clearTimeout(deadline)
    if(!playing)client?.close()
    dialog.remove()
  }
  create.disabled=true
  status.textContent=t('Connecting…','连接中…')
  document.body.append(dialog)
  dialog.showModal()
  load()
  return dialog
}
