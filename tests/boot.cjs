const assert = require('node:assert/strict')
const bytes = require('node:fs').readFileSync(process.argv[2])
const x = new WebAssembly.Instance(new WebAssembly.Module(bytes)).exports
x._initialize?.()
for (let i = 0; i < 2; i++) assert.equal(x.boot(), Number(process.argv[3]))
