const sleep=ms=>new Promise(resolve=>setTimeout(resolve,ms))
const report=body=>fetch('/result',{method:'POST',body})
async function until(test,why) {
  for(let i=0;i<120;i++) {
    if (test()) return
    await sleep(50)
  }
  throw Error(why)
}
function click(dialog,text) {
  const button=[...dialog.querySelectorAll('button')].find(b=>b.textContent===text && !b.disabled)
  if (!button) throw Error('No active button '+text)
  button.click()
}
async function client(language,name) {
  const frame=document.createElement('iframe')
  frame.src='/client'
  frame.width=550
  frame.height=680
  document.body.append(frame)
  await until(()=>frame.contentWindow.openLobby,'load')
  const realFetch=frame.contentWindow.fetch.bind(frame.contentWindow)
  let direct=false
  frame.contentWindow.fetch=(url,opts)=>{
    if(url==='http://192.168.1.20:8942/lan/v1')direct=true
    else if(url!=='http://127.0.0.1:8942/lan/v1'||!direct)return Promise.reject(Error('isolated test'))
    return realFetch(endpoint+'/lan/v1',opts)
  }
  const d=frame.contentWindow.openLobby('ra2',language)
  click(d,language==='zh-CN'?'直接连接':'Direct Connect')
  if(!d.querySelector('details').open || d.textContent.includes('python3'))throw Error('Direct Connect UI')
  d.querySelector('[name=server]').value='192.168.1.20'
  click(d,language==='zh-CN'?'连接':'Connect')
  await until(()=>direct && d.querySelector('.light.ok'),'connect')
  click(d,language==='zh-CN'?'直接连接':'Direct Connect')
  click(d,language==='zh-CN'?'自动发现':'Auto discover')
  await until(()=>d.querySelector('.light.ok')&&d.querySelector('[name=server]').value==='','return to auto')
  d.querySelector('[name=player]').value=name
  return d
}
try {
  const a=await client(undefined,'Alice')
  const b=await client('zh-CN','鲍勃')
  const host=d=>d.querySelector('.host')?.parentNode.textContent
  a.querySelector('[name=title]').value='<b>Test</b>'
  click(a,'Create room')
  await until(()=>host(a)?.includes('Alice') && b.querySelector('.box').textContent.includes('<b>Test</b>'),'list')
  click(b,'加入')
  await until(()=>a.querySelectorAll('.tag,.box .row').length===2 && host(b)?.includes('Alice'),'join')
  click(b,'准备')
  await until(()=>a.querySelector('.ready'),'ready')
  click(a,'Make host')
  await until(()=>host(b)?.includes('鲍勃') && !b.querySelector('.ready'),'transfer')
  if(a.querySelector('.leave')||b.querySelector('.leave'))throw Error('duplicate leave')
  click(b,'返回')
  await until(()=>host(a)?.includes('Alice') && b.querySelector('details').hidden===false,'leave')
  click(a,'Back')
  await until(()=>a.open && a.querySelector('.empty') && !a.classList.contains('in-room'),'back to LAN')
  click(a,'Close')
  await until(()=>!a.isConnected && b.querySelector('.empty'),'close')
  b.close()
  await until(()=>!b.isConnected,'clean')
  await report('OK')
} catch(e) {
  await report(String(e)+' '+e.stack)
}
