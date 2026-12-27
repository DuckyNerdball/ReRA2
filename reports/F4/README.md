# F4 网页联机接入记录

`NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/online-browser.mjs` 在本机启动临时 Miniflare 和 Chrome。网页三客户端经真实 WebSocket 建房、列房、加入、准备、开始并定向交换 SDP 和 ICE，随后两条独立 WebRTC 链路的四个方向各有序收发 32 条协议摘要，共 128 条。通过 getStats 确认四端均为 host/host。凭据和公网访问已禁用。共用的 Chrome 临时配置退出后删除。

目前仅验证本机信令与传输接入。真实公网、游戏界面、独立阵营和结算尚未验收。

### 三方同步

在 61e41aa 单向摘要测试之后，同一浏览器测试切换为 matchSession。三个参与方在链路建立后核对房间、构建、地图、规则、Mod、玩家顺序及种子。首帧刻意延迟第二名客端输入，断言全部停留在首帧。每帧两席空输入、一席移动，重复提交被拒。三方实际收到 32、32、32 个相同有序批次。`node tests/match-session.mjs` 另测规则冲突拒绝、背压重试、暂停和断线停止。测试使用合成命令，未向真实游戏内存注入网络输入。

### 双 Wasm 浏览器回放

```sh
for game in ra2 yuri; do
  node tests/pair.mjs build/drag-$game direct
  NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/rtc-pair.mjs "$game"
done
```

在 Chrome 同一页面的两个容器中分别启动浏览器引擎，使用独立 OPFS 子目录、Wasm 内存、座位和输入队列。Miniflare 仅提供本机静态资源、组房和信令。数据通道通过真实 RTCPeerConnection 传递双方输入和房主批次。两个实例逐帧比较对象列表和随机状态，最终核对各自基地的归属、坐标、生命值和全程摘要。测试驱动按帧生成命令，尚未开放给玩家。

F2 的 split 路径使用原版菜单默认配置，敌方为随机国家和颜色。浏览器使用明确的国家和颜色，经 API 直达地图 0。直接比较两种不同配置时，单位编号和摘要不同。为此保留原测试，新增 Node direct 路径，用同一配置运行双实例内存协议生成 [direct.jsonl](direct.jsonl)，浏览器对照该记录。没有使用公网 STUN 或 TURN。

Chrome 本机两端均为 host/host。RA2 的 240 帧、Yuri 的 480 帧分别通过同配置 Node 摘要和建筑核对。仍缺真人输入、跨设备和结算验证。

### 出生时绑定本地玩家

Yuri 在生成单位之前销毁并重建第一组阵营。双实例改为在两次随机初始化之后、第一个车辆出现且模拟帧为 0 时绑定最终阵营。两款游戏在 Node direct 与 Chrome WebRTC 重跑后逐帧一致，部署结果不变，新的模拟摘要见 [spawn.jsonl](spawn.jsonl)。第 30 帧两端画布不同，仍需用实际选中和部署操作确认视角。上面的 direct.jsonl 仅记录旧版首帧绑定。

### 鼠标选中和展开

从 build/drag-{ra2,yuri} 分别运行 python3 tools/peer_build.py build/drag-GAME build/peer-GAME，再运行 node tests/pair.mjs build/peer-GAME pointer 和 node tests/rtc-pair.mjs GAME pointer（GAME 替换为 ra2 或 yuri）。[记录](pointer.jsonl) 来自 Node，Chrome 同机 WebRTC 两端通过合成指针事件生成相同指令、基地和逐帧摘要。RA2 第 74 帧双方展开，Yuri 第一辆车先移动，两端第 346 帧展开。检查包含场景下一对象编号。

遭遇战里的移动提示动画会占用全局编号，导致两端后续建筑编号不同。测试构建仅在同步时对该动画的创建和清理使用联机分支。尚未验证真人跨机、结算或 TURN，未发布测试构建。

### 联机与单机共用主程序

