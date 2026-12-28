#!/usr/bin/env bash
# Requires the independently tested desktop ZIP, gh, npm, unzip and Python.
set -euo pipefail
cd "$(dirname "$0")/.."
export LC_ALL=C
tmp=$(mktemp -d build/pages-work.XXXXXXXX)
trap 'rm -rf "$tmp"' EXIT
gh release download pages-content-1 --repo MapleRecompile/ReRA2 --pattern 'content-??' --dir "$tmp"
cat "$tmp"/content-?? > "$tmp/content.zip"
echo "d79bdb255cfcd052118481a164a31f88af8fd7290d2468833271970e7f3096a7  $tmp/content.zip" | shasum -a 256 -c -
unzip -q "$tmp/content.zip" -d "$tmp"
npm pack xz-decompress@0.2.3 --pack-destination "$tmp" --ignore-scripts --silent
python3 -B tools/package_pages.py --desktop build/ReRA2-wasm.zip --content "$tmp/content" \
  --decoder "$tmp/xz-decompress-0.2.3.tgz" --output "${1:-build/pages}"
