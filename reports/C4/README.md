# C4 — YR skirmish verification

Base 23cf0b2. The same verified local inputs as C3 are required, including
RA2MD.EXE 4c5678a72d28, GAMEMD.EXE 7b8a068535d6 and BLOWFISH.DLL 68e4896b1fc0.

```sh
node tests/registry.mjs
node tests/threads.mjs
node tests/ansi.mjs
MEDIA=skip SKIRMISH=1 ../RecompCore/build/venv/bin/python tools/startup.py
```

C4 requires a playable match through settlement. This diagnostic uses the
C3 guest window procedures and mouse messages at the enabled buttons'
centers. It stops on unresolved imports or untranslated code. It does not
use physical browser input. Development reruns reused temporary translated
modules with the same guest build. No such modules are tracked.

The first three screens agreed with C3's skip hashes. At update 1408
button 1559 (GUI:StartGame) on dialog 258 received the mouse sequence.
WM_COMMAND for that button was observed at simulated time 59536 ms.
The next update retained the setup hash. Update 1410 changed to
`c60c074875c2d77f49a7068514eff01a7f77a94166eae189870d00bb3081d986`.
These are primary-surface updates, not simulation ticks.

The 192-page extension area ran out at 0x42f892. The skirmish diagnostic
reserves 1024 pages and checks longer virtual tables on misses. Calls at
0x5f4fa8 and 0x6f6d27 use slots +0x1b4 and +0x488. The engine also calls
CLSIDFromString and activates its own registered COM class. Without local
factory selection, HRESULT 0x80040154 caused a C++ exception at 0x7d2f92.
The diagnostic now queries the guest factory and releases its interface.
The CLSID parser handles canonical GUIDs and null input only.

After resolving the indexed renderer table used at 0x756843, we observed
a live 1024×768 RGB565 battlefield with an Allied MCV, tanks, infantry,
terrain and sidebar. Credits counted up to 10000. A diagnostic at the
default start location moved the pointer to (524,299), then pressed and
released the left mouse button. Update 2350 showed the vehicle's selection
brackets, health bar and deployment cursor. SHA-256 of that update was
`bd4a193717a8c31895c5367c71fa95dd989774247d075dbfd9b52584d6b5ed2c`.
The next click exposed a missing callback at 0x50631f. The two callers
passing that callback were identified independently in the mapped image.

## Production and movement

The default map was The Alamo (2). The roster showed one Computer
opponent and the player. An opponent on the roster does not establish AI
activity or combat. The initial credit count animated through 8580 before
settling at 10000, matching the guest-written [Skirmish] Credits setting.
The MCV unfolded into a construction yard. The first power plant entered
production, displayed Ready, showed a blocked preview and then an all-green
site, and appeared beside the yard. The power meter and available icons
changed. A barracks was built on the other side. The player opened the
infantry tab, trained a GI, selected the new soldier at the exit and moved
him southeast. The observed balance went 10000 → 9200 → 8700 → 8500.

The development run sent the 44 mouse steps through the desktop queue.
The saved frame samples were checked against the final driver separately.
`production.json` records the matching primary updates relative to
StartGame, their SHA-256 and the first 16 hex digits of each RGB565 region
hash. See tests/skirmish.mjs for pixel regions, prerequisites and deadlines.
These are visual observations, not a guest event trace. They are specific
to the skip path, default placement and 1024×768 battlefield. Other sizes
or map settings require new observations. The test ends on the player list
and cannot establish C4 acceptance.

## Save diagnostic

```sh
node tests/compound.mjs
node tests/filetime.mjs
MEDIA=skip SKIRMISH=1 PROBE_SAVE=1 ../RecompCore/build/venv/bin/python tools/startup.py
```

A separate run clicked the options button (980,27), reached the six-button
options dialog, and pressed Save Game (1311). The game opened the Save
dialog (1735 and 1670). Its list initialization required FILETIME conversion.

In the integrated save run the frame counter at 0xa8ed84 (increment and
store at 0x55de7e and 0x55de81) stayed at 344 for the two simulated
seconds before pressing 1311 at update 2259. The game opened 692 and
accepted 1735 at update 2274. The save was written via the guest's own
IPersistStream implementations to yuri/save0029.sav, 771584 bytes,
SHA-256 `394b753c2d2bd1c122eadc56d1350d29e620043f5f82770d1e9691ddcfb9a11e`.
The clock-dependent metadata makes this hash run-specific.

The load test uses another Node process with the same temporary user
directory and excludes preexisting saves from the read-only inventory so
that the new one is the only choice. The guest went through 226 → 1667 →
256 → 1673 → 183 → 1039, read the compound file, used OleLoadFromStream and
returned to a 1024×768 battlefield. Update 1596 showed the expected 10000
credit region and simulation frame 438. The primary hash was
`2cb0a1d6b67fb0d9868ad49ce653df54725fbf9ebe3453abf9a3177532df19c5`.
This was an early save before construction. A prior development run was
also inspected visually after reload. These checks do not prove full
state equality or interoperability with Win98. The storage subset handles
flat version 3 compound files and the observed SummaryInformation types.
Large files requiring additional DIFAT sectors are unsupported. The save
and reload processes were run separately with cached translations.
A fresh build using the command above also passed both processes in succession, reproducing the update 1596 hash and simulation frame 438.

## Separate combat and defeat run

The development input driver started another skip run and clicked the
right-hand options control (980,27). The game opened 181, then 1314 led to
182 and pressing 1737 returned to 258 with the original setup hash. This
was the abort route. It did not show scores. Selecting 1559 again started
a match at the other starting position. The input driver deployed the
MCV near (340,366), used P to select the combat group, and sent them
north and east with left clicks and screen-edge scrolling. The red
opponent had built a base. Red and blue units exchanged fire around
the buildings. The attack targeted (585,75) at that camera position.
A 1024×768 primary sample from combat had SHA-256
`ffe40df0e75267747bcd98d47c9f08d03106f94ce18115c69868237549f13a94`.

The H key centered the camera on the player's construction yard. Selecting
the sell tool at (957,182) and the sole yard at (338,354) ended the short
game. The 800×600 Skirmish Score screen showed Game 1, time 00:02:36.

| Player | Kills | Losses | Built | Score |
|---|---:|---:|---:|---:|
| Computer | 9 | 9 | 12 | 9847 |
| New Player | 9 | 15 | 0 | 900 |

The score sample SHA-256 was
`0f28dbd45a6561413a98f086c151d5e64a8af580664ab6eacb550568efd5bb80`.
The diagnostic stopped on a concurrent read of a temporary input file
before Continue (1745). The numbers are for this separate run, not for
the power plant and barracks run. The camera and order timing depended
on visual observations. This run does not establish automated combat
replay. The ordered commands used by the temporary interactive driver are in
combat-inputs.json. They record minimum delays, not the time spent by the
operator inspecting intermediate screens.
