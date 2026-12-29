import {listRooms} from './online-room.mjs'
import {duel,duelPreset} from './online-duel.mjs'

function button(cls,label,action) {
  const node=document.createElement('button')
  node.className=cls
  node.textContent=label
  node.type='button'
  node.onclick=action
  return node
}

function connectionError(reason,linking,t) {
  if(reason==='map-transfer')return t('Map transfer failed. Check the host map.','地图传输失败，请检查房主地图。')
  if(reason==='relay-budget')
    return t('Relay paused at the 800 GB limit. Try a direct connection.','中继用量已达 800 GB，服务暂停。请尝试直连。')
  if(reason==='relay-denied'||reason==='invalid-relay')
    return t('Direct connection failed. The relay is unavailable.','玩家之间无法直连，中继服务暂不可用。')
  if(reason==='relay-timeout'||reason==='relay-failed')
    return t('Direct and relay connections failed. Check your network and try again.','直连和中继连接均失败，请检查网络后重试。')
  if(linking)return t('Could not connect to all players. Check your network and try again.','未能连接所有玩家，请检查网络后重试。')
  if(reason==='room-rejected')return t('Room request rejected. Check the roster or try another name.','房间请求被拒绝，请检查房间或更换昵称后重试。')
  return t('Room connection lost. Please reconnect.','房间连接已断开，请重新连接。')
}

export function mountInternet({dialog,light:status,lock,game,profile,t,startMatch,view}) {
  // The standalone development server only serves static files.
  const onlineOrigin=profile.onlineOrigin??(/^(127\.0\.0\.1|localhost)$/.test(location.hostname) && ['8940','8941'].includes(location.port)?
    'https://rera2-online.xingbizhou.workers.dev':location.origin)
  const localPreview=new URL(onlineOrigin).hostname==='127.0.0.1'
  let closed=false
  const {name,error}=view
  name.value='Player_'+crypto.randomUUID().slice(0,5)
  const refresh=button('refresh',t('Refresh','刷新'),load)
  const create=button('create action',t('Create room','创建房间'),()=>join())
  name.onkeydown=e=>{if(e.key==='Enter'&&!e.isComposing)create.click()}
  view.directory([create,refresh])
  view.back=()=>client?.close()
  let preset,client,request,timer,deadline,playing=false,disconnect
  function cancel() {
    clearTimeout(timer)
    request?.abort()
  }
  async function load() {
    cancel()
    if(closed||!dialog.open||client)return
    request=new AbortController()
    const {signal}=request
    const timeout=setTimeout(()=>request?.signal===signal&&request.abort(),8000)
    refresh.disabled=true
    try {
      preset??=await duelPreset(game,profile)
      if(signal.aborted)return
      const rows=await listRooms(game,preset.config.build,signal,onlineOrigin)
      if(request.signal!==signal || closed||!dialog.open || client)return
      view.listings(rows.filter(item=>/^[a-f0-9]{64}$/.test(item.map) && item.game===game && item.build===preset.config.build)
        .map(item=>({id:item.session,host:item.host,title:item.host+t('’s Game','的房间'),count:item.count,capacity:8})),join)
      status.className='light ok'
      status.textContent=t('Connected','已连接')
      create.disabled=false
    } catch {
      if(request.signal!==signal||closed||!dialog.open||client)return
      create.disabled=true
      view.offline(localPreview?
        t('Start the local lobby and refresh.','请启动本机大厅后刷新。')+' '+onlineOrigin:
        t('Directory unavailable. Check the server and retry.','大厅服务暂不可用，请检查服务器后重试。'))
      status.className='light error'
      status.textContent=t('Offline','未连接')
    } finally {
      clearTimeout(timeout)
      if(request.signal===signal && !closed && dialog.open && !client) {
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
    lock(true)
    view.enter(session?t('Joining room…','正在加入房间…'):t('Creating room…','正在创建房间…'),preset.campaign)
    status.className='light'
    status.textContent=t('Connecting…','连接中…')
    let linking=false
    function ended(reason) {
      clearTimeout(deadline)
      client=undefined
      if(playing) {
        if(reason!=='left')disconnect?.()
        return
      }
      if(closed||!dialog.open)return
      lock(false)
      view.directory([create,refresh])
      if(reason!=='left')error.textContent=connectionError(reason,linking,t)
      load()
    }
    try {
      client=duel(preset,{onlineOrigin,name:player,session,onEnd:ended,onProgress:view.onProgress,
        openPeer:localPreview?()=>new RTCPeerConnection({iceServers:[]}):undefined,
        onRoom(m,selected){
          clearTimeout(deadline)
          linking=m.op==='start'
          status.className='light ok'
          status.textContent=linking?t('Linking…','正在建立直连…'):t('In room','房间内')
          const controls=[]
          if(!linking) {
            const ready=m.players[m.seat].ready
            controls.unshift(button('ready',ready?t('Cancel ready','取消准备'):t('Ready','准备'),()=>client.ready(!ready)))
            if(m.seat===0) {
              const launch=button('start action',t('Start','开始'),()=>client.start())
              launch.disabled=!selected.canStart||!m.players.every(p=>p.ready)
              controls.unshift(launch)
            }
          } else deadline=setTimeout(()=>client?.close(),selected.campaign.custom||selected.campaign.pendingMap?100000:30000)
          view.showRoom(m.players[0].name+t('’s Game','的房间'),
            m.players.map((p,i)=>({...p,me:i===m.seat,host:i===0})),controls,selected,null,!linking && m.seat===0?map=>client.selectMap(map):null,
            !linking && m.seat===0?options=>client.setOptions(options):null)
        },
        onStart(campaign,bind){
          if(closed||!dialog.open)return client.close()
          clearTimeout(deadline)
          playing=true
          dialog.close()
          disconnect=startMatch(campaign,bind)
        }
      })
      deadline=setTimeout(()=>client?.close(),12000)
    } catch { ended('failed') }
  }
  create.disabled=true
  load()
  return ()=>{
    closed=true
    cancel()
    clearTimeout(deadline)
    if(!playing)client?.close()
  }
}
