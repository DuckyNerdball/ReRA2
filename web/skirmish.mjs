import {recipe} from './random-map.mjs'
import {maps,modes} from './battle-maps.mjs'

export function skirmishRequest(game,options,custom) {
  const {mode=1,speed=4,credits,units,players,shortGame,crates,superWeapons,redeploy}=options
  const fallback=game==='ra2'?1:23
  const map=custom?fallback:options.map
  const random=options.random && recipe(options.random)
  if(!!custom!==!!options.custom || (custom && (random || options.map!==undefined)))throw Error('Invalid custom map')
  if((random||custom) && (!Object.hasOwn(maps,game) || (random && mode!==1) || (mode===9 && game!=='yuri') || map!==fallback))throw Error('Invalid local map')
  const entry=random||custom?{capacity:custom?.max??random.players,tags:custom?.tags??['standard']}:Object.hasOwn(maps,game) && maps[game].find(m=>m.id===map)
  const range=(n,max)=>Number.isInteger(n) && n>=0 && n<=max
  const type=modes.find(([id])=>id===mode)
  if (!entry || !type || !entry.tags.includes(type[3]) || !range(speed,6) || !range(credits,10000) || credits<5000 || credits%500 ||
      !range(units,10) || ![shortGame,crates,superWeapons,redeploy].every(v=>typeof v==='boolean') ||
      !Array.isArray(players) || players.length<(custom?.min??2) || players.length>entry.capacity)
    throw Error('Invalid match rules')
  const colors=new Set()
  const starts=new Set()
  const roster=Array.from(players,({country,color,ai,team=-1,position=-1},i)=>{
    if(!range(country,game==='ra2'?8:9) || !range(color,7) || colors.has(color) || (i && !range(ai,2)))
      throw Error('Invalid roster')
    if(team!==-1 && (game!=='yuri' || mode===2 || !range(team,3))) throw Error('Invalid team')
    if(position!==-1) {
      if(game!=='yuri' || !range(position,entry.capacity-1) || starts.has(position)) throw Error('Invalid start')
      starts.add(position)
    }
    colors.add(color)
    return {country,color,team,position,ai:i?ai:undefined}
  })
  if(roster[0].team!==-1 && roster.every(p=>p.team===roster[0].team)) throw Error('No opponent')
  return {game,kind:'skirmish',map,random,custom:options.custom,mode,speed,credits,units,players:roster,shortGame,crates,superWeapons,redeploy}
}

// SessionClass fields for the two pinned programs. Populate both the active
// rules and the saved match options before native player registration.
export function configureMatch(x,mem,get,put,match) {
  const ra2=match.game==='ra2'
  const s=ra2?0xa3d298:0xa8b238, saved=ra2?0xa3d3d4:0xa8b3c4
  const table=ra2?0xa3d8dc:0xa8b8cc
  const {map,mode,credits,units,speed,players,shortGame,crates,superWeapons,redeploy}=match
  if (get(s)!==5 || (match.omega?0:map)>=get(table+12)) throw Error("Map catalog mismatch")
  const row=get(get(table)+(match.omega?0:map)*4)
  const name=match.omega?new TextEncoder().encode('SPAWNMAP.INI\0'):match.random||match.custom?new TextEncoder().encode('RANDOM01.MAP\0'):mem.slice(row+88,mem.indexOf(0,row+88)+1)
  if (name.length<2 || name.length>256) throw Error('Unknown map')
  mem.set(name,table+20)
  mem.set(name,get(s-8)+(ra2?0x83c:0x125c))
  for (const [i,offset,value] of [[0,24,mode],[4,28,match.omega?0:map],[8,48,6-speed],[12,36,credits],[16,56,units]]) {
    put(s+offset,value)
    put(saved+i,value)
  }
  put(ra2?0xa40b18:0xa8eb60,6-speed)
  const flags=[shortGame,superWeapons,true,redeploy,crates]
  flags.forEach((value,i)=>{
    mem[s+[42,43,44,ra2?168:232,41][i]]=mem[saved+20+i]=Number(value)
  })
  mem[s+40]=1
  mem[s+52]=mem[s+(ra2?165:229)]=mem[s+(ra2?167:231)]=0
  put(s+60,players.length-1)
  for(let i=0;i<8;i++) {
    const p=players[i+1]
    put(s+68+i*4,p?.ai??-1)
    put(s+100+i*4,p?.country??-1)
    put(s+132+i*4,p?.color??-1)
    if(!ra2) {
      put(s+164+i*4,p?.position??-1)
      put(s+196+i*4,p?.team??-1)
    }
  }
  // Native registration copies these into player +0x4b (country) and +0x53 (color).
  put(ra2?0xa3d3bc:0xa8b3ac,players[0].country)
  put(ra2?0xa3d3b4:0xa8b394,players[0].color)
  x.enterGuest(ra2?0x5c34d0:0x5e2f80,1)
  put(x.stack(),0x20514)
}
