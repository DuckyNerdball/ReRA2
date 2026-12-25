// Time distinct completed RGB565 primary updates. This measures producer throughput,
// including host work and any awaited presentation. It cannot observe display scanout.
export function trackFrames(session, report, clock=()=>performance.now()) {
  const present = session.present
  let previous, width, height, last, updates=0, changes=0
  session.present = async function(bytes, surface) {
    const {w,h,pitch,bits} = surface
    if (bits!==16 || pitch<w*2 || bytes.byteLength!==pitch*h) throw Error('invalid RGB565 surface')
    await present.call(this,bytes,surface)
    const now = clock()
    updates++
    let changed = width!==w || height!==h
    if (changed) {
      width=w
      height=h
      previous=new Uint8Array(w*h*2)
    }
    // Ignore row padding, even when the pitch changes.
    for (let y=0; y<h; y++) {
      const offset=y*w*2, start=y*pitch
      if (!changed) {
        for (let x=0; x<w*2; x++) {
          if (bytes[start+x]!==previous[offset+x]) { changed=true; break }
        }
      }
      if (changed) previous.set(bytes.subarray(start,start+w*2),offset)
    }
    if (!changed) return
    changes++
    report({updates,changes,w,h,now,intervalMs:last===undefined?null:now-last})
    last=now
  }
}
