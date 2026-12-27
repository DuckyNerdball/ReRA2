import {runChrome} from './rtc-chrome.mjs'

async function verify() {
  const q=s=>document.querySelector(s)
  const check=(ok,msg)=>{if(!ok)throw Error(msg)}
  for(let i=0;i<150&&!q('#options')?.onclick;i++)await new Promise(r=>setTimeout(r,25))
  const index=await (await fetch('./versions.json')).json()
  for(const [game,count] of [['ra2',26],['yuri',14],['mental-omega',97]]) {
    q('button.poster[data-game="'+game+'"]').click()
    const card=q('section:not([hidden])')
    check(!card.querySelector('.offline,.play'),game+' menu')
    card.querySelector('[id^=maps]').click()
    const maps=q('.map-console[open]'),picker=maps.querySelector('input[type=file]')
    check(!maps.querySelector('select') && picker.accept===({ra2:'.mpr,.map,.mmx',yuri:'.yrm,.mpr,.map,.mmx,.yro','mental-omega':'.map'})[game],'map library')
    for(let i=0;i<100&&picker.disabled;i++)await new Promise(r=>setTimeout(r,10))
    const dt=new DataTransfer()
    dt.items.add(new File(['test'],'wrong.mix'))
    maps.dispatchEvent(new DragEvent('drop',{dataTransfer:dt}))
    for(let i=0;i<100&&picker.disabled;i++)await new Promise(r=>setTimeout(r,10))
    check(maps.querySelector('output').textContent.includes('Choose a '+picker.accept.replaceAll(',',' / ')+' map'),'drop type')
    const {generate}=await import('./random-map.mjs')
    const {text}=generate({size:68,climate:'TEMPERATE',ore:5,light:1,terrain:2,players:2,seed:count})
    const drop=new DataTransfer()
    drop.items.add(new File([text],game==='yuri'?'fixture.mpr':'fixture.map'))
    maps.dispatchEvent(new DragEvent('drop',{dataTransfer:drop}))
    for(let i=0;i<200&&picker.disabled;i++)await new Promise(r=>setTimeout(r,10))
    check(maps.querySelector('.map-files strong')?.textContent==='Frontier '+count,game+' import')
    maps.close()
    card.querySelector('.campaign').click()
    const page=q('.missions[open]'),list=page.querySelector('[name=mission]')
    check(list.options.length===count && list.size>1,game+' list')
    check(page.scrollWidth<=page.clientWidth+1,'overflow')
    const first=page.querySelector('h3').textContent
    list.selectedIndex=count-1
    list.dispatchEvent(new Event('change'))
    check(first!==page.querySelector('h3').textContent,game+' description')
    if(index[game]?.required && card.querySelector('.pick')){
      check(!page.querySelector('.launch:enabled') && (game==='mental-omega' || card.querySelector('.skirmish').disabled),'installation required')
      page.querySelector('.return').click()
      q('#back').click()
      continue
    }
    if(game==='mental-omega' && !index[game]?.omega){
      check(!page.querySelector('.launch,[name=difficulty]'),'MO preview controls')
      check(page.querySelector('.notice').textContent.includes('Ares'),'MO runtime requirement')
    }else check(page.querySelector('.launch:enabled'),'launch availability')
    page.querySelector('.return').click()
    card.querySelector('.skirmish').click()
    const match=q('dialog[open]')
    check(match && match.dataset.game===game,'skirmish')
    const get=selector=>match.querySelector(selector)
    const listMaps=get('.map-list'), setup=get('.match-body'), launch=get('.start-battle')
    check(match.clientWidth===innerWidth && match.clientHeight===innerHeight,'full skirmish')
    check(listMaps.options.length>1 && !get('.match-options,[aria-label=Enemies],[aria-label=Allies]'),'battle maps only')
    if(game==='mental-omega' && !index[game]?.omega){
      check(launch.hidden && setup.hidden,'MO preview only')
    }else{
      check(!setup.hidden && !launch.hidden && !launch.disabled,'playable skirmish')
      const custom=()=>Array.from(listMaps.options).filter(option=>option.text.startsWith('[Custom] '))
      for(let i=0;i<200&&!custom().length;i++)await new Promise(r=>setTimeout(r,10))
      check(custom().length===1 && custom()[0].text.endsWith('Frontier '+count),game+' shared library and isolation')
      check(get('[aria-label="Game speed"]').value==='4','speed')
      const opponent=get('[aria-label="AI 1"]'), team=get('[aria-label="Team 2"]')
      opponent.value='2'
      opponent.onchange()
      if(team){
        team.value='1'
        team.onchange()
      }
      for(const action of ['back','dblclick','Enter']){
        get('.customize').click()
        check(setup.hidden && get('.customize').hidden && launch.hidden,'map screen')
        listMaps.selectedIndex=(listMaps.selectedIndex+1)%listMaps.length
        listMaps.dispatchEvent(new Event('change'))
        const label=listMaps.selectedOptions[0].text
        if(action==='back')get('.back').click()
        else if(action==='Enter')listMaps.dispatchEvent(new KeyboardEvent('keydown',{key:'Enter'}))
        else listMaps.dispatchEvent(new MouseEvent('dblclick'))
        check(match.open && !setup.hidden && !launch.hidden && get('.plate span').textContent===label,'return from maps '+action)
        check(opponent.value==='2' && (!team || team.value==='1'),'preserve AI and team on map change '+game)
      }
      if(game!=='mental-omega'){
        const ai=get('[aria-label="AI 1"]')
        ai.value='-1'
        ai.onchange()
        check(launch.disabled,'no opponent')
        ai.value='2'
        ai.onchange()
        check(!launch.disabled,'add opponent')
      }
    }
    match.close()
    check(!card.querySelector('.mode.lan,.mode.online') && card.querySelectorAll('.multiplayer').length===1,'single multiplayer entry')
    card.querySelector('.multiplayer').click()
    check(q('.lobby[open]')?.dataset.game===game,'lobby')
    const lobby=q('.lobby[open]')
    check(lobby.clientWidth===innerWidth && lobby.clientHeight===innerHeight,'full viewport')
    check(lobby.scrollWidth===innerWidth && lobby.scrollHeight===innerHeight,'lobby overflow')
    check(lobby.querySelector('.people') && lobby.querySelector('.games') && lobby.querySelector('.rack'),'multiplayer console')
    const tabs=lobby.querySelectorAll('[role=tab]')
    check(tabs.length===2 && tabs[0].textContent==='LAN' && tabs[1].textContent==='Internet','network tabs')
    check(tabs[0].getAttribute('aria-selected')==='true' && tabs[1].disabled===(game==='mental-omega' && !index[game]?.omega),'network availability')
    q('.lobby[open]').close()
    q('#back').click()
  }
  return 'Three menus, mission lists, briefings, skirmish and lobby navigation OK'
}
console.log(await runChrome('('+verify+')()',process.argv[2]||'http://127.0.0.1:8940/'))
