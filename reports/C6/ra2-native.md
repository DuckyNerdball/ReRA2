# RA2 1.006 guest observations

A4 cold boot, Single Player → Skirmish → Isle of War (2). America vs one random Easy Enemy, speed 6, 10000 credits, unit count 10, default options. These are simulation ticks in a single run. The probe polls asynchronously. Each CSV row gives an inclusive transition interval from the first possible tick after the last unchanged sample through the first observation. Blank fields indicate absence from the sampled list.

* **Damage.** Select only the standing GI at (135.75, 76.25), object `0x7f90c98`. Ctrl-click the friendly Grizzly at (139.5, 76.5), object `0x7f904c4`. Both start at z = 416. The GI stayed at 125 HP in place. The tank fell from 300 to 297 at tick 1085–1086 and continued in steps of 3 to 3 HP at 3330. It disappeared at 3354. The last hit is inferred from disappearance. No zero HP sample was observed.
* **Production.** Deploy MCV, build power plant, refinery, barracks, second power plant and one war factory. Enemy action removed the first plant, refinery and barracks before the order. The power meter was green. Order one Grizzly, object `0x799ed90`, for 700. Progress 0 through 54 fits an eight-tick step from 16258 through 16690. The object already had 300 HP and zero coordinates while queued. At 16691 the queue entry disappeared and the tank had nonzero coordinates. During combat it lost 36 HP at 16721, before finishing its exit at 16788. Use only the production interval for timing comparisons. CSV coordinates are raw integers, with 256 units per horizontal cell.

Extraction from the temporary local probe output, discarded after verification, used the following commands from the project root.

```sh
python3 tools/frame_events.py ra2 build/ra2.jsonl damage 0x7f904c4 1083 3354 > reports/C6/ra2-native-damage.csv
python3 tools/frame_events.py ra2 build/ra2.jsonl tank 0x799ed90 16257 16788 > reports/C6/ra2-native-tank.csv
```

Select the observed object addresses and tick bounds again for each run.
