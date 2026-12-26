# W2 逐连接选路

房主和每名玩家之间各有一条 onlineLink。仅用于已确认成员的 online 会话，局域网不使用本模块。首轮仅配置 STUN。短暂断连等待 5 秒，初始协商默认等待 12 秒。房主在有效信令连接上为失败链路请求中继。重新连接时由调用方提供最后确认帧和状态摘要，双方通过新 DataChannel 交换当前会话、版本、席位与摘要，完全匹配后才恢复发送。调用方还需冻结模拟并保留尚未确认的输入。转发失败不会通过 WebSocket 降级发送对局命令。

服务端仅接受已开始房间、当前修订、有效席位和协商代次。每条链路每分钟允许一组请求，两端独立获得 3600 秒凭证。服务端变量 TURN_KEY_ID 和 TURN_KEY_API_TOKEN 仅由部署环境提供。接口依据 [Cloudflare TURN 说明](https://developers.cloudflare.com/realtime/turn/generate-credentials/)。上线前还需账户级用量限制和访问控制，防止反复新建房间绕过单房限额。

- `node tests/data-channel.mjs` 在 Chrome 159 运行四轮各 48 帧回放。附加的三人测试走两条真实本机连接，交换二进制消息并从四个端点 getStats 读取 host/host。测试移除了公网 STUN。
- `node tests/online-link.mjs` 使用模拟 PeerConnection，覆盖短暂断线、单链路回退、旧消息、连接超时、拒绝中继、摘要不一致停止、另一链路继续发送和 LAN 隔离。
- `NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/online.mjs` 使用 Miniflare 与模拟签发接口，检查权限、并发、限流、续期、异步过期和部分失败。

未部署。没有公网直连、中继分配、实际混合房间、长局续期、真实对局重连或结算证据。测试不证明公网验收通过。
