import assert from 'node:assert/strict'
import {localSDP,remoteLAN} from '../web/lan-duel.mjs'

const host=(ip,type='host')=>'a=candidate:1 1 udp 123 '+ip+' 12345 typ '+type+'\r\n'
const local=['10.0.0.1','172.16.1.1','192.168.5.5','fe80::123','fd12::45','abc-123.local'].map(ip=>host(ip)).join('')
const other=host('172.32.0.1')+host('203.0.113.1')+host('10.0.0.2','relay')+host('example.org')
assert.equal(localSDP('v=0\r\n'+other+local),'v=0\r\n'+local)
assert.throws(()=>localSDP(other),/No LAN/)

// A cross-egress probe cannot send literal IPs, predictable .local names or
// related addresses, even if the browser also has a usable private interface.
const masked=host('c959fc49-82ef-494b-b106-ec58c7109913.local')
assert.equal(localSDP(local+other+masked,true),masked)
assert.throws(()=>localSDP(local+other,true),/No LAN/)
assert.throws(()=>localSDP(masked.replace('typ host','typ host raddr 10.0.0.2 rport 80'),true))

const mapped=host('203.0.113.1','srflx')
assert.throws(()=>localSDP(mapped),/No LAN/)
assert.equal(localSDP(masked+mapped+host('10.0.0.2','relay'),false,true),masked+mapped)
assert.equal(localSDP(masked+mapped,true,true),masked)
assert.equal(remoteLAN(masked,true,false,'192.168.1.2'),host('192.168.1.2'))
for(const ip of ['127.0.0.1','172.32.0.1','203.0.113.1','10.0.1.999','10.0.1.2\r\n']){
  assert.throws(()=>remoteLAN(masked,true,false,ip),/Private IPv4/)
}
