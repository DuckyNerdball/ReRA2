// Injected by the timing harness. The primary ImageData is a persistent RGBA
// shadow. Compare its final contents at rAF, including changes undone before
// the next callback. Never read back the canvas or hash sampled pixels.
export function paintDiff(){
  let previous,width,height,current,left,top,right,bottom
  return {
    update(image,x,y,w,h){
      const data=image.data
      current=new Uint32Array(data.buffer,data.byteOffset,data.byteLength/4)
      if(image.width!==width || image.height!==height){
        width=image.width
        height=image.height
        previous=null
      }
      left=Math.min(left??width,x)
      top=Math.min(top??height,y)
      right=Math.max(right??0,x+w)
      bottom=Math.max(bottom??0,y+h)
    },
    sample(){
      if(left===undefined)return 0
      let changed=0
      if(!previous){
        previous=current.slice()
        changed=-1 // Establish a baseline, including after resolution changes.
      }else{
        for(let y=top;y<bottom;y++){
          for(let i=y*width+left,end=y*width+right;i<end;i++){
            if(current[i]!==previous[i]){
              previous[i]=current[i]
              changed++
            }
          }
        }
      }
      left=top=right=bottom=undefined
      return changed
    }
  }
}
