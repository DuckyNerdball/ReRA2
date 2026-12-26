import {spawn} from 'node:child_process'
import {mkdtemp,readFile,rm} from 'node:fs/promises'
import {tmpdir} from 'node:os'
import {join} from 'node:path'

// Runs in an isolated blank Chrome tab. Exchange descriptions in memory.
async function replay(linkURL,protocolURL,onlineURL) {
  const {createLink}=await import(linkURL)
  const {createSession}=await import(protocolURL)
  const check=(ok,msg)=>{if (!ok) throw Error(msg)}
  const until=async test=>{
    for (let i=0;i<500;i++) {
      if (test()) return
      await new Promise(resolve=>setTimeout(resolve,10))
    }
    throw Error('timeout '+test)
  }
  const hash='a'.repeat(64)
  const config={game:'ra2',build:hash,map:hash,rules:hash,mods:[],
    players:['host','one','two'],seed:9,first:0,delay:2}
  const results=[]
  let reference
  for (const mode of ['lan','online']) for (const generation of [1,2]) {
    const session='test-'+mode
    const games=config.players.map((_,i)=>createSession({mode,session,revision:generation},config,i))
    const inbox=games.map(()=>[])
    let waits=0
    function endpoint(local,seat) {
      const peer=new RTCPeerConnection({iceServers:[]})
      const identity={session,seat,generation}
      const link=createLink(peer,identity,(bytes,from)=>inbox[local].push({bytes,from}),
        {high:1024,low:256,onState:s=>{if(s==='waiting') waits++}})
      check(!link.send(new Uint8Array([1])),'early send')
      for (const patch of [{generation:generation-1},{seat:7},{session:'old'}])
        check(!link.accepts({...identity,...patch}),'foreign signal')
      async function describe(other) {
        await peer.setLocalDescription()
        await until(()=>peer.iceGatheringState==='complete')
        check(other.link.accepts({session,seat:local,generation}),'signal')
        await other.peer.setRemoteDescription(peer.localDescription)
      }
      return {peer,link,describe}
    }
    const pairs=await Promise.all([1,2].map(async seat=>{
      const host=endpoint(0,seat),player=endpoint(seat,0)
      await host.describe(player)
      await player.describe(host)
      return [host.link,player.link]
    }))
    const links=pairs.flat()
    await until(()=>links.every(link=>link.state==='open'))
    async function write(link,bytes) {
      while (!link.send(bytes)) await until(()=>link.state==='open')
    }
    async function read(i) {
      await until(()=>inbox[i].length)
      const {bytes,from}=inbox[i].shift()
      return games[i].receive(bytes,from)
    }
    async function broadcast(bytes) {
      const body=games[0].receive(bytes,0)
      await Promise.all(pairs.map(([link])=>write(link,bytes)))
      return body
    }
    await broadcast(games[0].send('room',config))
    games[0].send('ready',config)
    for (const i of [1,2]) {
      await read(i)
      await write(pairs[i-1][1],games[i].send('ready',config))
      await read(0)
    }
    await broadcast(games[0].send('start',config))
    await Promise.all([read(1),read(2)])
    for (let frame=0;frame<48;frame++) {
      for (const i of [2,0,1]) {
        const commands=i===0?[]:[{op:'move',unit:i,target:frame}]
        const msg=games[i].send('input',{frame,seq:frame,commands})
        if (!i) games[0].receive(msg,0)
        else await write(pairs[i-1][1],msg)
      }
    }
    for (let n=0;n<96;n++) await read(0)
    const history=[]
    for (let n=0;n<48;n++) history.push(await broadcast(games[0].batch()))
    const expected=JSON.stringify(history)
    for (const i of [1,2]) {
      const actual=[]
      for (let n=0;n<48;n++) actual.push(await read(i))
      check(JSON.stringify(actual)===expected,'different replay')
    }
    check(waits>0 && (!reference || reference===expected),'pressure or rebuild')
    reference=expected
    pairs[0][1].close()
    await until(()=>pairs[0][0].state==='closed')
    check(pairs[1].every(link=>link.state==='open'),'unrelated link')
    for (const link of links) link.close()
    for (const game of games) game.close()
    results.push({mode,generation,frames:history.length,waits})
  }
  const {onlineLink}=await import(onlineURL)
  const scope={mode:'online',session:'local-test',revision:2}
  const live=[],received=[],paths=[]
  for (const other of [1,2]) {
    const pair={}
    for (const local of [0,other]) {
      const seat=local===0?other:0
      pair[local]=onlineLink({scope,local,seat,eligible:()=>true,
        openPeer(config) {
          check(config.iceServers.length===1&&config.iceServers[0].urls.startsWith('stun:'),'unexpected TURN')
          return new RTCPeerConnection({iceServers:[]})
        },
        signal:m=>pair[seat].handle({...m,session:scope.session,seat:local}),
        receive:(bytes,from)=>received.push([local,from,...bytes])})
      live.push(pair[local])
    }
  }
  await until(()=>live.every(l=>l.state==='open'))
  live.forEach((l,i)=>check(l.send(Uint8Array.of(i)),'send'))
  await until(()=>received.length===4)
  check(JSON.stringify(received.sort())==='[[0,1,1],[0,2,3],[1,0,0],[2,0,2]]','seat')
  for(const link of live) {
    const stats=await link.stats()
    check(stats.localType==='host'&&stats.remoteType==='host','loopback route')
    paths.push([stats.localType,stats.remoteType])
  }
  for(const link of live)link.close()
  return {browser:navigator.userAgent,results,paths}
}

