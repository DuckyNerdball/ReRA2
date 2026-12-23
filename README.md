# ReRA2

[Plan and acceptance gates](docs/plan/README.md). Development checkouts are siblings listed in sources.lock. Use Python 3.11+ with the locked RecompCore requirements, its clean vendor/recomp-kit checkout, Node 22+ and active Emscripten 7.0.5. Run from this directory.

```sh
export PYTHON=../RecompCore/build/venv/bin/python
"$PYTHON" tools/inventory.py
bash tools/smoke.sh
```

The inventory only reads the two development images and writes local manifests under private/. The smoke test builds the pinned RecompCore example from a clean archive and removes its output on exit.

Run `"$PYTHON" tools/analyze.py` after A1. A3 reports PE imports, resource directory counts and a linear sweep of executable sections. Local indirect sites are candidates (including embedded data), not a reachable call graph. PE file versions alone do not establish patch level. Confirm both builds in A4.

B2–B4: `python3 tests/browser.py` compiles a 3×2 guest RGB565 surface from the locked RecompCore commit and verifies 12 pixels across two frames after upload, DDBlt and Present in Chrome. The padded rows use two sentinel values. The GPU uses **bit replication** (5-bit 24 becomes 198), not the old floor conversion. Viewport math is tested separately from the offscreen target.

The second frame uses the lockable CPU shadow for copy, clipping, indexed conversion, source key and flip. GPU writes only the presentation target. This does not enable GPU-owned lockable surfaces or register game COM trampolines. Native unit tests in the pinned RecompCore checkout:

```sh
mkdir -p build
for t in ddraw ddraw_blit; do
  clang++ -std=c++20 -Wall -Wextra -Werror -I../RecompCore/runtime ../RecompCore/tests/$t.cpp -o build/$t && build/$t
done
```
