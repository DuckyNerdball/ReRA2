import {createHash} from 'node:crypto'

// Synthetic flat field for compatibility tests. Each block uses just one
// LZO literal run and an end marker, with no external data or encoder.
function pack(data) {
  const blocks=[]
  for (let i=0;i<data.length;i+=8192) {
    const block=data.subarray(i,i+8192),n=block.length
    const prefix=[]
    if (n<=238) prefix.push(n+17)
    else {
      let extra=n-18
      prefix.push(0)
      while (extra>255) { prefix.push(0); extra-=255 }
      prefix.push(extra)
    }
    const size=n+prefix.length+3
    blocks.push(Buffer.from([size&255,size>>8,n&255,n>>8,...prefix]),block,Buffer.from([17,0,0]))
  }
  return Buffer.concat(blocks).toString('base64').match(/.{1,70}/g).map((s,i)=>(i+1)+'='+s).join('\n')
}

const data=Buffer.alloc(127*64*11+4)
let p=0
for (let y=0;y<64;y++) for (let x=0;x<127;x++) {
  data.writeUInt16LE(1+y+Math.ceil(x/2),p)
  data.writeUInt16LE(64+y-Math.floor(x/2),p+2)
  p+=11
}
const gray=Buffer.alloc(126*64*3,110)
const field=`; Local test map
[Header]
Width=60
Height=54
StartX=98
StartY=66
Waypoint1=81,81
Waypoint2=115,115
NumberStartingPoints=2

[Preview]
Size=0,0,126,64

[PreviewPack]
${pack(gray)}

[Basic]
Name=FlatField Local (2)
GameMode=standard
Official=no
MaxPlayer=2
MinPlayer=2
MaxPlayers=2
MinPlayers=2
NewINIFormat=4
MultiplayerOnly=1

[IsoMapPack5]
${pack(data)}

[Map]
Theater=TEMPERATE
Size=0,0,64,64
LocalSize=2,4,60,54

[Waypoints]
0=65030
1=65098

`

// The original loose-map scanner reads the Basic and Digest sections together.
export const content=field+'[Digest]\n1='+createHash('sha1').update(field).digest('base64')+'\n'