// Use Chrome's stdio pipe so the test needs no listening server or debugger port.
async function moduleURL(name) {
  const bytes=await readFile(new URL('../web/'+name+'.mjs',import.meta.url))
  return 'data:text/javascript;base64,'+bytes.toString('base64')
}
const args=await Promise.all(['data-channel','protocol'].map(moduleURL))
const online=await readFile(new URL('../web/online-link.mjs',import.meta.url),'utf8')
args.push('data:text/javascript;base64,'+Buffer.from(online.replace('./data-channel.mjs',args[0]).replace('./protocol.mjs',args[1])).toString('base64'))
const profile=await mkdtemp(join(tmpdir(),'w1-'))
const chrome=spawn(process.env.CHROME ?? '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
  ['--headless=new','--disable-background-networking','--no-first-run','--remote-debugging-pipe',
   '--user-data-dir='+profile,'about:blank'],{stdio:['ignore','ignore','ignore','pipe','pipe']})
const done=new Promise(resolve=>chrome.once('close',resolve))
chrome.on('error',error=>console.error(error.message))
const timer=setTimeout(()=>chrome.kill(),45000)
const stream=chrome.stdio[4].setEncoding('utf8')[Symbol.asyncIterator]()
let id=0,buffer=''
async function call(method,params={},sessionId) {
  chrome.stdio[3].write(JSON.stringify({id:++id,method,params,sessionId})+'\0')
  for (;;) {
    while (!buffer.includes('\0')) {
      const chunk=await stream.next()
      if (chunk.done) throw Error('Chrome exited')
      buffer+=chunk.value
    }
    const end=buffer.indexOf('\0')
    const reply=JSON.parse(buffer.slice(0,end))
    buffer=buffer.slice(end+1)
    if (reply.id!==id) continue
    if (reply.error) throw Error(reply.error.message)
    return reply.result
  }
}
try {
  const {targetId}=await call('Target.createTarget',{url:'about:blank'})
  const {sessionId}=await call('Target.attachToTarget',{targetId,flatten:true})
  const {result,exceptionDetails}=await call('Runtime.evaluate',{
    expression:'('+replay+')(...'+JSON.stringify(args)+')',awaitPromise:true,returnByValue:true
  },sessionId)
  if (exceptionDetails) throw Error(exceptionDetails.exception?.description?.slice(0,220) ?? exceptionDetails.text)
  console.log(result.value)
} finally {
  clearTimeout(timer)
  chrome.kill()
  chrome.stdio[4].destroy()
  await done
  await rm(profile,{recursive:true,force:true,maxRetries:3})
}
