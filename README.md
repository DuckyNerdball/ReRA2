# ReRA2

## 下载并运行

下载并完整解压 [ReRA2-wasm.zip](https://github.com/MapleRecompile/ReRA2/releases/latest/download/ReRA2-wasm.zip)。[最新发布页](https://github.com/MapleRecompile/ReRA2/releases/latest)同时提供 SHA-256 校验文件。

准备 Python 3.11+ 和 Chrome 或 Edge。Windows 双击 `start.bat`，macOS 或 Linux 在解压目录运行 `sh start.sh`。

启动脚本会打开 [本机游戏页面](http://127.0.0.1:8941/)。选择游戏后按提示提供自己的安装目录。游戏数据包、战役影片和用户存档均不随 ZIP 提供。保留终端窗口，按 Ctrl+C 结束。可选的局域网自动发现依赖列在包内 requirements.txt。

## 从源码构建

仓库包含 `generated/src` 下的翻译源码、`generated/static` 下的静态数据定义和 `core` 运行库。使用 Python 3.11+、已激活的 Emscripten 7.0.5 及 Node 22+。无需原版程序、游戏资源或相邻代码仓库即可构建。

```sh
python3 -B tools/source_build.py build/engines -j 4
node tools/verify_static.mjs build/engines
python3 -B tools/package_zip.py
python3 -B tests/portable.py build/ReRA2-wasm.zip
```

[构建工作流](.github/workflows/build.yml) 在 Linux 编译并打包，验证启动脚本及五个 Wasm，再用 Windows 测试同一个 ZIP。详见[独立构建步骤](docs/source-kit.md)。

This product includes software developed by the Ares Contributors.

## 局域网联机

同一可信局域网内，双方选择相同版本的 RA2、尤里的复仇或装有本机扩展的心灵终结，进入 Multiplayer → LAN。
允许本地网络访问。一人创建房间，另一人点击加入，双方准备后由房主开始。
房主可在房内更换模式和地图。换图会取消双方的准备状态，客机同步地图名称和预览。当前仅支持两名联网玩家，已同步车辆移动与基地车展开。

- 下载版双击 ReRA2 启动。启动器在本机提供游戏页面，通过 Bonjour / mDNS 寻找同网大厅，无需公网。混合联机时先启动下载版，再让网页版进入 LAN。
- 网页版先尝试本机和 rera2.local。没有本地服务时，通过独立的 Cloudflare Worker 交换临时标识和 WebRTC 信令。同一公网出口或 IPv6 /64 只用于筛选候选，须建立本地直连才能看到房间。两台纯浏览器无公网且没有本地服务时无法自动找房。
- 找不到下载版房间时，在 Direct Connect 中填写房主画面显示的大厅内网 IP，默认端口 8942。可选 Auto discover 恢复自动发现。直连要求有运行中的本地大厅。访客 Wi-Fi 隔离、VPN 和防火墙都可能影响连接。
- 大厅 IP 对应提供目录的设备。退出该启动器后其它启动器会尝试接管，未开局的房间需要重新创建。对局数据通过局域网直接交换。

[发现服务配置和验证](reports/F7/README.md#lan-validation)

## Internet 大厅

本机网页（8940）及已配置公网地址的下载版（8941）使用 `rera2-online.xingbizhou.workers.dev`。
选择相同的游戏，进入 Multiplayer → Internet，分别设置昵称。房主创建房间并选图，另一人刷新加入。双方准备后由房主开始。
客户端通过 WebRTC 直连，Worker 只处理大厅和信令。未配置 TURN 时，跨网络连接可能失败。
与 LAN 一样，目前仅验证双人开局、车辆移动与基地车展开，其他指令可能导致对局中断。
首次进入默认为 LAN，之后按游戏记住上次选择。离开房间后可切换 Tab。

开发时可用 `NODE_PATH="$(npm root -g)/wrangler/node_modules" node tools/serve-online.mjs`
在 [8943](http://127.0.0.1:8943/) 启动独立预览大厅，关闭服务后房间清空。

## 本机下载版

双击本机 `build/ReRA2.app` 即可启动。开发环境可安装下方构建依赖，运行 `python3 build/download/start.py` 后，用 Chrome 或 Edge 打开
[本地启动器](http://127.0.0.1:8941/)，选择游戏，再选择相应的安装目录。
基础包与网页版复用四个 Wasm。本机扩展包增加一个 Ares 模块，需自行提供心灵终结 3.3.6 与尤里资源。
安装目录中的资源只在本机校验。请勿将此包公开分发或整体上传到 R2。

如需从独立站点重新打包，输出目录必须尚不存在。

```sh
python3 tools/download_build.py build/source-site build/download
python3 -B tests/download.py build/source-site build/download
python3 -m venv build/lan-venv
build/lan-venv/bin/python -m pip install -r tools/download/requirements.txt
build/lan-venv/bin/python tools/package_download.py build/download build/ReRA2.app
```

打包时可用 `--online-origin https://lobby.example.com` 指定已部署的大厅源（示例域名）。
只接受 HTTPS 源或本机回环 HTTP 源，省略时使用本机预览。大厅必须同时提供
`/online/v1/` 的列房与 WebSocket 信令，开放给下载版固定来源 `http://127.0.0.1:8941`。
连接在线大厅不会上传安装目录或存档。

[下载版验证与限制](reports/F5/README.md)

## 本地独立 Wasm 验证包

本机交付目录为 `build/local-standalone`，仅供本机验证，未纳入 Git。两个版本均从本地输入翻译为 C++ 再编译为 Wasm。运行时用网页宿主实现所需的 Win32、DirectDraw 和存储接口，不加载原版 DLL。网页仍需要数据文件、启动模块和游戏资源。当前包分别使用 RA2 和尤里各自的本地无声主菜单动画，并包含盟军第一关的过场和雷达视频。每个版本共用一个主程序和一个启动器，合计 4 个 Wasm。RA2 和尤里主程序默认启用 Wasm 批量复制与填充。RA2 主程序启用绘制、读档排序和大规模部队调度优化，尤里主程序启用静态内存、地址索引和像素循环优化。

```sh
node tools/audit-stage.mjs build/local-standalone --all-openings --offline
python3 tools/serve-stage.py build/local-standalone --port 8940
```

在 Chrome 打开 [本机入口](http://127.0.0.1:8940/)，选择版本和战役。无需原版安装目录或运行时编译器。浏览器需要支持 WebAssembly 和 OPFS。停止服务可按 Ctrl+C。

当前两款主程序的 [40 个任务开局记录](reports/D1/army-openings.jsonl) 均使用本次构建。每关验证进入战场、模拟推进和自动存档，未检验完整通关。更换构建会改变存档标识。

首次默认英文。选择封面后可直接配置战役难度或遭遇战。进入 Multiplayer → LAN 可测试双人选图对战。本机扩展版通过编译进 Wasm 的 Ares 支持 [Mental Omega 3.3.6 战役和多电脑遭遇战](docs/omega-local.md)。未组装扩展的版本仅可浏览 MO 任务和地图。运行时默认等比铺满浏览器，F10 中可返回启动页。

战役页通过 **Saved games（存档管理）** 选择存档并读取。战斗中按 **Esc** 释放鼠标并打开原版暂停菜单。点击 **Resume Mission** 会请求重新锁定鼠标。若浏览器拒绝锁定，可继续使用普通鼠标操作。**F10** 打开网页版设置。

已从游戏卡片移除离线下载入口。打包脚本仍生成供完整性检查使用的离线清单。两个版本分别下载，启动时优先进入最近安装的一版，再从封面切换。请保持域名和端口相同。清除站点数据会同时删除本地存档，请先导出。详见[离线验证](reports/D4/README.md)。

按 **F10 → 语言 → 中文 / English → 应用**。网页界面即时切换，选择会保存。游戏文字在下次启动时切换，中文沿用资源包内的繁体中文。语音保持原版。

- [构建说明](reports/AOT.md)与[本机资源和缓存记录](reports/H2/README.md)说明验证边界。
- [逐关记录](reports/campaign.csv)、[地图](reports/D3/README.md)和[存档](reports/S1/README.md)分别跟踪开局、计分和跨进程恢复。任务通关与连续衔接仍未验收。
- [性能实测](reports/D1/performance.md)未达到所有场景 120 FPS。当前目录不作为公开发布版本。

下方命令用于重建旧版基础资源树，不含四模块发布配置。原构建抽测 RA2 三关和 Yuri 两关，另 35 关沿用旧版菜单记录。`--all-choices` 只核对菜单完整性，`--all-openings` 仍要求每关都在当前版本验证。保留原始构建 `build/final-ra2` 和 `build/next-yuri`。启动模块和主程序的源码分别在各包的 `launcher/src` 和 `src` 下。复现时使用下方工具链，先复制到新目录，避免覆盖已验证模块。资源树单独生成。

```sh
python3 tools/menu_clip.py build/drag-ra2 build/menu-ra2.webm
python3 tools/menu_clip.py build/drag-yuri build/menu-yuri.webm
python3 tools/stage.py build/recheck build/drag-ra2 build/drag-yuri --release local1 \
  --evidence reports/D2/final.jsonl --evidence reports/D2/direct.jsonl \
  --evidence reports/D2/drag.jsonl --traces build/drag-logs \
  --ra2-callback-base build/final-ra2 --yuri-base build/next-yuri \
  --previews build/map-previews --ra2-menu-clip build/menu-ra2.webm --menu-clip build/menu-yuri.webm \
  --mo-dirs ~/Downloads/MentalOmega330Mod ~/Downloads/MentalOmega336Patch
```

在已组装的本机站点运行 `node tests/menu-radar.mjs`，检查两个版本的菜单动画和返回清理。没有选配短片时显示对应封面，系统开启减少动态效果时保留静止帧。

## Cloudflare 专用包

Cloudflare 版不包含战役开场、过场和右上角通讯影片。保留文字简报、原版任务脚本及原版和尤里的无声主菜单动画。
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
