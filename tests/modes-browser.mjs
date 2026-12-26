import {runChrome} from './rtc-chrome.mjs'

async function verify() {
  const q=s=>document.querySelector(s)
  const check=(ok,msg)=>{if(!ok)throw Error(msg)}
  for(let i=0;i<150&&!q('#options')?.onclick;i++)await new Promise(r=>setTimeout(r,25))
  for(const [game,count] of [['ra2',26],['yuri',14],['mental-omega',97]]) {
    q('button.poster[data-game="'+game+'"]').click()
    const card=q('section:not([hidden])')
    check(!card.querySelector('.offline,.play'),game+' menu')
    card.querySelector('[id^=maps]').click()
    const maps=q('.map-console[open]'),picker=maps.querySelector('input[type=file]')
    check(!maps.querySelector('select') && picker.accept===({ra2:'.mpr',yuri:'.yrm','mental-omega':'.map'})[game],'map library')
    for(let i=0;i<100&&picker.disabled;i++)await new Promise(r=>setTimeout(r,10))
    const dt=new DataTransfer()
    dt.items.add(new File(['test'],'wrong'+(game==='ra2'?'.yrm':'.mpr')))
    maps.dispatchEvent(new DragEvent('drop',{dataTransfer:dt}))
    for(let i=0;i<100&&picker.disabled;i++)await new Promise(r=>setTimeout(r,10))
    check(maps.querySelector('output').textContent.includes('Choose a '+picker.accept+' map'),'drop type')
    maps.close()
    card.querySelector('.campaign').click()
    const page=q('.missions[open]'),list=page.querySelector('[name=mission]')
    check(list.options.length===count && list.size>1,game+' list')
    check(page.scrollWidth<=page.clientWidth+1,'overflow')
    const first=page.querySelector('h3').textContent
    list.selectedIndex=count-1
    list.dispatchEvent(new Event('change'))
    check(first!==page.querySelector('h3').textContent,game+' description')
    if(game==='mental-omega'){
      check(!page.querySelector('.launch,[name=difficulty]'),'MO preview controls')
      check(page.querySelector('.notice').textContent.includes('Ares'),'MO runtime requirement')
    }else check(page.querySelector('.launch:enabled'),'launch availability')
    page.querySelector('.return').click()
    card.querySelector('.skirmish').click()
    const match=q('dialog[open]')
    check(match && match.dataset.game===game,'skirmish')
    if(game!=='mental-omega')check(match.querySelector('[aria-label="Game speed"]').value==='4','speed')
    else check(match.querySelector('.directory select').options.length>1,'MO maps')
    match.close()
    card.querySelector('.lan').click()
    check(q('.lobby[open]')?.dataset.game===game,'lobby')
    q('.lobby[open]').close()
    q('#back').click()
  }
  return 'Three menus, mission lists, briefings, skirmish and lobby navigation OK'
}
console.log(await runChrome('('+verify+')()',process.argv[2]||'http://127.0.0.1:8940/'))
