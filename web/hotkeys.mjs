// Default virtual keys shared by the two local ra2.mix [Hotkey] tables.
// F10 stays with the browser settings dialog.
export const groups=[
  ['Control','控制',[
    ['alliance','A','Alliance','结盟','Toggle an alliance with the selected player.','与选中单位的玩家结盟或解除盟约。'],
    ['cheer','C','Cheer','欢呼','Make your units cheer.','让部队欢呼。'],
    ['deploy','D','Deploy Object','部署','Deploy or undeploy the selected units.','部署或收起选中的单位。'],
    ['guard','G','Guard','警戒','Order the selected units to guard the area.','命令选中的单位在附近警戒。'],
    ['scatter','X','Scatter','散开','Spread out the selected units.','让选中的单位分散。'],
    ['stop','S','Stop Object','停止','Cancel the current orders of the selected units.','取消选中单位的当前命令。'],
    ['plan','Z','Waypoints','路径点','Plan a sequence of orders.','按顺序规划多条命令。']
  ]],
  ['Interface','界面',[
    ['follow','F','Follow','跟随','Keep the camera on the selected unit.','让镜头跟随选中单位。'],
    ['radar','Space','Go to Radar Event','雷达事件','Center the view on the last radar event.','将视角移到上一次雷达事件处。'],
    ['beacon','B','Place Beacon','放置信标','Mark a location for allies.','为盟友标记地点。'],
    ['repair','K','Repair Mode','维修模式','Toggle building repair mode.','切换建筑维修模式。'],
    ['sell','L','Sell Mode','出售模式','Toggle building sale mode.','切换出售建筑模式。'],
    ...[['Q','Structure','建筑'],['W','Defense','防御'],['E','Infantry','步兵'],['R','Unit','车辆']].map(([k,en,zh])=>
      ['tab'+k,k,'Select '+en+' Tab',zh+'栏','Open the '+en.toLowerCase()+' production tab.','打开'+zh+'生产栏。'])
  ]],
  ['Selection','选择',[
    ['home','H','Center Base','返回基地','Center the camera on your base.','将镜头移到基地。'],
    ['combat','P','Combatant Select','选择作战单位','Select combat units.','选择作战单位。'],
    ['next','N','Next Object','下一个单位','Cycle to the next unit.','切换到下一个单位。'],
    ['selectType','T','Type Select','选择同类','Select units of the same type.','选择与当前单位类型相同的单位。']
  ]],
  ['Information','信息',Array.from({length:4},(_,i)=>
    ['view'+i,'F'+(i+1),'View '+(i+1),'视角 '+(i+1),'Recall the camera position stored with Ctrl + F'+(i+1)+'.','跳转至用 Ctrl + F'+(i+1)+' 保存的视角。'])],
  ['Taunt','嘲讽',Array.from({length:8},(_,i)=>
    ['taunt'+i,'F'+(i+5),'Taunt '+(i+1),'嘲讽 '+(i+1),'Send taunt '+(i+1)+' in multiplayer.','在多人游戏中发送第 '+(i+1)+' 条嘲讽。'])],
  ['Team','编队',[['','Select','选择'],['Shift+','Add Select','追加选择'],['Ctrl+','Create','创建'],['Alt+','Center','定位']].flatMap(([prefix,en,zh])=>
    Array.from({length:10},(_,i)=>['team'+en+i,prefix+((i+1)%10),en+' Team '+(i+1),zh+'编队 '+(i+1),
      en+' control group '+(i+1)+'.',zh+'第 '+(i+1)+' 组部队。']))]
]
export const commands=groups.flatMap(g=>g[2])
export const hotkeys=Object.fromEntries(commands.map(([id,k])=>[id,k]))
const mask={'':0,'Shift+':256,'Ctrl+':512,'Alt+':1024}
export const modifier=key=>key.slice(0,key.lastIndexOf('+')+1)
export function virtualKey(key) {
  if(typeof key!=='string')return
  const prefix=modifier(key),name=key.slice(prefix.length)
  if(!Object.hasOwn(mask,prefix))return
  const code=name==='Space'?32:/^F([1-9]|1[0-2])$/.test(name)?111+Number(name.slice(1)):
    /^[A-Z0-9]$/.test(name)?name.charCodeAt(0):0
  if(code)return mask[prefix]+code
}
export function translate(map,event) {
  const code=event.keyCode+(event.shiftKey?256:0)+(event.ctrlKey?512:0)+(event.altKey?1024:0)
  const remap=map.get(code)
  if(remap!==undefined)return remap&255
}
// Preserve existing five-key profiles by swapping displaced defaults.
export function upgrade(keys) {
  if(!keys||Object.keys(keys).length!==5||!['stop','guard','deploy','selectType','home'].every(k=>Object.hasOwn(keys,k)))return keys
  if(new Set(Object.values(keys)).size!==5)return keys
  const result={...hotkeys}
  for(const [action,key] of Object.entries(keys)) {
    const previous=Object.keys(result).find(k=>result[k]===key)
    if(previous)result[previous]=result[action]
    result[action]=key
  }
  return result
}
