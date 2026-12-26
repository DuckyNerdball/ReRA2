# D4 网页离线启动验证

测试通过离线安装接口按版本下载，主页不显示离线下载按钮。网页文件和程序文件存入 Cache Storage，地图和资源包沿用 OPFS 校验块。每次最多处理八块，取消后重试会校验并复用已落盘的块。索引在完整校验后更新。每个构建按自己的标识读取存档。更新时不复制、改名或删除已有存档，也不承诺旧档兼容。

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

双版下载后在停服状态从 Yuri 切换至 RA2，再切回 Yuri。单版 RA2 首次测试早于双版切换功能。自动化使用独立无头 Chrome，未测试真实显示器刷新率。范围中断续传和单块损坏修复使用合成输入。尚未在浏览器验证离线自制地图结算或所有关卡通关。当前包不含视频。

## 真实存档与更新失败恢复

```sh
python3 tests/offline.py build/local-standalone ra2 --update
python3 tests/offline.py build/local-standalone yuri --update
```

当前更新测试验证损坏更新不会覆盖原快照、原快照能继续游戏，以及更换发布名与存档标识后新快照从空列表进入新战役。同名存档在两个构建中独立读写，由 `node tests/saves.mjs` 覆盖。

本机 RA2 更新复测通过。损坏更新后原快照从 all01t.sav 推进至第 11 步，更换发布标识后新快照的存档列表为空，跳过简报后新开局推进至第 22 步。Yuri 本次仅做存档单测。

### 历史测试记录（已移除自动迁移）

两版均在干净 Chrome 配置中由游戏创建自动档。临时副本只更换发布名、存档标识和相关清单。先破坏配置内容，确认校验失败且旧快照保持可用。停服重开并点击 Continue。随后修复副本，在浏览器安装更新，确认出现旧快照链接，停服后再次冷启动，核对新版本和实际存档，并从 Continue 进入战场。恢复使用引擎读档对话框，战役新开局使用直接 API。

| 存档 | 拒绝损坏更新后模拟步 | 成功迁移后模拟步 |
| --- | --- | --- |
| all01t.sav | 1–18 | 1–14 |
| all02umd.sav | 1–22 | 1–11 |

首轮发现 Chrome 对 1601 年的时区偏移会返回小数分钟，导致 Win32 文件时间转换抛错。已改成先计算整数毫秒，保留原时间的 100 纳秒余数。修复后两版真实读档通过。该验证只覆盖发布名变化，未改变游戏程序、资源或模组。
