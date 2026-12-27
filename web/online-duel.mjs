import {maps,modes} from './battle-maps.mjs'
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
    players:[{country:0,color:2},{country:3,color:1,ai:1}]}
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
      .map(mode=>({id,name:m.name,mode,capacity:Number(m.players)})))
    : maps[game].flatMap(m=>modes.filter(([mode,,,tag])=>m.tags.includes(tag) && (mode!==9 || game==='yuri'))
      .map(([mode,label])=>({...m,mode,label})))
  const build=await hash(['duel-3',identity,rules,catalog.map(m=>[m.id,m.name,m.mode])])
  const choices=new Map(await Promise.all(catalog.map(async m=>[await hash([build,m.id,m.mode]),m])))
  const store=profile.mapStore
  const customKey=(digest,mode)=>hash([build,'custom',digest,mode])
  if(store){
    for(const row of await listMaps(store,game==='mental-omega'?'mo':game)){
      if(row.min>2)continue
      for(const mode of customModes(game,row)){
        const {digest,path}=row
        choices.set(await customKey(digest,mode),{id:digest,name:row.name||path,mode,custom:{path,digest}})
      }
    }
  }
  function select(map) {
    const item=choices.get(map)
    if(!/^[a-f0-9]{64}$/.test(map))throw Error('Invalid battle map')
    const selected=item?{...campaign,map:item.id,name:item.name,mode:item.mode}:
      {...campaign,map,pendingMap:true}
    if(item?.custom)selected.custom=item.custom
    if(game==='mental-omega' && /^(Co-Op|Challenge) /.test(item?.mode))selected.units=0
    return {game,seeds,campaign:selected,choices,select,store,customKey,
      config:{game,build,map,rules,mods:[],seed:seeds[1],first:1,delay:1}}
  }
  return select(await hash([build,campaign.map,campaign.mode]))
}

export function duel(preset,{onlineOrigin,session,name,onRoom,onStart,onEnd,onProgress,openPeer,transport=onlineRoom}) {
  const {game,seeds,config}=preset
  let match,sync,transfer,closed=false
  function close(reason) {
    if(closed)return
    closed=true
    transfer?.close()
    match?.close()
    sync?.stop()
    client.close()
    onEnd(reason)
  }
  const client=transport({...config,onlineOrigin,name,session,openPeer,capacity:2,
    onEnd:close,onState:(state,seat)=>(transfer??match)?.state(state,seat),
    receive:(bytes,seat)=>(transfer??match).receive(bytes,seat),
    // No verified checkpoint for an in-progress simulation yet.
    checkpoint:()=>{
      if(sync)throw Error('No live state digest')
      return {frame:0,hash:config.rules}
    },
    onRoom(room) {
      if(room.players.length>2)return close('room-mismatch')
      const selected=preset.select(room.map)
      const {campaign}=selected
      onRoom(room,selected)
      if(room.op!=='start')return
      if(!room.seat && campaign.pendingMap)return close('map-transfer')
      const players=room.players.map(p=>p.name)
      match=matchSession(room,{...selected.config,players},{
        send:client.send,apply:batch=>sync.apply(batch),onError:()=>close('sync-error'),
        onStart:()=>onStart(campaign,signal=>{
          signal.throwIfAborted()
          signal.addEventListener('abort',()=>close('left'),{once:true})
          sync=lockstep({game:game==='mental-omega'?'yuri':game,scripted:game==='mental-omega' && /^(Co-Op|Challenge) /.test(campaign.mode),seat:room.seat,seeds,signal,submit:match.submit,
            validTarget:(_,op,target)=>op==='deploy'?target===0:
              op==='move'&&Number.isInteger(target)&&target>=0&&target<512000&&target%1000<512})
          return sync
        })
      })
      if(campaign.custom || campaign.pendingMap){
        // Hold the lockstep room/ready handshake until both snapshots agree.
        transfer=transferMap({game,seat:room.seat,campaign,store:selected.store,send:client.send,
          key:async(digest,mode)=>await selected.customKey(digest,mode)===room.map,
          onError:close,onProgress,onDone(){
            transfer=null
            delete campaign.map
            delete campaign.pendingMap
            match.state('open',1-room.seat)
          }})
      }
    }
  })
  return {ready:client.ready,selectMap:client.selectMap,start:client.start,close:()=>close('left')}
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
