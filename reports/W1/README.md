# W1 · 可靠有序 DataChannel

基线提交 f6f1585f3a695d4796f760adf3bc4a45859f33e2。macOS 27.3.1、Node 25.6.0、HeadlessChrome 159。仓库根目录运行 `node tests/protocol.mjs` 和 `node tests/data-channel.mjs`。可用 CHROME 指定浏览器路径。输入 SHA-256 如下。

```
04aaadea30fb94469d9322bde70da9da13792a87d5e17ef44fae212f61068e24  web/data-channel.mjs
c118781da0bff35dc9c6e4fead574ebda8712f0cbf0a42ac067190ff86cd5c9f  web/protocol.mjs
2288efc97c2cb8cc2eee0ddd359ca7f4c21c0434daef7b7f3799c8b11b513549  tests/data-channel.mjs
```

预期房主等两条链路开放再确认配置，空帧和两名玩家的 move 经背压重试后逐帧一致，旧信令被拒，一条链路关闭不影响另一条。实测 F0 四组通过。Chrome 内存交换 SDP，lan、online 各跑两代，每轮 48 帧，三端及跨轮批次完全一致。高低水位缩至 1024/256 字节，四轮分别进入等待 36、36、38、38 次，次数随调度变化。关闭及旧会话、席位和代次检查通过。

每对端点各用独立 PeerConnection，双方预协商通道 0。信令层认证对端后先调用 accepts，接收回调使用绑定的远端席位。send 返回 false 时保留原消息，等待 open 后重试。返回 true 后由浏览器排队。重建须关闭旧链路并递增代次。无阻塞。本机合成测试未配置 STUN/TURN，未测跨网选路、断线续局或游戏结算。
