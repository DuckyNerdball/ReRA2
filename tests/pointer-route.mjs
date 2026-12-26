// Guest coordinates in the fixed-seed, 1024 x 768 direct skirmishes.
// The first Yuri truck must leave its starting cell before deploying.
export function pointerRoute(game,seat,frame) {
  if(frame===1)return ['move',430,370]
  const yr=game==='yuri',early=frame<310
  if(yr && seat===1 && early)return
  const step=yr && !early?frame-272:frame
  const type={38:'move',44:'down',47:'up',70:'down',73:'up'}[step]
  if(!type)return
  const pos=yr?(seat?[327,365]:frame<60?[523,305]:[313,510]):(seat?[493,298]:[405,285])
  return [type,...pos]
}
