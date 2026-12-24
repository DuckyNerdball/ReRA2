# C3 — Yuri’s Revenge menu round trip

Parent 39c77d9. From the repository root with
the A1 local manifests and locked Core environment:

```sh
node tests/ansi.mjs
node tests/threads.mjs
export PYTHON=../RecompCore/build/venv/bin/python
MEDIA=skip "$PYTHON" tools/startup.py
MEDIA=video "$PYTHON" tools/startup.py
```

The diagnostic builds RA2MD.EXE (4c5678a72d28) and GAMEMD.EXE
(7b8a068535d6) in separate Wasm instances, with BLOWFISH.DLL (68e4896b1fc0)
relocated into the latter. Set TRACE=1 for first dispatches and file opens.
The FAT mount checks files against the YR inventory. Skip runs omit the
movie archive extents. A ten-byte empty MIX directory satisfies the engine's
mandatory package check. Omitting the logical filename caused initialization
to fail. Skip runs also decline BinkOpen for embedded logos. Video runs need
local ffmpeg with Bink video and audio decoders.

The launcher issues CreateProcessA, waits on events and posts a thread
message. Sharing its named objects and inheritable mapping is necessary.
Starting GAMEMD alone led to CRT teardown. No host registry or network
is used. The diagnostic assumes Windows 98 SE and CP1252. The interpreter
boundary uses cooperative x86 contexts, shared guest memory, thread-local
stacks, FS, TLS, error state and callback stacks. Thread priority is recorded
only. Memory, multimedia and COM APIs implement subsets observed at startup.

## Evidence

The previous single-threaded checkpoint stopped at CreateThread (0x7b8524).
The new run dispatched 0x7b8610, waited on the mutex, released it and slept.
The thread fixture checks timeout, event reset, independent TLS, join and exit
code. Actual guest code registered its window procedure, selected 800×600
RGB565, created the primary surface and progressed through audio setup.

Development captures were read back in headless Chrome with
`python3 tests/browser.py <temporary-frame.rgb565>`. Both passed 480,000
pixel comparisons against the guest RGB565 data through the pinned D9WG
backend. The first update was black. First nonblack frame SHA-256 values:

- Video, opening logo, update 5: 1b963444feca9c94ebf46b77e8b71598a40f9c5918ee85ea650518b8498c7285
- Skip, loading screen: 79c2806bec83bbd6cd9033de42e57c3c5f0be41393f60e23b65874cd7d65d7e8

These checks cover guest-to-GPU fidelity. A separate read-only Win98
cold boot with COMPARE_FRAME pointing at the skip capture found the exact
loading screen, 0 differences in 480,000 pixels. Escape was pressed during
the original intros. The closest sample for the moving logo in a separate
run differed in 10,503 pixels. Movie samples were not frame-aligned.

## Menu

The diagnostic validates the two original dialog templates before entry.
The guest's own CreateDialogIndirectParamA calls identify the templates by
address. Auxiliary dialog 198 is logged separately. The game processes
WM_INITDIALOG, enumerates the controls and subclasses them. With WM_MOUSEMOVE, WM_LBUTTONDOWN and WM_LBUTTONUP
sent to the enabled buttons at their center coordinates the observed sequence was:

    226 → 1667 → 256 → 1401 → 258 → 1472 → 256 → 1670 → 226

This passed A5 for skip and video. The back action wrote RA2MD.INI to
the temporary user overlay. All files in the disk images remain read-only.
The skip run mounted no video archive extents and made no Bink frame copies.
The game still checks for embedded menu BIK files in LANGMD.MIX.

The clean runs handled 194 distinct imports in skip mode and 197 in
video mode. All 13 Bink imports are checked before execution. The test
waits six simulated seconds per dialog, checks the target button is visible
and enabled, and sends the mouse messages to its HWND. It does not use
physical mouse input or a browser event loop. The executable, launcher and
DLL run in Node-hosted Wasm. The WebGPU test runs separately in Chrome.

The files skip.json and video.json contain the ordered A5 events. The
corresponding -frames.json files record primary-surface update numbers and
SHA-256 before each input. The single-player screen was identical on return
in each mode. The skirmish screen matched across both modes. WebGPU readback
matched all 480,000 pixels for each main menu and the skirmish screen.
The disabled-video menu has a static background instead of an animated logo.
The sound hooks expose PCM and buffer events. Audible playback was not tested.

To reproduce the pixel checks, use a fresh temporary directory and remove
it after the test. Follow reports/A4.md for Win98 launch and shutdown.
Press Escape during the intros for the loading-screen comparison.

```sh
tmp=$(mktemp -d)
MEDIA=skip CAPTURE=1 PYTHONPATH=tools "$PYTHON" -c 'import sys, startup; startup.main(startup.Path(sys.argv[1]).resolve())' "$tmp"
python3 tests/browser.py "$tmp/0.rgb565"
python3 tests/browser.py "$tmp/2.rgb565"
COMPARE_FRAME="$tmp/skip.rgb565" python3 tools/coldboot.py yuri
```

The default tools/startup.py entry point cleans its build and user overlay
automatically. No extracted assets or translated game blocks are checked in.