两款主程序的 MoveFlash 联机分支默认关闭。运行库仅在建立同步会话后调用
`enablePeerFeedback`，启动器没有该导出。构建时检查内联调度没有保留未修正的调用点。
从独立源码包构建两次，四个模块逐字节相同，不需要另外的联机 Wasm。

```sh
for game in ra2 yuri; do
  NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/rtc-pair.mjs "$game" shared
done
```

shared 模式使用站点实际模块并核对构建清单，不替换 Wasm。两端使用同机 WebRTC，
从指针操作生成命令，分别比较 240、480 帧。指令、基地状态和包含下一对象编号的模拟摘要
均与 [pointer.jsonl](pointer.jsonl) 相同。这个测试不覆盖公网或完整对局。

### 网页启动器双人预览

`NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/internet.mjs`
从两个同源启动页进入 Internet，经本机 Miniflare 创建和加入两人房，准备、启动、
检测两端战场进度，然后让客端退出并检查双方均离开。RA2 和 Yuri 均观测到两端
同时到达第 41 步。窗口失焦时联机继续模拟，暂停音频并清空按键，单机仍暂停。
两端的临时文件各自隔离，共用用户偏好。房间只支持固定地图与规则，暂不支持模组、
MO、中途恢复或完整指令集。未验证跨设备、公网中继或结算。

## Multiplayer 双端本机验证

开启本机预览时，8940 网页和 8941 下载包分别使用独立的浏览器存储，连接同一个 8943 大厅。RA2 由下载版建房、网页加入，双方退出前均到达第 40 步。Yuri 由网页建房、下载版加入，双方到达第 41 步。测试覆盖选择安装目录、跨源列房、WebSocket 信令、准备、WebRTC 开局、模拟推进和主动退出。

这台 Mac 的默认无头 Chrome 只枚举出 VPN 的虚拟接口，同机 ICE 探测没有回应。测试用 `TEST_RTC_LOOPBACK=1` 让隔离的 Chrome 使用模拟媒体设备并启用回环候选，仍由真实 WebRTC 传输命令。未改系统、日常浏览器或游戏的网络设置。结果只适用于本机，公网直连、TURN、跨设备与胜负结算待测。

两端同机短局的 16 种组合全部通过。下表为主动退出前采样的模拟步数，每格按房主 / 客端排列。两端独立采样，最大差值为 1 步。

| 房主 → 客端 | LAN RA2 | LAN Yuri | Internet RA2 | Internet Yuri |
|---|---|---|---|---|
| 网页 → 网页 | 40 / 40 | 42 / 42 | 43 / 42 | 40 / 40 |
| 下载 → 网页 | 43 / 42 | 41 / 41 | 41 / 41 | 40 / 40 |
| 网页 → 下载 | 43 / 42 | 43 / 43 | 42 / 42 | 42 / 42 |
| 下载 → 下载 | 43 / 42 | 41 / 40 | 43 / 42 | 40 / 40 |

### 复测方式

在项目根目录运行。临时包使用空闲的回环端口，`--cross` 还需要 8941 空闲。默认先用常规 Chrome，遇到上述虚拟接口问题时才设置 `TEST_RTC_LOOPBACK=1`。

```sh
export NODE_PATH="$(npm root -g)/wrangler/node_modules"
export TEST_STAGE=build/cloudflare/site
export TEST_DOWNLOAD=build/benchmarks/f4-test-download
python3.11 -B tools/download_build.py "$TEST_STAGE" "$TEST_DOWNLOAD" --online-origin http://127.0.0.1:18943
node tests/internet.mjs --matrix
node tests/internet.mjs --matrix --lan
node tests/internet.mjs --cross
```

前两项使用两个同源子页面分别载入网页和下载包，覆盖两款游戏、两种网络模式、四种房主与客端组合。第三项从 8941 加载两个下载客户端，验证跨端口列房及信令。测试只连接本机临时服务，退出后释放端口。
