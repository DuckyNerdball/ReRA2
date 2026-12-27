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

从项目根目录运行以下用例，线上用例需要 8940 提供最新版网页。

```sh
export NODE_PATH="$(npm root -g)/wrangler/node_modules" TEST_RTC_LOOPBACK=1
python3.11 -B tests/lobby.py
node tests/lan-worker.mjs
node tests/lan-sdp.mjs
node tests/internet.mjs --deployed-lan
TEST_STAGE=build/cloudflare/site TEST_DOWNLOAD=build/download node tests/internet.mjs --lan
build/lan-venv/bin/python tests/lan-discovery.py build/ReRA2.app/Contents/MacOS/ReRA2
```
