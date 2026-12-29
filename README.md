# ReRA2

A static recompilation of Red Alert 2/Yuri's Revenge/Mental Omega to WASM.

## How to Run

### Browser

Run [ReRA2](https://maplerecompile.github.io/ReRA2/) in browser. The browser downloads and caches compressed resources on demand. The first launch can take several minutes. Use **Saved games** to export and import game progress.

### Desktop

1. Install Python 3.11 or newer and Chrome or Edge.
2. Download [ReRA2-wasm.zip](https://github.com/MapleRecompile/ReRA2/releases/latest/download/ReRA2-wasm.zip) from [Releases](https://github.com/MapleRecompile/ReRA2/releases/latest) and extract the entire archive.
3. Double-click `start.bat` or run `sh start.sh` from the extracted folder. The script opens [the local launcher](http://127.0.0.1:8941/) in your default browser.
4. Choose a game, click **Select installation folder** and select the folder containing that game's files.

The extracted ZIP contains the following files and folders.

```text
ReRA2-wasm/
├── start.bat
├── start.sh
├── start.py
├── serve.py
├── lan.py
├── discovery.py
├── requirements.txt
├── README.txt
├── LICENSE
├── licenses/
├── web/
└── engines/
    ├── ra2.wasm
    ├── ra2-launcher.wasm
    ├── yuri.wasm
    ├── yuri-launcher.wasm
    ├── omega.wasm
    ├── manifest.json
    └── checksums.json
```

### Game files

You can select your existing installation directly. No files need to go into `web/` or `engines/`. If you prefer a portable setup, create a separate folder for each game next to `start.bat`, copy the files below and select that folder in the launcher. Keep archives intact and preserve subfolders.

**Red Alert 2** — Select the installation root containing `ra2.mix`. Include all the original `.mmx` maps.

```text
RA2/
├── ra2.mix, language.mix, theme.mix, expand01.mix
├── maps01.mix, maps02.mix, multi.mix, wdt.mix
├── ra2.csf, ra2.lcf, ra2.tlb, blowfish.tlb, subtitle.txt
└── *.mmx
```

**Yuri's Revenge** — Select the installation root containing both `ra2.mix` and `ra2md.mix`. A combined installation can serve both games if it contains both sets of files.

```text
Yuri/
├── ra2.mix, language.mix, ra2md.mix, langmd.mix
├── cameomd.mix, expandmd01.mix, expandmd02.mix, mapsmd03.mix
├── marble.mix, multimd.mix, thememd.mix
├── ra2.lcf, ra2.tlb, blowfish.tlb, ra2md.csf, ra2md.lcf, yuri.lcf
├── conquermd.dat, game.fnt, subtitle.txt, subtitlemd.txt
├── amazon.mmx, eb1.mmx, eb2.mmx, eb3.mmx, eb4.mmx, eb5.mmx, invasion.mmx
└── game.yrm, *.yro
```

**Mental Omega 3.3.6** — First select your **Yuri's Revenge** folder as described above. Then return to the game list, choose **Mental Omega** and select the patched mod folder. Keep the two installations separate.

```text
Mental Omega/
├── expandmo95.mix, expandmo96.mix, expandmo97.mix, expandmo99.mix
├── mapsmo03.mix, movmo03.mix, multimo.mix, version
├── INI/                      (entire folder)
├── MapsMO/                   (Standard, Cooperative and Challenge)
└── Resources/
    └── GameOptions.ini
```

If the launcher reports missing files, click **Show missing files**. It checks file contents against the [installation manifest](profiles/desktop/versions.json). A version mismatch means the file differs from the expected copy. Game data and campaign movies are separate from the download.

Switching apps or tabs keeps the game and audio running unless the browser or system suspends the page. Press **Esc** to release the pointer and open the in-game menu. This pauses single-player games. Press **F10** for player settings. Saves live in the browser. Export backups from **Saved games** before clearing site data. Press **Ctrl+C** in the terminal to stop the launcher.

## LAN/Multiplayer

All players should use the same release and game. Open **Multiplayer** and choose the same tab.

- **LAN** — The browser uses the shared discovery service when the local directory is unavailable. A room appears after a direct handshake. If local checks fail, browsers on the same public IPv4 or IPv6 /64 can retry using Cloudflare STUN. This can reveal your public address to peers and can connect different networks sharing a proxy. Only join trusted rooms. Different exits can still use mDNS and paired private addresses. LAN never uses TURN. If automatic discovery fails between web players, choose **Direct Connect**, enter the host computer's private IPv4, and select **Web host**. Both web players still need the discovery service. To pair a trusted host, check **Remember this web host** before connecting and join the room. The guest browser saves the private address and public key locally. Both players should keep the same browser profiles and host role. Pair again after a change of address or browser storage. Use **Forget paired hosts** to remove all saved hosts. For desktop discovery, install the optional dependencies on both computers before starting the launcher. Run `py -3 -m pip install -r requirements.txt` on Windows or `python3 -m pip install -r requirements.txt` on macOS or Linux. Allow local network access. For a desktop-hosted directory, **Direct Connect** accepts the lobby's LAN address and port `8942`.
- **Internet** — Enter a nickname and use the shared lobby. The lobby handles signaling. WebRTC tries local candidates, a verified paired private address if available, then Cloudflare STUN. If direct setup fails, a configured Internet server can request short-lived TURN credentials subject to the [relay budget](reports/W2/README.md). A blocked or unavailable relay can still prevent a match from starting.

After loading, each player starts by sending commands two simulation ticks ahead on LAN or four on Internet. Repeated waits can increase this to 12 ticks. Recurring long delays or bursts can extend it to 32 ticks. The buffer gradually shrinks when conditions improve. A larger buffer adds input delay but keeps the simulation moving through brief network stalls. All players still need every input batch in order.

If the buffer reaches 32 ticks and the game still stalls, LAN and Internet clients automatically space out simulation steps based on how quickly complete inputs arrive. The host’s Game Speed setting stays in effect as the upper limit. The client relaxes pacing as the queue refills. This can reduce the average speed and add input latency on a slow link. Solo play is unaffected.

Open [the game with network statistics](https://maplerecompile.github.io/ReRA2/#net) or press **Ctrl+Shift+F9** during a match to toggle statistics. The display shows the connection path, round-trip time when available, simulation ticks per second, input buffer depth (Ahead), time spent waiting for complete batches (Wait) and the longest completed wait in the last sample (Peak). While pacing is active, Pace shows the temporary target in ticks per second. Wait and Peak exclude scheduled pacing time. A slow peer can also cause waits.

The host selects **Create room** and chooses a map. LAN and Internet rooms support 1–8 players within the selected map’s limits. You can start alone on maps that allow one player. Everyone selects **Ready up**, then the host selects **Start game**. Before starting, the host can adjust Game Speed, Credits and Unit Count using the same ranges as Skirmish. The host can also toggle Short Game, MCV Repacks, Crates Appear and Superweapons. Mental Omega maps and modes can force specific rules. Changing the map or these settings clears everyone’s ready status. The host sends missing custom maps directly to guests at match start.

The loading panel shows a separate progress bar for each player. It stays visible while the game engine loads the battlefield. The host waits for the first simulation input from every player before releasing the match. A timeout ends the launch.

Multiplayer is experimental. Local tests cover starts with up to eight players. Two-player tests cover movement, MCV deployment, construction, infantry production, combat orders, repairs and building sales in Red Alert 2 and Yuri’s Revenge. Full matches and mod-specific commands still need testing.

## How to Build

Install Python 3.11+, Node.js 22+ and Emscripten 7.0.5. The repository includes the [generated C++](generated/src/), [static data](generated/static/) and [runtime headers](core/). Building all five modules requires no game installation or separate RecompCore checkout.

```sh
git clone https://github.com/MapleRecompile/ReRA2.git
cd ReRA2
source /path/to/emsdk/emsdk_env.sh
python3 -B tools/source_build.py build/engines -j 4
node tools/verify_static.mjs build/engines
python3 -B tools/package_zip.py
python3 -B tests/portable.py build/ReRA2-wasm.zip
```

The build checks each module against [the expected SHA-256 hashes](generated/targets.json). Use `-j 2` to reduce parallelism. The player ZIP is written to `build/ReRA2-wasm.zip`. [GitHub Actions](.github/workflows/build.yml) tests the same ZIP on Linux and Windows before publishing it with a SHA-256 checksum on [Releases](https://github.com/MapleRecompile/ReRA2/releases).

## Using RecompCore

ReRA2 uses [RecompCore](https://github.com/MapleRecompile/RecompCore) to translate x86 code into C++. The normal build compiles the checked-in source snapshot. Only developers working on translation need the external tools.

For translation work, place RecompCore beside ReRA2 and its [recomp-kit](https://github.com/veritr1x/recomp-kit) dependency under `RecompCore/vendor/recomp-kit/`. Use clean checkouts at the revisions in [sources.lock](sources.lock). From the ReRA2 root, set up and verify the translation environment.

```sh
python3 -m venv ../RecompCore/build/venv
export PYTHON=../RecompCore/build/venv/bin/python
"$PYTHON" -m pip install -r ../RecompCore/requirements.txt
test "$(git -C ../RecompCore rev-parse HEAD)" = "$(awk '$1=="RecompCore"{print $2}' sources.lock)"
PYTHONPATH=../RecompCore "$PYTHON" -c 'from recompcore.dependencies import checked_kit; print(checked_kit())'
```

ReRA2's own code is licensed under [AGPL-3.0-only](LICENSE). Third-party components retain their respective licenses. Game content belongs to its respective owners.

This product includes software developed by the Ares Contributors.

## Project Structure

| Path | Purpose |
| --- | --- |
| [generated/src/](generated/src/) | Recompiled C++ for the three games and two launchers |
| [generated/static/](generated/static/) | Static data definitions and memory layouts for the five WASM modules |
| [core/](core/) | RecompCore and recomp-kit runtime headers used during compilation |
| [web/](web/) | Browser interface, rendering, input, audio, saves and networking |
| [profiles/](profiles/) | Game version profiles, installation manifests and desktop interface assets |
| [tools/](tools/) | Translation, source builds, validation and ZIP packaging |
| [tools/pages/](tools/pages/) | Static browser launcher, compressed resource reader and XZ worker |
| [tools/download/](tools/download/) | Desktop launchers, local file selection and LAN discovery |
| [worker/](worker/) | Cloudflare Workers for multiplayer discovery and signaling |
| [tests/](tests/) | Build, browser, multiplayer and portable player tests |
| [docs/](docs/) | Design notes, build instructions and project plans |
| [reports/](reports/) | Test results, coverage reports and performance measurements |
| [.github/workflows/](.github/workflows/) | Automated builds, cross-platform tests, GitHub Releases and Pages deployment |
