# 局域网双端组合测试

用不含战役影片的本地发布目录生成临时下载包。在项目根目录运行以下命令，下载包目录需为空。

```sh
python3.11 -B tools/download_build.py build/cloudflare/site build/benchmarks/f7-local
NODE_PATH="$(npm root -g)/wrangler/node_modules" TEST_STAGE=build/cloudflare/site \
  TEST_DOWNLOAD=build/benchmarks/f7-local node tests/internet.mjs --lan --matrix
```

每组启动新的本机 Chrome，使用两个同源子页面。网页端由本地测试服务加载指定站点的脚本，
下载端使用打包脚本并通过文件选择器挂载测试资源。目录使用下载包中的
`lan.py` 和临时端口，测试将默认回环地址映射至此端口。两端必须自动列房、
点击加入、准备并直连。进入游戏后，测试让后续目录请求失败，要求双方仍能
推进至少 40 步且采样差不超过两步，随后向加入端发送 `gameexit`，确认双方退出。

表内数字依次为房主和加入端退出前采样的模拟步数。

| 房主 | 加入端 | RA2 | Yuri |
| --- | --- | --- | --- |
| 网页 | 网页 | 40 / 41 | 42 / 41 |
| 下载 | 网页 | 40 / 40 | 41 / 41 |
| 网页 | 下载 | 42 / 41 | 41 / 42 |
| 下载 | 下载 | 42 / 41 | 41 / 41 |

八组均通过。本轮仅验证短局与主动退出。尚需验证自然胜负结算、跨设备与独立
浏览器存储环境。未覆盖无本地服务、弱网或 MO 对战。未连接 Cloudflare。

<a id="lan-validation"></a>

## LAN 自动发现和 Direct Connect

- Cloudflare 服务为 `rera2-lan-discovery.xingbizhou.workers.dev`，版本 `4a65b0ab-a4fc-4da9-826f-0c8c262b1153`。只部署 `worker/lan.toml` 和 LAN 信令代码，使用 Discovery Durable Object。没有上传地图、影片、游戏包或存档。网页来源见 `LAN_ORIGINS`。新站点需同时更新此列表和本地目录的来源白名单。Internet 使用独立的配置。
- 下载版在第一张可用的私网 IPv4 接口和回环地址共享房间目录。局域网监听限制在该接口的子网。DNS-SD 服务为 `ReRA2._rera2._tcp.local.`，服务主机名为 `rera2.local`，端口为 8942。默认只在本机 8941 提供文件。Mac 包在 Apple Silicon 生成，采用本机临时签名，未公证。
- 真实 Worker 测试使用本机 8940 的 Chrome，模拟本地服务不可达，保留实际 WSS 和 WebRTC。RA2 双端到达 43/42 步，尤里 41/41 步。两端随后退出。下载版和网页混合测试用临时目录服务，RA2 下载版房主 41/41 步，尤里网页房主 42/43 步。允许回环 ICE 以排除 VPN 路由干扰。
- 本机 8941、8940 两个独立 Chrome 实例连接真实的 8942 服务，成功自动列房、显示大厅 IP、加入并返回大厅。Direct Connect 默认补全端口与切回自动发现另有中英文回归用例。
- 单机测试覆盖实际 mDNS 注册与系统解析、IP 和回环共用目录、房间加入、越权来源拒绝及文件隔离。两台物理机断网、跨设备竞争与接管、真实防火墙、IPv6-only 和 VPN 组合仍待验证。未验证完整对局。

本地跨出口测试 `tests/lan-proxy.mjs` 使用 Miniflare 模拟不同的 IPv4 和 IPv6 出口，并在隔离的 Chrome 中模拟 mDNS 名称和回环地址的映射。房间验证、入房和成员同步使用真实 WebRTC。通过此测试只能确认信令和入房流程。跨出口功能需要同时更新 LAN Worker 和网页版，两端网页均需支持此功能。

加 `--native` 可保留真实浏览器候选和系统路由。Mac 开启 Clash TUN 时，本机两个客户端在模拟不同出口的情况下交换了两轮 mDNS offer 和 answer，但未建立 DataChannel，未能显示房间。允许测试回环并模拟 mDNS 解析后，自动列房和入房通过。常规同出口回环用例中，尤里双端换图开局后分别到达 41/41 步。双机 TUN 下的实际直连仍未通过验收。

从项目根目录运行以下用例，线上用例需要 8940 提供最新版网页。

