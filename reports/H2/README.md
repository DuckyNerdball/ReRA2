# H2 local staging and range trace

This is a private menu diagnostic. No Cloudflare account or network upload
is used. The staged tree contains local game data and generated translations.
Keep it under the ignored build directory. Only use authorized materials.
The allowlist uses verified catalogue entries and excludes EXE, DLL, saves,
personal INIs, user maps and launch scripts. Launcher configuration and COM
type-library data are required by the guest. An empty profile gets fresh
settings. The output tree is served at its own origin root.

```sh
python3 tests/stage.py
python3 tools/stage.py build/check-tree build/verify-capture --release smoke
python3 tools/serve-stage.py build/check-tree >build/stage.jsonl
# In a second terminal
REVISIT=1 node tests/browser-aot.mjs ra2 8938 800x600
python3 tools/menu_trace.py build/check-tree build/stage.jsonl >build/visits.json
```

The input is the RA2 skip build from [the AOT diagnostic](../AOT.md).
The command accepts a second independent profile directory. Each mount binds
to SHA-256 objects with 256 KiB block verification. The default omits movies.
A video run needs a media-enabled capture and `--video`. A successful build
only establishes package integrity, not gameplay or distribution rights.

| RA2 800×600 | All HTTP requests | Total bytes | Object requests | Object bytes | Distinct objects | Test elapsed ms |
|---|---:|---:|---:|---:|---:|---:|
| First visit | 197 | 85427200 | 163 | 58587593 | 49 | 45058 |
| Reload | 35 | 27101751 | 1 | 262144 | 1 | 53628 |

[Range log](ra2-menu.json). Both visits entered 226 → 256 → 258 → 256 → 226.
The same Chrome profile retained OPFS while the HTTP cache was disabled.
The second visit requested one previously untouched block from theme.mix
at byte 1310720. Times include five 6.5-second settling delays and other
local workloads. They are not a startup latency benchmark. The no-store
test server sends code and static files again. The client also touched
many map packages during skirmish enumeration. These reads require further
work before claiming minimal per-map transfer.

Outstanding H2 gates include match and campaign traces, minimal scenario
manifests, video coverage and every mission without video. No staged menu
package is a release candidate.

| YR 800×600 | All HTTP requests | Total bytes | Object requests | Object bytes | Distinct objects | Test elapsed ms |
|---|---:|---:|---:|---:|---:|---:|
| First visit | 366 | 144814685 | 328 | 93443145 | 29 | 62900 |
| Reload | 38 | 51371540 | 0 | 0 | 0 | 51400 |

[YR range log](yuri-menu.json). The combined skip build followed the same
dialog route twice and passed F10, music preference and display mode checks.
YR needs the pinned 19-byte ConquerMD.dat for its launcher event. Only this
catalogued data file is allowed from the DAT family. The repeat visit still
downloaded the Wasm and other static files from the no-store test server.

Pass one or more `--evidence path.jsonl` arguments to stage.py to enable
individual campaign starts. Use the output of tests/campaign-batch.mjs.
The version, Wasm SHA-256, mission archive, campaign dialog and advancing
simulation must match. Conflicting results keep the mission hidden. These
checks cover the start only. They do not establish that a mission can finish.

## Browser mission probe

Run the staged tree on loopback and use
`MISSION=all02s.map node tests/browser-aot.mjs ra2 8938 800x600`.
The test clicks the deployed selector and observes simulation counters on
changed Canvas updates via the optional #measure fragment. It checks F10
and exits after the opening. The [RA2 cold log](ra2-all02s.json) recorded
266 requests (162226982 bytes), including 228 object requests for 100792777
bytes from 49 objects. Over 807.2 ms the counter advanced from 1 to 26
with 31 changed updates (37.17 intervals/s). This short measurement cannot
establish either sustained FPS or visible scanout. The YR all02umd.map probe
on the initial 224679-block build reached the faction selection but then
missed 0x6ddf3e → 0x447110 despite the separate Node opening passing.

### Per-opening manifests

Use isolated Node processes to load the same staged object table with the
browser range reader and a fresh block store per mission. The transport
below supplies local 206 responses from the stage. This measures cold
byte ranges without HTTP overhead or personal installation settings.

