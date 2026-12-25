// Probe the pinned Win98 guest's 32-bit, non-PAE page tables read-only.
vm.add_listener('emulator-ready',()=>{
  const cpu=vm.v86?.cpu
  log('cpu '+[!!cpu,!!cpu?.cr,!!cpu?.mem8,typeof cpu?.read_blob_physical])
  if (!cpu?.cr || !cpu.mem8) return
  const yr=profile==='yuri'
  const frame=yr?0xa8ed84:0xa40d2c
  const sample=observer(profile)
  let found=false
  setInterval(()=>{
    const m=cpu.mem8, root=cpu.cr[3]&~4095
    const phys=a=>m[a]|m[a+1]<<8|m[a+2]<<16|m[a+3]<<24
    function get(a) {
      const d=phys(root+((a>>>22)<<2))
      if (!(d&1))return 0
      if(d&128)return phys((d&~4194303)+(a&4194303))
      const t=phys((d&~4095)+((a>>>10)&4092))
      return t&1?phys((t&~4095)+(a&4095)):0
    }
    if ((get(0x400000)&65535)!==0x5a4d || get(yr?0x55de83:0x540686)!==frame)return
    if(!found){log('game page tables found');found=true}
    const row=sample(get)
    if (row) fetch('/trace',{method:'POST',body:JSON.stringify(row)})
  },4)
})
