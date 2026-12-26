# D4 网页离线启动验证

在游戏选择页按版本下载。网页文件和程序文件存入 Cache Storage，地图和资源包沿用 OPFS 校验块。每次最多处理八块，取消后重试会校验并复用已落盘的块。索引仅在完整校验并完成兼容存档迁移后更新。上一版链接读取原来的快照和存档。程序、资源、模组或引擎版本变化时不迁移。

## 本机验证

在仓库根目录执行。测试端口由系统分配。每次创建全新的临时 Chrome 用户目录，安装结束后退出 Chrome，关闭临时 HTTP 服务，再用同一目录分别启动两次 Chrome。测试后清除临时目录。

```sh
node tools/audit-stage.mjs build/local-standalone --offline --all-choices
node tests/offline-blocks.mjs
node tests/saves.mjs
python3 tests/offline.py build/local-standalone ra2
python3 tests/offline.py build/local-standalone yuri --switch
```

| 项目 | RA2 | Yuri |
| --- | --- | --- |
| 停服后战役 | all01t.map 模拟步 1–17 | all02umd.map 模拟步 1–22 |
| 再次停服启动遭遇战 | Urban Rush 到第 40 步 | Urban Rush 到第 33 步 |
| 显示与选项 | 1024×768 等比，F10、窗口铺满通过 | 1024×768 等比，F10、窗口铺满通过 |

双版下载后在停服状态从 Yuri 切换至 RA2，再切回 Yuri。单版 RA2 首次测试早于双版切换功能。自动化使用独立无头 Chrome，未测试真实显示器刷新率。范围中断续传、单块损坏修复和存档改名迁移使用合成输入。尚未在浏览器验证真实存档跨版本恢复、更新回退、离线自制地图结算或所有关卡通关。当前包不含视频。
