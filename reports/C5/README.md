# C5 — RA2 startup on the shared compatibility host

Use the local A1 inventories, locked Core checkout and toolchain from C3.
No guest binaries or frames are part of the report.

```sh
export PYTHON=../RecompCore/build/venv/bin/python
GAME=ra2 MEDIA=skip "$PYTHON" tools/startup.py
GAME=yuri MEDIA=skip "$PYTHON" tools/startup.py
GAME=ra2 MEDIA=video "$PYTHON" tools/startup.py
"$PYTHON" tests/files.py
python3 tests/milestones.py
```

The RA2 launcher (596ac84633bc, 0x40787f) requested GAME.EXE after 37
distinct imports. The latter (fe67fdac5073, 0x785aa0) has separate CRT
initializers, virtual tables, dialog procedures and thread callbacks. Both
profiles use the shared host and load their own verified COM server.
The diagnostic exposes one fixed C drive. Volume metadata comes from
the FAT16 boot sector, and free space is estimated from local storage
with a 2 GiB compatibility limit.

The RA2 INI has [Intro] Play=no. The video test changes that option in
a disposable RA2 overlay. Skip omits both MOVIES archives from the FAT
mount and supplies empty package directories. Tests require zero frame
copies on skip and a decoded Bink copy before the first menu on video.
Removing _BinkOpen@8 from either actual import table in memory caused
the host to reject it. No sound is sent to a playback device.

RA2 selected RGB565 at 1024×768. The first update was black. Update 4
in skip mode had SHA-256
dbb32db65c3f8732d0e7217b441daaa7aea4b5163efcf2267136cb0d25ef7efd.
A local headless Chrome run of `tests/browser.py` read back all 786,432
pixels over the pinned D9WG path with zero mismatches. This checks GPU
transfer fidelity against guest memory.

The YR skip regression handled 194 distinct imports. All four dialog
hashes and update numbers matched C3. Both profiles used a shared
temporary user directory in the skip regression. The separate file
fixture wrote overlapping INI and save names in both namespaces and
reopened them after process restart. Both original MIX archives and
per-profile overlays passed the fixture. Switching here starts fresh
guest instances. In-page switching and device focus remain separate tests.

## Menu evidence

Both RA2 runs reached dialogs 226 → 256 → 258 → 256 → 226 using mouse
messages at the button centers. The skip run handled 193 distinct
imports, and the video run handled 196. At eight million host dispatches
the latter had copied 3,560 Bink frames before entering the menu. The
previous six million dispatch budget expired during the intro. The
video diagnostic now allows up to 24 million.

The event arrays record order. The companion frame arrays record the
primary surface hash and update number at each click. A cached repeat
of skip reproduced all four hashes and update numbers. These local runs
reused generated object files and incremental translation results across
retries. The temporary caches and images were removed after verification.
C5 covers the menu round trip, ending before a skirmish starts.
