# ReRA2

## 本地独立 Wasm 验证包

本机交付目录为 `build/local-standalone`，仅供本机验证，未纳入 Git。两个版本均从本地输入翻译为 C++ 再编译为 Wasm。运行时用网页宿主实现所需的 Win32、DirectDraw 和存储接口，不加载原版 DLL。网页仍需要数据文件、启动模块和游戏资源。当前包跳过视频。

```sh
node tools/audit-stage.mjs build/local-standalone --all-choices
python3 tools/serve-stage.py build/local-standalone --port 8940
```

在 Chrome 打开 [本机入口](http://127.0.0.1:8940/)，选择版本和战役。无需原版安装目录或运行时编译器。浏览器需要支持 WebAssembly 和 OPFS。停止服务可按 Ctrl+C。

首次默认英文。选择封面后可进入 Campaign 或 Skirmish，LAN 暂未接入，Mental Omega 尚未安装。运行时默认等比铺满浏览器，F10 中可返回启动页。

按 **F10 → 语言 → 中文 / English → 应用**。网页界面即时切换，选择会保存。游戏文字在下次启动时切换，中文沿用资源包内的繁体中文。语音保持原版。

- [构建说明](reports/AOT.md)与[本机资源和缓存记录](reports/H2/README.md)说明验证边界。
- [逐关记录](reports/campaign.csv)、[地图](reports/D3/README.md)和[存档](reports/S1/README.md)分别跟踪开局、计分和跨进程恢复。任务通关与连续衔接仍未验收。
- [性能实测](reports/D1/performance.md)未达到所有场景 120 FPS。当前目录不作为公开发布版本。

RA2 [框选修复](reports/D2/README.md) 使用 `build/selection-ra2`，本次抽测三关，另 23 关沿用旧版菜单记录。`--all-choices` 只核对菜单完整性，`--all-openings` 仍要求每关都在当前版本验证。保留原始构建 `build/final-ra2` 和 `build/next-yuri`。启动模块和主程序的源码分别在各包的 `launcher/src` 和 `src` 下。复现时使用下方工具链，先复制到新目录，避免覆盖已验证模块。资源树单独生成。

```sh
cp -R build/selection-ra2 build/rebuilt-ra2
python3 tools/aot.py build/rebuilt-ra2 --rebuild -O2
python3 tools/stage.py build/recheck build/selection-ra2 build/next-yuri --release local1 \
  --evidence reports/D2/final.jsonl --evidence reports/D2/selection-ra2.jsonl \
  --traces build/selection-logs --ra2-callback-base build/final-ra2
```

Cloudflare 未连接。后续仅对拥有分发授权的资源操作。资源目录为 `build/local-standalone/objects/`，对象键保留 `objects/sha256/` 前缀。网页通过同源路径读取，要求 HTTP 206 且返回正确的 Content-Range。请勿上传整个构建目录、生成代码或个人文件。

## Development baseline

[Plan and acceptance gates](docs/plan/README.md). Development checkouts are siblings listed in sources.lock. Use Python 3.11+ with the locked RecompCore requirements, its clean vendor/recomp-kit checkout, Node 22+ and active Emscripten 7.0.5. Run from this directory.

```sh
export PYTHON=../RecompCore/build/venv/bin/python
"$PYTHON" tools/inventory.py
bash tools/smoke.sh
```

The inventory only reads the two development images and writes local manifests under private/. The smoke test builds the pinned RecompCore example from a clean archive and removes its output on exit.

Run `"$PYTHON" tools/analyze.py` after A1. A3 reports PE imports, resource directory counts and a linear sweep of executable sections. Local indirect sites are candidates (including embedded data), not a reachable call graph. PE file versions alone do not establish patch level. Confirm both builds in A4.

B2–B4: `python3 tests/browser.py` compiles a 3×2 guest RGB565 surface from the locked RecompCore commit and verifies 12 pixels across two frames after upload, DDBlt and Present in Chrome. The padded rows use two sentinel values. The GPU uses **bit replication** (5-bit 24 becomes 198), not the old floor conversion. Viewport math is tested separately from the offscreen target.

The second frame uses the lockable CPU shadow for copy, clipping, indexed conversion, source key and flip. GPU writes only the presentation target. This does not enable GPU-owned lockable surfaces or register game COM trampolines. Native unit tests in the pinned RecompCore checkout:

```sh
mkdir -p build
for t in ddraw ddraw_blit; do
  clang++ -std=c++20 -Wall -Wextra -Werror -I../RecompCore/runtime ../RecompCore/tests/$t.cpp -o build/$t && build/$t
done
```
