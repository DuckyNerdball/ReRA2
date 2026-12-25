# C6 simulation observations

The local Win98 launches used the A4 disks and the read-only v86 harness.
The Wasm launches used the same profile inputs and guest simulation counter.
Neither wall time nor the number of DirectDraw updates is a simulation frame.
The measurements below concern gameplay. See [media](media.md) for the
sound and focus checks, and [skirmish](skirmish.md) for RA2 input coverage.

## Infantry

A single starting, unpromoted American GI standing undeployed was ordered
to force-fire on a stationary friendly Grizzly at 300 HP. No other unit was
ordered to attack. The initial horizontal offset magnitudes in map cells
were 3.75 and 0.25, with axes transposed in the RA2 Wasm run.
Each pair used its own default skirmish rules, not a shared rule override.

| Build | Trace | First damage | Destroyed | Elapsed ticks |
|---|---|---:|---:|---:|
| RA2 | [Win98](ra2-native-damage.csv) | 1085–1086 | 3354 | 2268–2269 |
| RA2 | [Wasm](ra2-wasm-damage.csv) | 216 | 2497 | 2281 |
| YR | [Win98](yuri-native-damage.csv) | 4322 | 6609 | 2287 |
| YR | [Wasm](yuri-wasm-damage.csv) | 360 | 2630 | 2270 |

The first data row gives the baseline. Each following row records the
earliest possible tick of a change, the tick it was observed and remaining HP.
An empty final HP means the object had disappeared at the sample. A transition
to explicit zero was sampled in RA2 Wasm. The final 3 HP loss is inferred
when removal precedes sampling. Do not infer an exact tick where the two
bounds differ. In particular the two YR Win98 intervals 4596–4597 and
6097–6098 contain an unobserved tick.

The YR runs both took 100 hits with 3 HP per hit and 22–25 ticks between
successive precisely timed hits. Per-hit timings differ. No identical
seed or synchronized command stream was established for these separate
matches, so these measurements alone cannot establish a cause or deterministic
equivalence.

## Collecting a local sample

Use an empty output path for each launch. Run `FRAME_TRACE=1 python3 tools/coldboot.py yuri`
as in A4 for Win98. The trace goes to `build/yuri.jsonl`. For a translated
skirmish set `SIM_TRACE` to a new output file when running `tools/startup.py`
with `MEDIA=skip SKIRMISH=1` and the chosen GAME. Use one pass at a time.
The production smoke test alone does not give the force-fire and tank orders.
Local probes for these tables used the same guest input methods with an
interactive pause between orders. The raw traces and screenshots are temporary.

The Win98 sampler checks the instruction writing the counter and reads the
active page tables. The Wasm sampler observes the same guest fields after
a dispatch. The initial acquisition used 10 ms host sampling in Win98.
The current probe polls at 4 ms and keeps a smaller selection of fields.
Background throttling and VM scheduling can still leave gaps.
The observed frame variables are 0xa40d2c and 0xa8ed84. Vectors are in
infantry, vehicle, building and factory order. Object addresses are session
specific and can be reused. Limit extraction to the lifetime of one object.
Example from the YR Win98 session, before deleting the local raw trace:

```sh
python3 tools/frame_events.py yuri build/yuri.jsonl damage 100143076 4321 6609
python3 tools/frame_events.py yuri build/yuri.jsonl tank 100709252 13645 14371
node tests/observe.mjs
```

## Tank production

Both games used America, one war factory, positive power, a clear factory
exit and a single 700-credit Grizzly order with sufficient funds. The
counter here starts at the first observed stage 0 with the unit allocated,
not the wall time of a mouse click. Stage 54 completes production. The
following tick releases the unit from the queue into the map. Animation
and subsequent motion are separate from this event. The Win98 RA2 player
had lost some other buildings by production time, as detailed in the
[RA2 observations](ra2-native.md). Both power meters remained green.

| Build | Trace | Order | Ready | On map | Production ticks |
|---|---|---:|---:|---:|---:|
| RA2 | [Win98](ra2-native-tank.csv) | 16258 | 16690 | 16691 | 432 |
| RA2 | [Wasm](ra2-wasm-tank.csv) | 7098 | 7530 | 7531 | 432 |
| YR | [Win98](yuri-native-tank.csv) | 13646 | 14293–14294 | 14295 | 647–648 |
| YR | [Wasm](yuri-wasm-tank.csv) | 7767 | 8415 | 8416 | 648 |

The order-to-map intervals match within each version, 433 and 649 ticks.
The YR Win98 trace first observed readiness at 14294. Tick 14293 was
missing, so the exact completion tick is uncertain. Stage 13 appeared
one tick ahead of the nominal 12-tick spacing in that run. The sampler
can observe a field update within a simulation step. These observations
do not justify changing the rules in either version. The RA2 Win98 sample
has 27 uncertain damage ticks. Its observed hit intervals span 20–25 ticks
versus 22–24 in Wasm. See [RA2 conditions](ra2-native.md).

Run `python3 tests/frames.py` to check the eight tables. These are observed
transitions, not independently simulated results. Cross-version equality
is not expected. The YR Wasm run used an interactive driver, a private
translation cache and the C5 host baseline. The C6 host also passed the
separate C4 production regression. Neither run establishes 120 FPS.
