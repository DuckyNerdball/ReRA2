import {runChrome} from './rtc-chrome.mjs'

async function checkOptions() {
  const q=s=>document.querySelector(s)
  const click=s=>q(s).click()
  const check=(value,message)=>{if(!value)throw Error(message)}
  const wait=async test=>{
    for(let i=0;i<150;i++){
      if(test())return
      await new Promise(resolve=>setTimeout(resolve,30))
    }
    throw Error(q('output')?.textContent || 'Settings timed out')
  }
  await wait(()=>q('#options')?.onclick)
  const dialog=q('dialog')
  document.dispatchEvent(new KeyboardEvent('keydown',{key:'F10'}))
  check(dialog.open && q('form').lang==='en','F10 / default language')
  const apply=q('footer button:last-child')
  check(apply.offsetWidth>=q('#keyboard').offsetWidth-1,'Apply width')
  const music=q('[name=music]')
  music.value='35'
  music.dispatchEvent(new Event('input'))
  check(q('#musicValue').textContent==='35','music preview')
  click('#keyboard')
  check(q('#category').options.length===6,'categories')
  const select=id=>{
    q('#commands').value=id
    q('#commands').dispatchEvent(new Event('change'))
  }
  select('stop')
  const press=key=>q('#newKey').dispatchEvent(new KeyboardEvent('keydown',{key,bubbles:true,cancelable:true}))
  press('F10')
  check(q('#assignKey').disabled,'reserved shortcut')
  press('x')
  check(q('#usedKey').textContent==='Scatter','conflict preview')
  click('#assignKey')
  select('scatter')
  check(q('#currentKey').textContent==='S','swap')
  click('#keyBack')
  click('[data-lang="zh-CN"]')
  apply.click()
  await wait(()=>!dialog.open)
  const {browserStore,preferences}=await import('./files.mjs')
  const saved=await preferences(await browserStore())
  check(saved.language==='zh-CN' && saved.keys.stop==='X' && saved.music===35,'stored preferences')
  click('#options')
  click('#keyboard')
  select('stop')
  check(q('#currentKey').textContent==='X' && q('#category').options[0].textContent==='控制','reopen')
  click('#resetKeys')
  check(q('#currentKey').textContent==='S','reset')
  click('#keyBack')
  click('#cancel')
  click('#options')
  click('#keyboard')
  select('stop')
  check(q('#currentKey').textContent==='X','cancel')
  click('#keyBack')
  click('#defaults')
  apply.click()
  await wait(()=>!dialog.open)
  check(document.documentElement.lang==='en','restore language')
  return 'Options and keyboard settings OK'
}
console.log(await runChrome('('+checkOptions+')()',process.argv[2] || 'http://127.0.0.1:8940/'))
