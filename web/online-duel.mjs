import {onlineRoom} from './online-room.mjs'
import {matchSession} from './match-session.mjs'
import {lockstep} from './lockstep.mjs'

async function hash(value) {
  const bytes=new TextEncoder().encode(JSON.stringify(value))
  const digest=await crypto.subtle.digest('SHA-256',bytes)
  return Array.from(new Uint8Array(digest),b=>b.toString(16).padStart(2,'0')).join('')
}

// The two fixed spawn configurations verified by the pointer replay.
export async function duelPreset(game,profile) {
  if(!['ra2','yuri'].includes(game))throw Error('Unsupported game')
  const campaign={game,kind:'skirmish',map:0,mode:1,speed:4,credits:10000,units:10,
    shortGame:true,crates:false,superWeapons:false,redeploy:true,
    players:[{country:0,color:2},{country:3,color:1,ai:1}]}
  const seeds=game==='ra2'?[32264,65989]:[31183,66844]
  const rules=await hash([campaign,seeds])
  const map=await hash([profile.saves.content,campaign.map])
  const build=await hash(['duel-1',profile.saves.build,rules])
  return {game,seeds,campaign,config:{game,build,map,rules,mods:[],seed:seeds[1],first:1,delay:1}}
}

export function duel(preset,{session,name,onRoom,onStart,onEnd,openPeer,transport=onlineRoom}) {
  const {game,seeds,campaign,config}=preset
  let match,sync,closed=false
  function close(reason) {
    if(closed)return
    closed=true
    match?.close()
    sync?.stop()
    client.close()
    onEnd(reason)
  }
  const client=transport({...config,name,session,openPeer,capacity:2,
    onEnd:close,onState:(state,seat)=>match?.state(state,seat),
    receive:(bytes,seat)=>match.receive(bytes,seat),
    // No verified checkpoint for an in-progress simulation yet.
    checkpoint:()=>{
      if(sync)throw Error('No live state digest')
      return {frame:0,hash:config.rules}
    },
    onRoom(room) {
      if(room.map!==config.map || room.players.length>2)return close('room-mismatch')
      onRoom(room)
      if(room.op!=='start')return
      const players=room.players.map(p=>p.name)
      match=matchSession(room,{...config,players},{
        send:client.send,apply:batch=>sync.apply(batch),onError:()=>close('sync-error'),
        onStart:()=>onStart(campaign,signal=>{
          signal.throwIfAborted()
          signal.addEventListener('abort',()=>close('left'),{once:true})
          sync=lockstep({game,seat:room.seat,seeds,signal,submit:match.submit,
            validTarget:(_,op,target)=>op==='deploy'?target===0:
              op==='move'&&Number.isInteger(target)&&target>=0&&target<512000&&target%1000<512})
          return sync
        })
      })
    }
  })
  return {ready:client.ready,start:client.start,close:()=>close('left')}
}

// Simultaneous seats must not overwrite each other's INI or invalidate
// open file snapshots. Only preferences are shared with the launcher.
export function duelStore(store) {
  const files=new Map()
  return {
    keys:()=>[...files.keys()],
    get:key=>key==='settings.json'?store.get(key):files.get(key),
    put:(key,blob)=>files.set(key,blob),
    remove:key=>files.delete(key)
  }
}
