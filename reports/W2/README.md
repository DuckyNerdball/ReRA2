# W2 逐连接选路

房主和每名玩家之间各有一条 onlineLink。双方先尝试本地候选。客机在 800 毫秒后可对已配对房主签名的 mDNS 候选补充私网地址。房主收到应答后约 2.4 秒仍未连通则尝试 STUN。初始协商默认等待 12 秒，短暂断连等待 5 秒。只有 Internet 模式可以在直连失败后请求 TURN。局域网的 STUN 仍受同出口限制。

首次配对需要客机在 LAN 直连中输入可信房主的私网 IPv4，选择网页房主、勾选记住并加入。浏览器最多保存 8 条记录，不会将保存的地址列表上传。房主密钥存在其浏览器 IndexedDB。清空站点数据、改用其他浏览器或房主地址变化后应重新配对。

## TURN 配置和保护

通过 Wrangler secret 或控制台在 rera2-online 配置 `TURN_ACCOUNT_ID`、`TURN_ANALYTICS_TOKEN`（仅限当前账户的 Account Analytics Read）、`TURN_KEY_ID` 和 `TURN_KEY_API_TOKEN`。不要把令牌放入 Pages、仓库或日志。缺少配置或统计查询失败时暂停签发，直连不受影响。

全账户共享一个 TurnBudget 对象。申请时检查最近 31 天 TURN 和 SFU 的出站合计，有活跃凭据时每 5 分钟刷新一次。达到 800,000,000,000 字节后停止签发和续期，尝试撤销已登记的凭据。滚动合计低于阈值后可恢复。该窗口可能跨账期。统计抽样、延迟、突发流量、撤销延迟及未计入的其他产品用量均可能导致费用。该保护只控制本 Worker 签发的凭据。[Cloudflare 价格](https://developers.cloudflare.com/realtime/sfu/platform/pricing/)

仅已开始房间的房主能按当前修订、席位和协商代次申请。每条链路每分钟允许一组请求，账户同时最多 20 组，每个房主来源最多 14 组，包含续期重叠。两端各获得 600 秒凭据，房主提前 60 秒通过 ICE restart 续期，保留原 DataChannel。更换通道需双方确认帧摘要，目前仅支持开局前的摘要。游戏中无法核对状态时会停止对局。[Cloudflare TURN 接口](https://developers.cloudflare.com/realtime/turn/generate-credentials/)

## 测试

- `node tests/turn-budget.mjs` 模拟统计故障、阈值边界、并发、撤销和恢复。
- `node tests/online-browser.mjs` 在本地 Chrome 中模拟不同候选路径，检查三端同步。使用与 online.mjs 相同的 Miniflare 依赖，并设置 TEST_RTC_LOOPBACK=1。
- `node tests/data-channel.mjs` 在 Chrome 159 运行四轮各 48 帧回放。附加的三人测试走两条真实本机连接，交换二进制消息并从四个端点 getStats 读取 host/host。测试移除了公网 STUN。
- `node tests/online-link.mjs` 使用模拟 PeerConnection，覆盖短暂断线、单链路回退、旧消息、连接超时、拒绝中继、摘要不一致停止、另一链路继续发送和 LAN 隔离。
- `NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/online.mjs` 使用 Miniflare 与模拟签发接口，检查权限、并发、限流、续期、异步过期和部分失败。

以上测试均在本地执行，额度边界使用模拟用量。达到 800 GB 时，测试检查两端收到预算错误，且新申请与续期都不返回凭据。

## 线上 TURN 复测

在同一台 Mac 使用两个独立 Chrome 配置，从正式 Pages 进入随机隔离房间。仅在测试浏览器强制 relay。首次长测在续期前丢失信令。Worker 增加对 20 秒心跳的单播应答后，两端各收到 32 次应答。初次签发与续签的有效期均为 600 秒，第 557 秒收到续签凭据。数据通道连续测试 625 秒，双方各发收 3,100 条 192 字节的带序号消息，全部按序到达，最长收包间隔约 5.1 秒。续期前后选中路径均为 relay/relay。账户统计已记录出站流量。

这项测试没有跨 Mac 和 Windows 运行完整游戏，也未在生产环境制造 800 GB 流量或撤销玩家凭据。
