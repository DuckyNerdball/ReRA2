import assert from 'node:assert/strict'
import {openAsBlob, readdirSync, readFileSync} from 'node:fs'
import {Files, preferences} from '../web/files.mjs'
import {localStore} from '../tools/local-store.mjs'

const [, , tmp, phase] = process.argv
const store = await localStore(tmp+'/user')
if (phase === 'write') await preferences(store, {music:0})
assert.deepEqual(await preferences(store), {music:0})
for (const game of ['ra2','yuri']) {
  const dir = tmp+'/'+game+'/'
  const entries = await Promise.all(readdirSync(dir).map(async k => [k,await openAsBlob(dir+k)]))
  const fs = new Files(game, entries, store)
  const mixes = game === 'ra2' ? ['ra2.mix'] : ['ra2.mix','ra2md.mix']
  assert.deepEqual(await fs.find('C:\\Game\\*.MIX'), mixes)
  for (const mix of mixes) {
    const file = await fs.open(mix)
    file.seek(32)
    assert.deepEqual(Buffer.from(await file.read(24)),readFileSync(dir+mix).subarray(32,56))
    await assert.rejects(fs.open(mix,'w'))
  }
  await assert.rejects(fs.open('../RA2.INI','w'))
  const marker = Buffer.from(game)
  const original = readFileSync(dir+'ra2.ini')
  if (phase === 'write') {
    await (await fs.open('RA2.INI','r+')).write(marker)
    await (await fs.open('Save\\test.sav','w')).write(marker)
  }
  assert.deepEqual(await fs.find('ra?.ini'), ['ra2.ini'])
  assert.deepEqual(await fs.find('save/*.*'), ['save/test.sav'])
  assert.deepEqual(Buffer.from(await (await fs.open('SAVE/test.SAV')).read(16)), marker)
  assert.deepEqual(Buffer.from(await (await fs.open('./ra2.ini')).read(original.length)),
    Buffer.concat([marker,original.subarray(marker.length)]))
  assert.deepEqual(readFileSync(dir+'ra2.ini'),original)
}
console.log(phase,'OK')
