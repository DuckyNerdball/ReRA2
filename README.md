# ReRA2

## 从本地源码构建

本机独立源码包在 `build/standalone-src`，匹配的游戏数据和网页在 `build/game-data`。
使用 Python 3.11+ 和 Emscripten 7.0.5。编译阶段只需要源码包和工具链。
详细说明见[独立构建步骤](docs/source-kit.md)。生成的翻译源码和资源均保留在本机，单独克隆 Git 仓库不包含这两份输入。

在本仓库目录中重新导出时，使用尚不存在的输出目录。第一步从已验证站点提取当前版本数据，
第二步从本地翻译源码和运行库收集构建文件，读取资源清单中的目标摘要。两步均不复制旧 Wasm。

```sh
python3 tools/source_site.py build/local-standalone build/game-data --extract-data
python3 tools/source_kit.py build/standalone-src --stage build/game-data
cd build/standalone-src
python3 tools/source_build.py ../source-wasm -j 5
python3 tools/source_site.py ../game-data ../source-site --wasm ../source-wasm
node tools/audit-stage.mjs ../source-site --offline --all-choices
```

修改源码后，可以在编译和组装时均指定 `--development`，生成带独立构建标识的本机站点。详见[独立开发构建](docs/source-kit.md#独立开发构建)。

## 本机网际大厅预览

在安装了全局 Wrangler 和其依赖 Miniflare 的开发机运行
`NODE_PATH="$(npm root -g)/wrangler/node_modules" node tools/serve-online.mjs`。
在两个并排的 Chrome 窗口打开 [本机预览](http://127.0.0.1:8943/)，选择相同的 RA2
或 Yuri，进入 Internet。使用不同昵称，一人建房，另一人刷新加入，双方准备后由房主开始。
此服务使用本机目录和 WebRTC，关闭服务后房间清空。普通静态服务器没有网际大厅服务。
预览仅验证固定地图双人开局、车辆移动与基地车展开。其他指令可能导致对局中断。
下载版保留 LAN 入口。详见[联网测试范围](reports/F4/README.md)。

## 本机下载版

运行 `python3 build/download/start.py` 后，用 Chrome 或 Edge 打开
[本地启动器](http://127.0.0.1:8941/)，选择游戏，再选择相应的安装目录。
本机验证包与网页版复用四个 Wasm，保留必要的运行数据和界面媒体。
安装目录中的资源只在本机校验。请勿将此包公开分发或整体上传到 R2。

如需从独立站点重新打包，输出目录必须尚不存在。

```sh
python3 tools/download_build.py build/source-site build/download
python3 -B tests/download.py build/source-site build/download
```

[下载版验证与限制](reports/F5/README.md)

## 本地独立 Wasm 验证包

本机交付目录为 `build/local-standalone`，仅供本机验证，未纳入 Git。两个版本均从本地输入翻译为 C++ 再编译为 Wasm。运行时用网页宿主实现所需的 Win32、DirectDraw 和存储接口，不加载原版 DLL。网页仍需要数据文件、启动模块和游戏资源。当前包复用尤里主菜单的本地静音动画，并包含盟军第一关的过场和雷达视频。每个版本共用一个主程序和一个启动器，合计 4 个 Wasm。RA2 和尤里主程序默认启用 Wasm 批量复制与填充。RA2 主程序启用绘制、读档排序和大规模部队调度优化，尤里主程序启用静态内存、地址索引和像素循环优化。

```sh
node tools/audit-stage.mjs build/local-standalone --all-openings --offline
python3 tools/serve-stage.py build/local-standalone --port 8940
```

在 Chrome 打开 [本机入口](http://127.0.0.1:8940/)，选择版本和战役。无需原版安装目录或运行时编译器。浏览器需要支持 WebAssembly 和 OPFS。停止服务可按 Ctrl+C。

当前两款主程序的 [40 个任务开局记录](reports/D1/bulk-openings.jsonl) 均使用本次构建。每关验证进入战场、模拟推进和自动存档，未检验完整通关。更换构建会改变存档标识。

首次默认英文。选择封面后可直接配置战役难度或遭遇战。运行 `python3 tools/lan.py` 后可进入 LAN 网页大厅建房和准备，尚未接入同步对战。本机扩展版通过编译进 Wasm 的 Ares 支持 [Mental Omega 3.3.6 战役和单电脑遭遇战](docs/omega-local.md)。未组装扩展的版本仅可浏览 MO 任务和地图。运行时默认等比铺满浏览器，F10 中可返回启动页。

战役页通过 **Saved games（存档管理）** 选择存档并读取。战斗中按 **Esc** 释放鼠标并打开原版暂停菜单。点击 **Resume Mission** 会请求重新锁定鼠标。若浏览器拒绝锁定，可继续使用普通鼠标操作。**F10** 打开网页版设置。

已从游戏卡片移除离线下载入口。打包脚本仍生成供完整性检查使用的离线清单。两个版本分别下载，启动时优先进入最近安装的一版，再从封面切换。请保持域名和端口相同。清除站点数据会同时删除本地存档，请先导出。详见[离线验证](reports/D4/README.md)。

按 **F10 → 语言 → 中文 / English → 应用**。网页界面即时切换，选择会保存。游戏文字在下次启动时切换，中文沿用资源包内的繁体中文。语音保持原版。

- [构建说明](reports/AOT.md)与[本机资源和缓存记录](reports/H2/README.md)说明验证边界。
- [逐关记录](reports/campaign.csv)、[地图](reports/D3/README.md)和[存档](reports/S1/README.md)分别跟踪开局、计分和跨进程恢复。任务通关与连续衔接仍未验收。
- [性能实测](reports/D1/performance.md)未达到所有场景 120 FPS。当前目录不作为公开发布版本。

下方命令用于重建旧版基础资源树，不含四模块发布配置。原构建抽测 RA2 三关和 Yuri 两关，另 35 关沿用旧版菜单记录。`--all-choices` 只核对菜单完整性，`--all-openings` 仍要求每关都在当前版本验证。保留原始构建 `build/final-ra2` 和 `build/next-yuri`。启动模块和主程序的源码分别在各包的 `launcher/src` 和 `src` 下。复现时使用下方工具链，先复制到新目录，避免覆盖已验证模块。资源树单独生成。

```sh
python3 tools/stage.py build/recheck build/drag-ra2 build/drag-yuri --release local1 \
  --evidence reports/D2/final.jsonl --evidence reports/D2/direct.jsonl \
  --evidence reports/D2/drag.jsonl --traces build/drag-logs \
  --ra2-callback-base build/final-ra2 --yuri-base build/next-yuri \
  --previews build/map-previews --menu-clip build/menu-yuri.webm \
  --mo-dirs ~/Downloads/MentalOmega330Mod ~/Downloads/MentalOmega336Patch
```

## Cloudflare 专用包

Cloudflare 版不包含战役开场、过场和右上角通讯影片。保留文字简报、原版任务脚本及尤里主菜单动画。
本机 `build/local-standalone` 和 `build/source-site` 继续使用完整媒体。它们的对象清单包含影片包，请勿用于 R2 上传。

从已验证的四模块站点导出到新目录。导出工具只复制资源目录中核准的非影片对象，
重新生成配置、离线清单和资源索引，不连接 Cloudflare。再次导出时使用新目录名。

```sh
python3.11 -B tools/cloudflare_build.py build/source-site build/cloudflare
python3.11 -B tests/cloudflare.py build/source-site build/cloudflare
python3.11 -B tools/serve-stage.py build/cloudflare/site --port 8956
```

另开终端校验 HTTP 206、字节范围和完整内容摘要。浏览器测试同时检查两个版本的主模块、启动器和资源请求。

```sh
node tools/check-ranges.mjs build/cloudflare/inventory.json http://127.0.0.1:8956/
NO_CAMPAIGN_MEDIA=1 CHECK_MODULES=1 MISSION=all02s.map SAMPLE_MS=17500 node tests/browser-aot.mjs ra2 8956 1024x768
NO_CAMPAIGN_MEDIA=1 CHECK_MODULES=1 MISSION=all02umd.map SAMPLE_MS=6000 node tests/browser-aot.mjs yuri 8956 1024x768
```

资源桶只使用 `build/cloudflare/site/objects/`，对象键保留 `objects/sha256/` 前缀。
本地核对清单为 `build/cloudflare/inventory.json`，本次 82 个对象共 912,288,873 字节。
网页文件使用同一导出目录的 site 树，部署网页时排除 objects 子目录。
仅处理拥有分发授权的资源。请勿将清单、生成代码、个人存档或整个构建目录上传至资源桶。

### 同源资源 Worker

`build/cloudflare/worker/objects.mjs` 为独立入口，和同目录的 `sizes.mjs` 配套。
仅给此入口分配网页同源的 `/objects/sha256/*` 路由，并使用名为 `GAME_DATA` 的 R2 绑定。
两个模块均留在资源桶之外。Worker 只处理当前导出清单里的对象和明确的单段 GET 范围。
资源更新时需同时刷新大小表。入口没有用户身份验证，私有站点还需在外层限制访问。

用本机 Miniflare 的临时 R2 绑定验证当前导出，无需云端凭据。测试结束后释放模拟桶。

```sh
NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/cloudflare-worker.mjs build/cloudflare
```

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
