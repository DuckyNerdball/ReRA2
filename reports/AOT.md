# Offline translation cache build

To build a local menu package without a previous translation cache, run
from this checkout with the C3 toolchain and the private A1 manifests:

```sh
MEDIA=skip ../RecompCore/build/venv/bin/python tools/aot.py build/local-ra --capture ra2 -O2
node tests/aot.mjs build/local-ra
python3 tools/serve-aot.py build/local-ra --port 8921
```

Use a new output directory. Capture executes the startup test once with
the original inputs and stores generated C++ only for translated paths.
The intermediate translations are removed on exit. Keep the output private.
A menu capture cannot resolve unseen gameplay branches.

Run in this checkout with the README toolchain. Use fresh output directories
and trusted local caches only. Each cache supplies the main and launcher
`cached` JSON files (block bodies plus edges), incremental `*.meta` files,
mapped data, import metadata and a mount index for the verified local disk.
The cache capture process is separate from this packaging step.

```sh
python3 tools/aot.py build/aot-ra --cache build/c6ra -O2
python3 tools/aot.py build/aot-yu --cache build/c6yu -O2
node tests/frame-times.mjs
FRAME_TIMES=1 node tests/aot.mjs build/aot-ra
FRAME_TIMES=1 node tests/aot.mjs build/aot-yu
# Recompile from the generated source tree, without the cache or disk
python3 tools/aot.py build/aot-ra --rebuild -O2
```

Both modules have a static sorted dispatcher. Missing targets return to
the host for import dispatch or a diagnostic. The launcher and main
`src/manifest.json` files index guest addresses by generated C++ file.
Rebuilding also needs the checked-out DirectDraw implementation and
RecompCore headers. Keep these generated sources and packages private.
The Node menu test runs with an empty PATH, checks that neither module
imports guest_more, and compares events against C5 (RA2) or C3 (Yuri).
It needs only the checkout's JS host and reports plus package data at run
time. The src directories are optional for execution.

The package uses asset extents relative to assets.bin. It retains volume
identity and filters EXE and DLL names. The legacy pe.bin and server.bin
filenames hold address-aligned data without PE headers. Code sections are
zeroed except for inferred literal pools and jump tables, including
backward-indexed pointers. This heuristic can omit data accessed through
computed addresses or retain neighboring instruction bytes. Guest Win32
and COM names still occur in metadata. No original library is loaded.

## Local checks

Both skip-intro diagnostics reached 226 → 256 → 258 → 256 → 226 with
the expected event sequences. RA2 handled 193 distinct imports and Yuri
handled 194. The first snapshots contained 87,166 and 174,325 unique main
blocks respectively, plus 4,359 and 3,822 launcher blocks. Merging blocks
changes how many guest operations fit in a host scheduling slice. Only
the third of four click-time hashes matched the earlier C5/C3 frame
arrays for each game. Pixel parity remains open. No claims extend to
movies, skirmish, saves, reload, networking or unseen indirect calls.

Frame timing samples completed primary updates after first menu entry.
The probe compares visible RGB565 bytes and ignores identical updates
and padding. It uses wall time including host and instrumentation cost.
The test advances a synthetic guest clock and runs headless. The counts
do not establish display refresh or distinct simulation steps.

| Local run | Changed updates | Seconds | Updates/s | p95 ms | Max ms | Intervals above 8.33 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| RA2 -O0 | 489 | 21.01 | 23.23 | 100.67 | 2606.15 | 402/488 |
| Yuri -O0 | 546 | 16.38 | 33.28 | 51.42 | 2793.90 | 365/545 |
| RA2 -O2 | 489 | 15.49 | 31.50 | 64.65 | 1555.18 | 330/488 |

The optimized RA2 build used a later snapshot with 98,659 main blocks.
Other jobs ran concurrently. These observations include menu transitions
and static periods. They cannot isolate the effect of optimization.
None of these runs sustained 120 changed updates per second.

## Combining private runs

Each probe reaches only a subset of the original code. Use the locked Python
environment to record additional paths privately and merge their generated
function bodies. From a clean checkout with the A1 manifests, for example:

```sh
export PYTHON=../RecompCore/build/venv/bin/python
MEDIA=skip MISSION=all02s.map "$PYTHON" tools/aot.py build/all02s.trace --capture ra2 --trace-only
MEDIA=skip SKIRMISH=1 MAP_TEST=builtin "$PYTHON" tools/aot.py build/ra2-package --capture ra2 --merge build/all02s.trace -O2
python3 tests/translation.py
```

A matching developer cache can also be used to complete static call, jump
and continuation targets in main-program code before compiling. Repeat
`--merge` for more traces. Pass the same source traces to both commands.

```sh
"$PYTHON" tools/direct.py build/cache build/direct.trace --merge build/map-cache
python3 tools/aot.py build/combo --cache build/cache --merge build/map-cache --merge build/direct.trace -O2
```

Only use locally generated, trusted traces. Their generated C++ is compiled.
The merger rejects conflicting code for the same PC or a different mapped
program, COM data or import metadata. No dynamic translation is linked in
the final package. Static traversal does not resolve unseen indirect calls,
table targets or future file dependencies. The rebuilt guest uses 320 MiB
for the game, 224 MiB for the launcher. The host still accepts the earlier
224 MiB modules without a capacity export.

### Constructor tables

Use `tools/direct.py --virtual` with the same trusted cache and merge list
as the package builder. The pass follows contiguous executable pointers
from constructor stores in the profile's table region, up to 512 slots per
table. It follows direct successors and newly discovered tables to a fixed
point. This is static coverage, not proof of runtime reachability or
correctness. For the two gameplay caches the first pass added 19,253 RA2
and 22,546 YR blocks. Repeating with the campaign misses and latest score
traces added zero further direct or table targets (229,535 and 249,464
total blocks). Other callbacks and computed jumps still need runtime tests.

A clean staged profile also exercised a fourth-argument constructor passed
to RA2 0x40aed0 (call via EBX at 0x40aeec) and a known dialog callback.
The RA2 virtual pass now recognizes the four pushes in one translated
block and explicit pushes of known RA2 callbacks. This added nine blocks
including 0x4b25e0 (Soviet 5) and 0x4f0290 (skirmish), total 229,544.
