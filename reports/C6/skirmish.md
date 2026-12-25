# Local skirmish diagnostics

RA2 uses the pinned C3 installation at 1024×768 with its existing American side, 10 starting units, 10,000 credits and short game. The launcher requested game.exe after 37 imports. Mouse messages reached controls 1667, 1401 and 1559 at primary updates 472, 972 and 1442. The guest acknowledged StartGame at virtual time 58728 ms.

The initial run stopped at the signed division at 0x6f4eaa. The sidebar height read from the object for SIDE2.SHP was zero. The host allocator had abandoned about 15 MiB below the COM server mapping when a 16,280,432-byte allocation did not fit. Using that gap for later allocations restored the sidebar. A subsequent run reached the end of the high heap during map loading. The host can now also allocate from the gap between the verified DLL image and the 64 MiB DirectDraw boundary. VirtualAlloc keeps 64 KiB alignment. Run `node tests/heap.mjs` to exercise the ranges without guest data.

RA2's engine increments the 32-bit simulation frame at 0x540684, writing 0xa40d2c. YR's corresponding instruction is at 0x55de81, writing 0xa8ed84. The primary presentation count includes loading and is distinct from this value. The local diagnostic sampled guest memory read-only. It recorded changed frame numbers and input times. Timing observations are valid only for the pinned versions and these settings.

## American opening and damage

At frame 204 one standing GI (object 0x3431130, internal ID 0xfc038) was selected. The diagnostic posted mouse messages with Ctrl held over the friendly Grizzly (0x342f6c0, ID 0xfc034). Starting coordinates in cells were (131.75, 84.25) and (131.5, 80.5). The first hit reduced health from 300 to 297 on frame 216. The hundredth hit reached zero on 2497. The unit left the vehicle vector on 2498. The frame log had no gaps across these events. See [damage transitions](ra2-wasm-damage.csv).

The operator deployed the MCV while the GI was firing. An early placement attempt before production completed repacked the yard and moved the vehicle. The recorded route returns the MCV to the original area and deploys again. It then builds a power plant, barracks and ore refinery. Red placement cells are avoided by moving the preview before clicking.

The RA2 [input ledger](ra2-inputs.json) stores rows of primary updates since the StartGame click, simulation frame, SHA-256 of the current RGB565 surface and an ordered action array. A scalar is the minimum number of additional updates to wait. In a tuple the first two fields are x and y. The third is 0 for move, 1 for press or 2 for release. An optional final 17 holds Ctrl. Mouse tuples are separated by at least ten updates. The development control loop paused outside the emulator to inspect the framebuffer between rows. No game data or framebuffers are included.

## Production and settlement

The player added a single war factory and a second power plant. The power meter was green before the order. The order used the Grizzly button at (968,246). The new tank at 0x3ce9e40 entered factory 0x3456d10 on frame 7098. All 54 increments occurred at eight-frame intervals. Progress reached 54 at 7530. On 7531 the factory relinquished the object and its coordinates changed from zero to (32256,20704,416). Its first further movement appeared at 7580. See [production transitions](ra2-wasm-tank.csv).

The player used the sell tool on the factory, refinery, barracks, both power plants and finally the construction yard. The last yard left the building vector at 8011. At update 17319 (frame 8073) the game displayed the game-over message. Update 18129 (frame 8101) showed Skirmish Score, Game 1, 00:03:19.

| Player | Kills | Losses | Built | Score |
|---|---:|---:|---:|---:|
| Computer | 0 | 0 | 21 | 1388 |
| [New Player] | 1 | 23 | 6 | 300 |

The score surface SHA-256 was `caf2239449726241438d3d5748d8c40824ba1316279c28e764bed6d99363265f`. The mouse sequence over Continue left the score page visible at update 18314, where the diagnostic stopped. This confirms a short-game loss through scoring. A win, return to the menu, RA2 save/reload and physical browser input remain unverified here.

```sh
GAME=ra2 MEDIA=skip SKIRMISH=1 ../RecompCore/build/venv/bin/python tools/startup.py
```

This command uses the strict replay built from the observed run. The run itself used interactive inspection and reused temporary compiled blocks. The complete automated replay has not had a second full run. A different scenario, overlay, seed or command boundary may fail the frame or image check.

## YR cross-check

With a clean user overlay, the launch and production regression reached the players screen after 9,142 primary updates. All 13 JSON records matched [the C4 production baseline](../C4/production.json) by deep equality, including primary hashes, credit patches, deployment, both placements, infantry selection and movement. The JSON SHA-256 before the final newline was `7896af7c3fc77c5626eae8d8936df354a8e43855bc6d8d994ace99b30dfe0ec0` for the indented file produced by the diagnostic. The earlier saved overlay selected a different opening and failed the selected-MCV checkpoint. The clean run used a separate directory without deleting the save.

```sh
GAME=yuri MEDIA=skip SKIRMISH=1 ../RecompCore/build/venv/bin/python tools/startup.py
```

This run used the C4 mouse sequence, the current host modules and cached translations. It did not test YR settlement. The prior save/reload test returned a restored battlefield at primary update 1596 and logical frame 438.
