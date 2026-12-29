import {roomRanges,validOptions} from './room-options.mjs'
import {maps,modes,seatColors} from './battle-maps.mjs'
import {onlineRoom} from './online-room.mjs'
import {matchSession} from './match-session.mjs'
import {lockstep} from './lockstep.mjs'
import {listMaps,customModes} from './maps.mjs'
import {transferMap} from './map-transfer.mjs'

async function hash(value) {
  const bytes=new TextEncoder().encode(JSON.stringify(value))
  const digest=await crypto.subtle.digest('SHA-256',bytes)
  return Array.from(new Uint8Array(digest),b=>b.toString(16).padStart(2,'0')).join('')
}

// Only a digest goes to the directory. Custom maps never change the build ID.
export async function duelPreset(game,profile) {
  if(!['ra2','yuri','mental-omega'].includes(game))throw Error('Unsupported game')
  const campaign={game,kind:'skirmish',map:0,mode:1,speed:4,credits:10000,units:10,
    shortGame:true,crates:false,superWeapons:false,redeploy:true,
    players:seatColors.map((color,i)=>i?{country:3,color,ai:1}:{country:0,color})}
  let identity=profile.saves.build
  if(game==='mental-omega'){
    if(!profile.omega)throw Error('Missing Ares extension')
    const selected=profile.catalog.maps.findIndex(m=>m.name==='(2) Action Reaction' && m.modes.includes('Standard'))
    if(selected<0)throw Error('Missing MO duel map')
    Object.assign(campaign,{map:selected,name:profile.catalog.maps[selected].name,mode:'Standard',units:5,online:true})
    for(const player of campaign.players)Object.assign(player,{team:-1,position:-1})
    const response=await fetch('./omega/checksums.json')
    if(!response.ok)throw Error('Missing MO manifest')
    identity=await hash([identity,profile.saves.content,await response.json()])
  }
  const seeds=game==='ra2'?[32264,65989]:[31183,66844]
  const rules=await hash([campaign,seeds])
  const catalog=game==='mental-omega'
    ? profile.catalog.maps.flatMap((m,id)=>m.modes.filter(mode=>mode!=='Tournament 2v2')
      .map(mode=>({id,name:m.name,mode,capacity:Number(m.players),min:Number(m.min??(mode.startsWith('Co-Op ')?2:1))})))
    : maps[game].flatMap(m=>modes.filter(([mode,,,tag])=>m.tags.includes(tag) && (mode!==9 || game==='yuri'))
      .map(([mode,label])=>({...m,mode,label})))
  const build=await hash(['duel-10',identity,rules,catalog.map(m=>[m.id,m.name,m.mode])])
  const choices=new Map(await Promise.all(catalog.map(async m=>[await hash([build,m.id,m.mode]),m])))
  const store=profile.mapStore
  const customKey=(digest,mode)=>hash([build,'custom',digest,mode])
  if(store){
    for(const row of await listMaps(store,game==='mental-omega'?'mo':game)){
      for(const mode of customModes(game,row)){
        const {digest,path}=row
        choices.set(await customKey(digest,mode),{id:digest,name:row.name||path,mode,min:row.min,capacity:row.max,custom:{path,digest}})
      }
    }
  }
  const {speed,credits,units,shortGame,redeploy,crates,superWeapons}=campaign
  const defaults={speed,credits,units,shortGame,redeploy,crates,superWeapons}
  function select(map,count=2,options=defaults) {
    if(!validOptions(game,options))throw Error('Invalid room options')
    const item=choices.get(map)
    if(!/^[a-f0-9]{64}$/.test(map))throw Error('Invalid battle map')
    const selected=item?{...campaign,map:item.id,name:item.name,mode:item.mode}:
      {...campaign,map,pendingMap:true}
    Object.assign(selected,options)
    selected.players=campaign.players.slice(0,count)
    const min=item?.min??2,max=item?.capacity??8
    if(item?.custom)selected.custom=item.custom
    const fixedUnits=game==='mental-omega' && /^(Co-Op|Challenge) /.test(item?.mode)
    if(fixedUnits)selected.units=0
    return {game,seeds,campaign:selected,ranges:roomRanges(game),fixedUnits,choices,select,store,customKey,min,max,canStart:!!item&&count>=min&&count<=max,
      config:{game,build,map,rules,options,mods:[],seed:seeds[1],first:1,delay:4}}
  }
  return select(await hash([build,campaign.map,campaign.mode]))
}