```sh
mkdir -p build/scene-logs
python3 tools/stage.py build/next-stage build/next-ra2 build/next-yuri --release next
for game in ra2 yuri; do
  STAGED_TREE=build/next-stage TRACE_DIR=build/scene-logs \
    node tests/campaign-batch.mjs build/next-$game > build/$game.jsonl
done
python3 tools/stage.py build/scenes build/next-ra2 build/next-yuri --release next \
  --evidence build/ra2.jsonl --evidence build/yuri.jsonl --traces build/scene-logs
```

For each profile, common.json contains blocks read in every accepted opening and any supplied skirmish probe.
Each campaign/<mission>.json adds only the ranges outside the intersection.
Adjacent ranges are joined and the last partial block is preserved. These
are observed transfer lists, not complete dependencies for offline play.
The runtime still fetches uncached ranges on demand. Keep the object store
intact. Stage generation rejects missing traces and mismatched Wasm hashes.

### Merged-build browser retry

Both second missions passed using the merged standalone Wasm, an empty
profile, no video archives and the stage transport. Both F10 checks passed.
The samples count changed primary updates, including the initial change.
Rates use the intervals between those changes. Neither sample meets 120 FPS.

| Cold visit | Requests | Total bytes | Object requests | Object bytes | Objects | Simulation ticks | Updates | ms | Updates/s |
|---|---:|---:|---:|---:|---:|---|---:|---:|---:|
| [RA2](ra2-next-all02s.json) | 267 | 166336498 | 229 | 101054921 | 49 | 1–25 | 30 | 780.7 | 37.15 |
| [YR](yuri-all02umd.json) | 627 | 241036189 | 589 | 170775625 | 29 | 1–15 | 16 | 601.4 | 24.94 |

### Local package audit

Run `node tools/audit-stage.mjs build/scenes --all-openings` on the private
tree. Omit the last option for an incomplete sweep. Both precompiled modules
per game must compile with only the host's supported imports. The audit checks
code hashes, data headers, save metadata, all block digests, whole object
hashes and the absence of unexpected files under objects/. The two-profile
skip tree contains 82 objects, 912,288,873 bytes from 1,248,354,084 logical
bytes across 95 mounts. Deduplication saves 336,065,211 bytes.

**Local test only.** This check cannot establish rights, mission completion,
frame rate, mod compatibility, or production readiness. No credentials or
cloud operations are used. The static shell expects same-origin range reads at
`/objects/sha256/<prefix>/<digest>`. For any later authorized bucket handoff
preserve the `objects/` prefix, original bytes, HTTP 206 and Content-Range.
Keep site code, generated sources, compiled modules, local installation files,
personal settings, saves and traces outside the resource bucket. Local-only
content must stay local. Never sync the entire build directory.

### Adding menu and skirmish measurements

Run the two Chrome cold and repeat tests against one staging server, writing
a single JSONL log. Use the two staged score logs from D3. After both probes
succeed and before assembling the final tree, run

```sh
python3 tools/scene_logs.py build/final-check build/menu-final.jsonl reports/D3/staged.json build/final-logs
```

This requires the measured build and score log hashes. The first browser
visit per profile supplies menu.json. It includes entering skirmish setup and
returning to the menu. The synthetic two-player field supplies the additional
ranges in maps/flat-field.json and its shared blocks move to common.json.
The field remains local. No user map is published.

### Local handoff tree

The ignored `build/local-standalone` tree uses RA2 229,544 blocks and YR
249,464 blocks. [Final menu visits](menu-final.json) used the same two
builds and input host, cold and then warm at 800×600. RA2 fetched 58,849,737
object bytes and then zero, YR 93,181,001 and then 262,144. F10 and the
display settings test passed on both. These numbers exclude application code.

All 40 campaign openings and both synthetic skirmishes reconstructed the
recorded cold block sets exactly from the common and per-scene manifests,
with no overlap. RA2 has 268 common blocks and 112–183 additional blocks.
YR has 426 common blocks and 149–278 additional blocks. Menu captures are
independent. This demonstrates reproducibility of these traces, not a
minimum working set or a complete offline release.
