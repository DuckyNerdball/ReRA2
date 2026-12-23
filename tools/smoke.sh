#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
while read -r repo rev; do
  git -C "../$repo" cat-file -e "$rev^{commit}"
done < sources.lock
core=$(awk '$1=="RecompCore"{print $2}' sources.lock)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
git -C ../RecompCore archive "$core" | tar -xf - -C "$tmp"
export RECOMP_KIT_ROOT="$(cd ../RecompCore/vendor/recomp-kit && pwd)"
python=${PYTHON:-../RecompCore/build/venv/bin/python}
"$python" -c 'import importlib.metadata as m, pefile; assert m.version("capstone")=="5.0.9" and pefile.__version__=="2024.8.26"'
emcc --version | grep -F ' 7.0.5 '
"$python" "$tmp/templates/minimal/build.py"
node - "$tmp/build/minimal/sample.wasm" <<'JS'
const x=new WebAssembly.Instance(new WebAssembly.Module(require("fs").readFileSync(process.argv[2]))).exports
x._initialize?.()
require("assert").strictEqual(x.evaluate(35),42)
console.log("35 + 7 = 42")
JS
