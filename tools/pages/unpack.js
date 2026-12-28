// A dedicated worker keeps XZ decoding off the game and input thread.
importScripts('./xz-decompress.js')
self.onmessage=async ({data:{bytes,id}})=>{
  try {
    const stream=new self['xz-decompress'].XzReadableStream(new Blob([bytes]).stream())
    const buffer=await new Response(stream).arrayBuffer()
    self.postMessage({id,buffer},[buffer])
  } catch(error) {
    self.postMessage({id,error:String(error)})
  }
}
