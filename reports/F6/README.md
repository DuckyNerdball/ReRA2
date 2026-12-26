# 本地目录双人直连

使用当前的 `python3 -B tools/lan.py` 或下载包自带的目录（默认 127.0.0.1:8942）。
仅在可信局域网使用。跨机时需显式绑定私网地址并在双方大厅的目录设置填写该地址。
使用相同构建、无模组的 RA2 或 Yuri，创建房间、加入、双方准备后房主开始游戏。
固定地图，速度 4，当前联机指令范围为车辆移动和基地车展开。MO 仅支持房间列表和准备。

目录按版本区分两人对局和普通名单。开局冻结名单，40 秒内交换一次 offer 与 answer。
成员离开或超时即移除对局。双方通过可靠有序的 WebRTC 通道协商配置并推进模拟。
目录使用明文 HTTP，仅支持可信环境。候选地址限定私网、回环、链路本地及 mDNS，
尚未验证跨路由隔离。没有 STUN、TURN 或云端回退。

## 本机 Chrome 验证

```sh
python3 -B tests/lobby.py
node tests/lan-sdp.mjs
export NODE_PATH="$(npm root -g)/wrangler/node_modules" TEST_STAGE=build/source-site
node tests/internet.mjs --lan
TEST_DOWNLOAD=build/download node tests/internet.mjs --lan
```

两端进入游戏加载状态后，测试拒绝后续目录请求。双方到达第 40 步后采样，
随后退出一侧，检查另一侧也返回菜单。表中数字是模拟步数，并非 FPS。

| 游戏 | 房主 | 访客 | 采样步数 |
| --- | --- | --- | --- |
| RA2 | 网页 | 网页 | 43 / 42 |
| Yuri | 网页 | 网页 | 41 / 41 |
| RA2 | 下载 | 网页 | 41 / 42 |
| Yuri | 网页 | 下载 | 42 / 42 |

测试使用同一台机器的两个 iframe 和临时目录端口。混合测试在同源子路径提供下载包，
用 Chrome 文件夹选择器载入临时安装目录。没有测试跨设备、物理断网、完整结算或长局。
L2 云端辅助发现、F6 自动目录切换和 F7 完整验收仍待完成。
