# F4 网页联机接入记录

`NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/online-browser.mjs` 在本机启动临时 Miniflare 和 Chrome。网页三客户端经真实 WebSocket 建房、列房、加入、准备、开始并定向交换 SDP 和 ICE，随后两条独立 WebRTC 链路的四个方向各有序收发 32 条协议摘要，共 128 条。通过 getStats 确认四端均为 host/host。凭据和公网访问已禁用。共用的 Chrome 临时配置退出后删除。

目前仅验证本机信令与传输接入。真实公网、游戏界面、独立阵营和结算尚未验收。

### 三方同步

在 61e41aa 单向摘要测试之后，同一浏览器测试切换为 matchSession。三个参与方在链路建立后核对房间、构建、地图、规则、Mod、玩家顺序及种子。首帧刻意延迟第二名客端输入，断言全部停留在首帧。每帧两席空输入、一席移动，重复提交被拒。三方实际收到 32、32、32 个相同有序批次。`node tests/match-session.mjs` 另测规则冲突拒绝、背压重试、暂停和断线停止。测试使用合成命令，未向真实游戏内存注入网络输入。
