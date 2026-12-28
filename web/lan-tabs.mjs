// Shared only by same-origin windows in one browser partition. Match the
// anonymous ID already supplied by discovery. Never broadcast rooms or data.
const hosts=new Map()
self.onconnect=({ports:[client]})=>{
  let host
  function forget(){
    if(host && hosts.get(host)===client)hosts.delete(host)
    client.close()
  }
  client.onmessage=({data})=>{
    if(data===null)return forget()
    if(data.host && !host && !hosts.has(data.host)){
      host=data.host
      hosts.set(host,client)
    }else if(data.find){
      // A proxy can give two windows different exits. Resolve only hosts
      // registered in this browser partition, independent of the cloud list.
      const room=[...hosts.keys()].find(id=>hosts.get(id)!==client&&!data.skip.includes(id))
      if(!room)return client.postMessage({find:data.find})
      const {port1,port2}=new MessageChannel()
      hosts.get(room).postMessage({incoming:room},[port1])
      client.postMessage({find:data.find,room},[port2])
    }
  }
  client.addEventListener('close',forget)
}
