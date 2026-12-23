# ReRA2

[Plan and acceptance gates](docs/plan/README.md). Development checkouts are siblings listed in sources.lock. Use Python 3.11+ with the locked RecompCore requirements, its clean vendor/recomp-kit checkout, Node 22+ and active Emscripten 7.0.5. Run from this directory.

```sh
export PYTHON=../RecompCore/build/venv/bin/python
"$PYTHON" tools/inventory.py
bash tools/smoke.sh
```

The inventory only reads the two development images and writes local manifests under private/. The smoke test builds the pinned RecompCore example from a clean archive and removes its output on exit.
