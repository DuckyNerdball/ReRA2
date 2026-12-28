# LAN 与 Internet 提前帧同步

两端先完成第 1 帧加载确认。之后在第 N 帧将操作安排到 N+2（LAN）或 N+4（Internet），按顺序取出双方确认的批次。按每秒 31.25 个模拟步计算，额外输入等待约为 64 或 128 毫秒。没有收到完整批次时仍会等待，玩家掉线时不预测输入。

## 双人测试

在同一台 Mac 上运行两个 Chrome 游戏实例，使用真实 WebRTC DataChannel、测试目录和速度 4。LAN 测试关闭 SharedWorker，避免同浏览器直接使用 MessageChannel。每 64 个模拟步增加一次延迟，在每段两端留出过渡时间。表格为房主 / 客机的每秒模拟步数，采样自画面更新时引擎的模拟计数器。对照版本为 ed94a13，使用相同测试脚本。RTT 是双向合计的额外延迟，每个方向在发送前等待一半。此测试没有模拟丢包或跨设备性能差异。

| 额外 RTT | RA2 LAN 原版 | RA2 LAN 新版 | RA2 Internet 原版 | RA2 Internet 新版 | Yuri LAN 新版 | Yuri Internet 新版 |
| --- | --- | --- | --- | --- | --- | --- |
| 0 ms | 31.3 / 31.2 | 31.3 / 31.2 | 31.3 / 31.2 | 30.9 / 30.9 | 31.2 / 31.3 | 31.3 / 31.2 |
| 10 ms | 31.2 / 30.6 | 31.1 / 31.3 | 31.2 / 31.2 | 31.3 / 31.3 | 31.2 / 31.2 | 31.3 / 31.2 |
| 40 ms | 20.1 / 20.1 | 31.3 / 31.3 | 20.0 / 20.0 | 31.3 / 31.3 | 31.3 / 31.3 | 31.3 / 31.2 |
| 100 ms | 9.3 / 9.3 | 28.0 / 27.9 | 9.3 / 9.3 | 31.3 / 31.2 | 28.0 / 28.0 | 31.3 / 31.3 |
| 160 ms | 6.0 / 6.0 | 17.9 / 17.9 | 6.0 / 6.0 | 31.1 / 29.7 | 17.7 / 17.7 | 31.3 / 29.9 |

使用包含本地资源的测试站点，设置 TEST_STAGE 和 Miniflare 的 NODE_PATH 后执行以下命令。

```sh
TEST_RTC_LOOPBACK=1 node tests/internet.mjs --latency
TEST_RTC_LOOPBACK=1 node tests/internet.mjs --latency --assisted
TEST_RTC_LOOPBACK=1 node tests/rtc-pair.mjs ra2 group --lookahead
TEST_RTC_LOOPBACK=1 node tests/rtc-pair.mjs yuri group --lookahead --tabs
```

两次编队操作测试均逐帧比较 240 步的对象与随机数状态，覆盖部署、起立、移动和停止。

## 网页搜房

同一台 Mac 上关闭浏览器窗口间的 SharedWorker 快捷路径。从本地测试目录进入 RA2 双人房间，完成开局并推进至少 40 步。

- `--assisted --stun-fallback` 使用模拟映射，验证局域网探测失败后才重试，各端分别创建一个使用 STUN 的目录连接和一个对局连接。
- `--assisted --separate` 不启用测试回环选项，使用真实 Cloudflare STUN，两端均触发回退后成功开局。
- `TEST_HOST_IPV4` 设为本机私网 IPv4，运行 `--assisted`，两端均未配置 STUN，使用网页房主地址成功开局。

Worker 测试另外覆盖跨出口票据禁止公网映射、禁止 TURN 候选、非匹配应答和超时。未在两台物理机器间验证。
