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
  frame.contentWindow.fetch=(url,opts)=>url.startsWith(endpoint+"/")?realFetch(url,opts):Promise.reject(Error("isolated test"))
  const d=frame.contentWindow.openLobby('ra2',language)
  d.querySelector('[name=server]').value=endpoint
  click(d,language==='zh-CN'?'连接':'Connect')
  await until(()=>d.querySelector('.light.ok'),'connect')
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
  click(b,'离开房间')
  await until(()=>host(a)?.includes('Alice') && b.querySelector('details').hidden===false,'leave')
  click(a,'Leave and close')
  await until(()=>!a.isConnected && b.querySelector('.empty'),'close')
  b.close()
  await until(()=>!b.isConnected,'clean')
  await report('OK')
} catch(e) {
  await report(String(e)+' '+e.stack)
}
