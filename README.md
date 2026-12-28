# ReRA2

A static recompilation of Red Alert 2/Yuri's Revenge/Mental Omega to WASM.

## How to Run

### Browser

[Play ReRA2 on GitHub Pages](https://maplerecompile.github.io/ReRA2/) in Chrome or Edge. Choose a game and start a campaign or skirmish. The browser downloads and caches compressed resources on demand. The first launch can take several minutes, especially for Mental Omega. The web build includes menu videos and skips campaign movies. Web and desktop saves belong to separate browser origins. Use **Saved games** to export and import them.

### Desktop

1. Install Python 3.11 or newer and Chrome or Edge.
2. Download [ReRA2-wasm.zip](https://github.com/MapleRecompile/ReRA2/releases/latest/download/ReRA2-wasm.zip) from [Releases](https://github.com/MapleRecompile/ReRA2/releases/latest) and extract the entire archive.
3. On Windows, double-click `start.bat`. On macOS or Linux, run `sh start.sh` from the extracted folder. The script opens [the local launcher](http://127.0.0.1:8941/) in your default browser. If no tab opens, follow the link in Chrome or Edge. Keep the terminal open while playing.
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

Press **Esc** to release the pointer and open the in-game menu. Press **F10** for player settings. Saves live in the browser. Export backups from **Saved games** before clearing site data. Press **Ctrl+C** in the terminal to stop the launcher.

## LAN/Multiplayer

Both players should use the same release and game. Open **Multiplayer** and choose the same tab.

- **LAN** — The browser uses the shared discovery service when the local directory is unavailable. For desktop discovery, install the optional dependencies on both computers before starting the launcher. Run `py -3 -m pip install -r requirements.txt` on Windows or `python3 -m pip install -r requirements.txt` on macOS or Linux. Allow local network access. If the room does not appear, use **Direct Connect** with the lobby's LAN address and port `8942`.
- **Internet** — Enter a nickname and use the shared lobby. The lobby handles signaling. Players connect directly over WebRTC, so some network configurations can prevent a match from starting.

One player selects **Create room** and chooses a map. The other joins the room. Both players select **Ready up**, then the host selects **Start game**. Changing the map resets readiness. If the guest lacks a custom map, the host sends it at match start and the guest can reuse it later.

Multiplayer is experimental. Two-player starts, vehicle movement and construction yard deployment have been tested. Other commands may interrupt the match.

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

### GitHub Pages

After building the desktop ZIP, run the following commands from the repository root with GitHub CLI, npm, unzip and shasum installed. Use an empty output directory.

```sh
bash tools/build_pages.sh
python3 -m http.server 8080 --bind 127.0.0.1 --directory build/pages
```

Open [the local site](http://127.0.0.1:8080/). The build verifies the [resource archive](https://github.com/MapleRecompile/ReRA2/releases/tag/pages-content-1), checks each decoded file against the desktop manifest and enforces an 850 MiB limit. GitHub Actions deploys the static site after the desktop tests pass on main. The multiplayer services remain separate.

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
