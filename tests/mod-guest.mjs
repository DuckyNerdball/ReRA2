// Exercise real guest string lookups via an isolated, disposable CSF overlay.
import {execFileSync} from 'node:child_process'
import {readFileSync,writeFileSync,symlinkSync,mkdtempSync,rmSync} from 'node:fs'
import {join,resolve} from 'node:path'
import {tmpdir} from 'node:os'
import {fileURLToPath} from 'node:url'
import assert from 'node:assert/strict'
const pkg=resolve(process.argv[2]),tree=resolve(process.argv[3])
const root=mkdtempSync(join(tmpdir(),'mod-guest-'))
try {
  for(const name of ['launcher','meta.json','pe.bin','server.bin','debug.wasm']) symlinkSync(join(pkg,name),join(root,name))
  const mount=JSON.parse(readFileSync(join(pkg,'mount.json')))
  mount.image=resolve(pkg,mount.image)
  writeFileSync(join(root,'mount.json'),JSON.stringify(mount))
  for(const mode of ['plain','a','ab','ba','off']) {
    const log=execFileSync(process.execPath,[fileURLToPath(new URL('startup.mjs',import.meta.url)),root],
      {env:{MEDIA:'skip',MOD_TEST:mode,STAGED_TREE:tree},encoding:'utf8',timeout:180000})
    const row=log.split('\n').find(line=>line.startsWith('MOD_TEST '))
    assert(row)
    console.log(mount.game,row)
  }
} finally {rmSync(root,{recursive:true,force:true})}