```sh
export NODE_PATH="$(npm root -g)/wrangler/node_modules" TEST_RTC_LOOPBACK=1
python3.11 -B tests/lobby.py
node tests/lan-worker.mjs
node tests/lan-sdp.mjs
node tests/lan-proxy.mjs
node tests/internet.mjs --deployed-lan
TEST_STAGE=build/cloudflare/site TEST_DOWNLOAD=build/download node tests/internet.mjs --lan
build/lan-venv/bin/python tests/lan-discovery.py build/ReRA2.app/Contents/MacOS/ReRA2
```

## 1–8 人同步加载与开局（本地验证）

以下测试使用同机 Chrome、实际 Wasm 引擎和 WebRTC。Internet 和辅助发现使用本机 Miniflare，普通 LAN 使用临时 Python 目录。允许测试浏览器使用回环 ICE，未改动系统 TUN。结果只覆盖短局、退出和开局条件，跨设备、跨网直连及完整对局仍需验证。

| 模式 | 人数 | 测试 | 结果 |
| --- | --- | --- | --- |
| Internet | 8 | 尤里的复仇，Death trap，最后一台在原版加载阶段暂停 | 全员停在网页进度页，恢复后全部达到第 40 帧 |
| 辅助发现 LAN | 8 | 红警 2，Arctic Circle，同上 | 全部达到第 40 帧 |
| 本地目录 LAN | 3 | 红警 2，传输自制地图，延迟最后一台的 Wasm 请求 | 到达 43 / 42 / 42 帧 |
| 本地目录 LAN | 3 | 红警 2，最后一台在原版加载阶段退出 | 其余两台退出，三台均未进入战场 |
| 本地目录 LAN 和 Internet | 1 | 尤里的复仇，MinPlayer=1 自制地图 | 均到达第 40 帧 |
| Internet | 1 | 心灵终结，Amazonas Delta | 到达第 41 帧 |

浏览器测试需要设置 `TEST_STAGE` 指向带当前网页代码及引擎的本地测试站点，并能加载 Miniflare。使用 `--slow` 延迟引擎请求，使用 `--native-slow` 在引擎产生原版加载图后暂停最后一个客户端。测试检查每个页面的昵称、进度、加载面板及画布，恢复后检查模拟帧和退出。协议测试覆盖两个入口的每一种人数，以及仅上报百分比、缺失首帧输入和超时等情况。

```sh
node tests/protocol.mjs
node tests/match-session.mjs
node tests/seat-control.mjs
node tests/map-transfer.mjs
python3 -B tests/lobby.py --directory-only
TEST_RTC_LOOPBACK=1 TEST_PLAYERS=8 TEST_GAME=yuri node tests/internet.mjs --native-slow
TEST_RTC_LOOPBACK=1 TEST_PLAYERS=8 TEST_GAME=ra2 node tests/internet.mjs --assisted --native-slow
TEST_RTC_LOOPBACK=1 TEST_PLAYERS=3 TEST_GAME=ra2 node tests/internet.mjs --lan --abort-load
TEST_RTC_LOOPBACK=1 TEST_PLAYERS=1 TEST_GAME=yuri node tests/internet.mjs --lan --slow
```

### X-Arena TD 自制地图传输

使用本地文件 `X-Arena TD [Update3].map`，地图内标题为 X-Arena Tower Defense v9.48 [Final version]，尤里的复仇，2–5 人。每个客户端使用独立且初始为空的浏览器存储，只有房主通过地图库导入原文件。开局前确认客机仍无地图，退出对局后重新从每个客户端的地图库读取文件并比对 SHA-256。三组均与原文件一致。地图文件未随测试提交。

| 本机测试 | 玩家数 | 退出前各端帧号 | 已校验客机 |
| --- | --- | --- | --- |
| LAN 本地目录 | 2 | 41、41 | 1 |
| LAN 辅助发现 | 5 | 41、41、40、40、40 | 4 |
| Internet 本地大厅 | 5 | 42、42、42、42、41 | 4 |

两组满房测试均在最后一位玩家进入原版加载阶段时暂停，验证其他席位保持在网页加载页，恢复后再进入战场。双人测试延迟客机引擎下载，退出后还用客机保存的地图另开遭遇战，推进至第 32 帧。验证范围为传图、加载和短局开场，未覆盖塔防波次或完整通关。

```sh
export TEST_MAP="$HOME/Downloads/X-Arena TD [Update3].map"
export TEST_GAME=yuri TEST_RTC_LOOPBACK=1
TEST_PLAYERS=2 node tests/internet.mjs --lan --slow
TEST_PLAYERS=5 node tests/internet.mjs --assisted --native-slow
TEST_PLAYERS=5 node tests/internet.mjs --native-slow
```
