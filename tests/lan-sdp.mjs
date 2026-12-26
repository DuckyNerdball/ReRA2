import assert from 'node:assert/strict'
import {localSDP} from '../web/lan-duel.mjs'

const host=(ip,type='host')=>'a=candidate:1 1 udp 123 '+ip+' 12345 typ '+type+'\r\n'
const local=['10.0.0.1','172.16.1.1','192.168.5.5','fe80::123','fd12::45','abc-123.local'].map(ip=>host(ip)).join('')
const other=host('172.32.0.1')+host('203.0.113.1')+host('10.0.0.2','relay')+host('example.org')
assert.equal(localSDP('v=0\r\n'+other+local),'v=0\r\n'+local)
assert.throws(()=>localSDP(other),/No LAN/)