export function duel(preset,{onlineOrigin,session,name,onRoom,onStart,onEnd,onProgress,openPeer,transport=onlineRoom}) {
  const {game,seeds,config}=preset
  let match,sync,closed=false
  const transfers=new Map()
  function close(reason) {
    if(closed)return
    closed=true
    for(const transfer of transfers.values())transfer.close()
    match?.close()
    sync?.stop()
    client.close()
    onEnd(reason)
  }
  const client=transport({...config,onlineOrigin,name,session,openPeer,capacity:8,
    onEnd:close,onState(state,seat){
      // A failed relay is a transport error, even while waiting for a map.
      if(['relay-budget','relay-denied','relay-timeout','relay-failed','invalid-relay'].includes(state))return close(state)
      const target=transfers.get(seat)??match
      target?.state(state,seat)
    },
    receive:(bytes,seat)=>(transfers.get(seat)??match).receive(bytes,seat),
    // No verified checkpoint for an in-progress simulation yet.
    checkpoint:()=>{
      if(sync)throw Error('No live state digest')
      return {frame:0,hash:config.rules}
    },
    onRoom(room) {
      const count=room.players.length
      if(count<1||count>8)return close('room-mismatch')
      const selected=preset.select(room.map,count,room.options)
      const {campaign}=selected
      onRoom(room,selected)
      if(room.op!=='start')return
      if(!selected.canStart && (!room.seat||!campaign.pendingMap))return close('room-mismatch')
      const players=room.players.map(p=>p.name)
      let updateLoad
      // Agree on a hard ceiling. Start with the low-latency window and
      // only schedule further ahead if complete batches repeatedly arrive late.
      const delay=count===1?0:room.scope.mode==='lan'?2:selected.config.delay
      const maxDelay=delay?32:0
      match=matchSession(room,{...selected.config,players,delay:maxDelay},{
        send:client.send,apply:batch=>sync.apply(batch),onError:()=>close('sync-error'),
        onLoad:(seat,percent)=>updateLoad?.(seat,percent),
        onStart:()=>onStart(campaign,(signal,progress)=>{
          updateLoad=progress?.multiplayer(room.players.map(p=>p.displayName??p.name),room.seat,match.report)
          signal.throwIfAborted()
          signal.addEventListener('abort',()=>close('left'),{once:true})
          sync=lockstep({game:game==='mental-omega'?'yuri':game,scripted:game==='mental-omega' && /^(Co-Op|Challenge) /.test(campaign.mode),seat:room.seat,count,seeds,signal,delay,maxDelay,submit:match.submit,
            validTarget:(_,op,target)=>op==='deploy'?target===0:
              op==='move'&&Number.isInteger(target)&&target>=0&&target<512000&&target%1000<512})
          sync.paths=client.stats
          return sync
        })
      })
      if(campaign.custom || campaign.pendingMap){
        // Each guest verifies the map on its own ordered host channel.
        const peers=room.seat||count===1?[0]:players.slice(1).map((_,i)=>i+1)
        for(const remote of peers) {
          const snapshot={...campaign}
          transfers.set(remote,transferMap({game,seat:room.seat,remote,count,campaign:snapshot,
            store:selected.store,send:client.send,
            key:async(digest,mode)=>await selected.customKey(digest,mode)===room.map,
            onError:close,onProgress,onDone(){
              transfers.delete(remote)
              Object.assign(campaign,snapshot)
              delete campaign.map
              delete campaign.pendingMap
              match.state('open',remote)
            }}))
        }
      } else if(count===1)queueMicrotask(()=>match.state('open',0))
    }
  })
  return {ready:client.ready,selectMap:client.selectMap,setOptions:client.setOptions,start:client.start,close:()=>close('left')}
}

// Simultaneous seats must not overwrite each other's INI or invalidate
// open file snapshots. Only preferences are shared with the launcher.
export function duelStore(store,campaign) {
  const files=new Map()
  if(campaign?.mapFile){
    const id=campaign.game==='mental-omega'?'mo':campaign.game
    files.set(id+'/'+campaign.custom.path,campaign.mapFile)
  }
  return {
    keys:()=>[...files.keys()],
    get:key=>key==='settings.json'?store.get(key):files.get(key),
    put:(key,blob)=>files.set(key,blob),
    remove:key=>files.delete(key)
  }
}
