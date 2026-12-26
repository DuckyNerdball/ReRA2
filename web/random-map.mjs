// Literal LZO1X for terrain and previews, Format80 runs for ore overlays.
function pack(data,overlay=false) {
  const bytes=[]
  for(let i=0;i<data.length;i+=4096) {
    const block=data.subarray(i,i+4096),n=block.length,body=[]
    if(overlay) {
      for(let j=0;j<n;) {
        let end=j+1
        while(end<n && block[end]===block[j])end++
        body.push(254,(end-j)&255,(end-j)>>8,block[j])
        j=end
      }
      body.push(128)
    } else {
      if(n<=238)body.push(17+n)
      else {
        body.push(0)
        let k=n-18
        while(k>255){body.push(0);k-=255}
        body.push(k)
      }
      body.push(...block,17,0,0)
    }
    bytes.push(body.length&255,body.length>>8,n&255,n>>8,...body)
  }
  let raw=''
  for(let i=0;i<bytes.length;i+=8192)raw+=String.fromCharCode(...bytes.slice(i,i+8192))
  return btoa(raw).match(/.{1,70}/g).map((v,i)=>i+1+'='+v).join('\r\n')
}

export function recipe(input) {
  const {seed,size,players,climate,light,ore,terrain}=input
  if(!Number.isInteger(seed)||seed<0||seed>0xffffffff||![68,88,112].includes(size)||
     !Number.isInteger(players)||players<2||players>8||
     !['SNOW','TEMPERATE'].includes(climate)||![0.65,0.85,1].includes(light)||
     ![3,5,7].includes(ore)||![0,1,2].includes(terrain))throw Error('Invalid map settings')
  return {seed,size,players,climate,light,ore,terrain}
}

export function generate(input) {
  const {seed,size:w,players,climate,light,ore,terrain}=recipe(input)
  let state=seed
  const random=()=>((state=(Math.imul(state,1664525)+1013904223)>>>0)/4294967296)
  const waypoints=[],trees=[],fields=[],phase=random()*Math.PI*2
  for(let i=0;i<players;i++){
    const angle=phase+i*2*Math.PI/players
    const x=w+Math.round(Math.cos(angle)*w*.47),y=w+Math.round(Math.sin(angle)*w*.47)
    waypoints.push([x,y])
    fields.push([x-Math.round(Math.cos(angle)*12),y-Math.round(Math.sin(angle)*12)])
  }
  fields.push([w,w])
  const tiles=new Uint8Array((2*w-1)*w*11+4),view=new DataView(tiles.buffer)
  const overlay=new Uint8Array(512*512).fill(255),amount=new Uint8Array(512*512)
  const rgb=new Uint8Array(w*w*2*3)
  let k=0
  for(let v=0;v<2*w;v++) for(let u=v%2;u<2*w-1;u+=2) {
    const x=1+(u+v)/2,y=w+(v-u)/2
    view.setUint16(k,x,true)
    view.setUint16(k+2,y,true)
    k+=11
    let color=climate==='SNOW'?[183,201,215]:[108,127,78]
    const safe=waypoints.every(([a,b])=>(x-a)**2+(y-b)**2>64)
    if(safe && fields.some(([a,b])=>(x-a)**2+(y-b)**2<ore**2+random()*6)){
      overlay[x+y*512]=102
      amount[x+y*512]=11
      color=[235,186,62]
    }else if(safe && random()<[0,.055,.017][terrain]){
      trees.push((y*1000+x)+'=TREE0'+(1+Math.floor(random()*5)))
      color=[26,68,49]
    }
    rgb.set(color,(Math.floor(v/2)*2*w+u)*3)
  }
  // Yuri reads the preview near the start of the file to scale the loading screen.
  const text=['[Preview]','Size=0,0,'+(w*2)+','+w,'[PreviewPack]',pack(rgb),'[Basic]','Name=Frontier '+seed,'MultiplayerOnly=yes','MinPlayer=2','MaxPlayer='+players,
    'Official=no','[Map]','Size=0,0,'+w+','+w,'LocalSize=3,5,'+(w-6)+','+(w-10),'Theater='+climate,
    '[Lighting]','Ambient='+light,'Level=0','Red=1','Green=1','Blue=1','[Waypoints]',
    ...waypoints.map(([x,y],i)=>i+'='+(y*1000+x)),'[Terrain]',...trees,
    '[IsoMapPack5]',pack(tiles),'[OverlayPack]',pack(overlay,true),'[OverlayDataPack]',pack(amount,true),
    ''].join('\r\n')
  return {text,rgb,w,starts:waypoints.map(([x,y])=>[x-y+w-1,(x+y-w-1)/2])}
}
