import {commands,groups,hotkeys,modifier,virtualKey} from './hotkeys.mjs'

export function keyboardEditor(form) {
  const get=id=>form.querySelector('#'+id)
  const category=get('category'),list=get('commands'),input=get('newKey'),assign=get('assignKey')
  const output=form.querySelector('output'),panel=get('keyPage')
  let keys,lang='en'
  const t=(en,zh)=>lang==='en'?en:zh
  const label=c=>t(c[2],c[3])
  const owner=k=>commands.find(c=>keys[c[0]]===k)
  const selected=()=>commands.find(c=>c[0]===list.value)
  function preview() {
    const key=input.value,other=owner(key)
    const reserved=key==='F10'
    get('usedKey').textContent=reserved?t('Options','选项'):other?label(other):'—'
    assign.disabled=!virtualKey(key)||reserved||key===keys[list.value]
    output.textContent=other&&!assign.disabled&&keys[list.value]!=='F10'?
      t('Assign swaps the two shortcuts.','指定后将交换这两个快捷键。'):''
  }
  function showCommand() {
    const c=selected()
    get('keyDescription').textContent=t(c[4],c[5])
    get('currentKey').textContent=keys[list.value]==='F10'?t('Reserved for Options','由选项占用'):keys[list.value]
    input.value=''
    input.placeholder=modifier(c[1])+t('Press a key','按下新键')
    preview()
  }
  function showCategory() {
    list.replaceChildren(...groups[category.selectedIndex][2].map(c=>new Option(label(c),c[0])))
    list.selectedIndex=0
    showCommand()
  }
  function page(open) {
    panel.hidden=!open
    get('settingsMain').hidden=open
    get('keyBack').hidden=!open
    form.querySelector('footer').hidden=open
    form.querySelector('.rail-actions').hidden=open
    get('settingsTitle').textContent=open?t('Keyboard','键盘设置'):t('Options','选项')
    get('settingsHint').textContent=open?t('Choose a command and press a letter, number, Space or F-key.','选择命令后，按字母、数字、空格或功能键。'):
      t('Game text, resolution and speeds apply on next launch.','游戏文字、分辨率和速度在下次启动游戏时生效。')
    output.textContent=''
    if(open) {
      category.replaceChildren(...groups.map(([en,zh])=>new Option(t(en,zh),en)))
      showCategory()
      category.focus()
    }
    form.closest('dialog').scrollTop=0
  }
  category.onchange=showCategory
  list.onchange=showCommand
  input.onkeydown=e=>{
    if(e.key==='Escape'||e.key==='Tab')return
    e.preventDefault()
    if(e.key==='Enter')return assign.click()
    const name=e.key===' '?'Space':e.key.toUpperCase()
    if(!virtualKey(name))return
    input.value=modifier(selected()[1])+name
    preview()
  }
  input.oninput=()=>{
    const raw=input.value.toUpperCase()
    input.value=/^[A-Z0-9]$/.test(raw)?modifier(selected()[1])+raw:''
    preview()
  }
  assign.onclick=()=>{
    const k=input.value,other=owner(k),current=keys[list.value]
    if(!virtualKey(k)||k==='F10'||modifier(k)!==modifier(current))return
    if(other && current==='F10') {
      output.textContent=t('Pick a free key. F10 opens Options.','请使用空闲按键，F10 用于打开选项。')
      return
    }
    if(other)keys[other[0]]=current
    keys[list.value]=k
    showCommand()
  }
  get('resetKeys').onclick=()=>{keys={...hotkeys};showCommand()}
  get('keyboard').onclick=()=>page(true)
  get('keyBack').onclick=()=>{page(false);get('keyboard').focus()}
  form.closest('dialog').oncancel=e=>{
    if(!panel.hidden){e.preventDefault();get('keyBack').click()}
  }
  return {language(value){lang=value},reset(value){keys={...value};page(false)},values:()=>({...keys})}
}
