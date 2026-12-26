# D3 · 遭遇战地图（部分通过）

首页「自制地图」可向 RA2 导入 `.mpr`，向尤里版导入 `.yrm`。拖放或多选后重新启动相应版本，由原游戏枚举和选择地图。已安装的 MIX、MMX、YRO 仍由游戏处理。阵营、出生点和人数面板仅供预检，对局选项仍在游戏内指定。

导入上限为单文件 8 MiB。保留文件原始字节，文件名转换成兼容宿主的 ASCII 形式。同摘要跳过，同名另存，预留镜像自带的 `game.yrm`。网页存储和本机目录按版本隔离。预览按需读取内置缩略图并叠加出生点，缺少缩略图时只显示点位。校验覆盖多人标志、地形、人数、点位、IsoMapPack5 与 PreviewPack 的分块及 LZO1X 解码，不能判定地图脚本、对象和扩展规则能否运行。

## 测试

- `node tests/maps.mjs` 通过。合成输入验证多选、字节读取、重开用户目录、大小写重名、摘要去重、替换后旧条目失效、空间不足、删除、损坏与跨版本拒绝。
- `python3 tests/launcher.py` 在临时 Chrome 配置通过。合成地图通过拖放写入 OPFS，查看预览，重开存储读取并删除。这部分使用空 Wasm。
- `node tests/map-samples.mjs <ra2-mount.json> <yuri-mount.json>` 读取本地挂载。按明文 INI 段抽样，RA2 137/137、尤里版 191/192 组通过，`multimd.mix` 中一组没有 0 到 7 号出生点。另对尤里版 `game.yrm` 整文件解析得到八个出生点。抽样无法确定包内条目边界、名称和去重后的内置图总数。
- `node tests/map-list.mjs` 通过。检查 Win32 列表的滚动位置、可变行高、边界和清空后的选择。

## 原引擎回放

在本地固定镜像中执行下列命令。每次使用独立的临时用户目录。回放通过原生对话框消息选图，读取引擎写回的场景编号及模拟帧。自制地图还检查开始后引擎从该文件读取的字节数。构建需要能在当前环境中调用 `em++`，Python 使用仓库 README 的环境。

```sh
GAME=ra2 MEDIA=skip SKIRMISH=1 MAP_TEST=builtin "$PYTHON" tools/startup.py
GAME=ra2 MEDIA=skip SKIRMISH=1 MAP_TEST=custom "$PYTHON" tools/startup.py
GAME=yuri MEDIA=skip SKIRMISH=1 MAP_TEST=custom "$PYTHON" tools/startup.py
```

[回放记录](replay.json) 来自上述测试入口。验证时复用了本地 C++ 翻译缓存，输入仅通过宿主和窗口消息提供。选图入口为遭遇战设置 258 → 选择地图 1450 → 列表 1363 → 使用地图 1733。返回后发送开始命令 1559，进入战场后打开选项 181 并点击中止 1314、确认 1737。三次回放都回到了遭遇战设置，事件列表通过 `tools/milestones.py`。这三条快速回归只检查进入战场和中止返回。

| 版本 | 选择 | 观察 |
|---|---|---|
| RA2 | 内置 Urban Rush (2) | 列表 71 行，第 2 行，ScenIndex 从 0 改为 1，模拟帧 192、198、205 |
| RA2 | 自制 FlatField Local (2) | 列表 72 行，第 72 行，ScenIndex 177，开始后累计读取 1,230,516 字节，模拟帧 192、198、205 |
| 尤里版 | 自制 FlatField Local (2) | 列表 106 行，第 106 行，ScenIndex 175，开始后累计读取 2,296,963 字节，模拟帧 180、186、194 |

累计读取量包含重复读取。显示行号不能直接写为 ScenIndex。尤里版直接设置 105 后回到了 0。`tests/map-field.mjs` 在本地生成平地地图。补上 `[Digest]` 段和复数形式的人数键后，两版均能按原名选择。导入器不会给用户地图重新计算或附加这些字段。缺少摘要时提示原引擎可能不显示地图或名称。

一次 RA2 复跑复用了以前的用户目录，在开始后超过 2400 万次调用的测试上限。清空测试环境后复跑通过，尚未定位原因。

## 自制图结算

```sh
GAME=ra2 MEDIA=skip SKIRMISH=1 MAP_TEST=score "$PYTHON" tools/startup.py
GAME=yuri MEDIA=skip SKIRMISH=1 MAP_TEST=score "$PYTHON" tools/startup.py
```

在相同平地地图上，回放从 1024×768 战场中定位基地车，发送鼠标消息展开基地，再用出售工具卖掉唯一建造场。原引擎按短局规则判负，进入 264 号计分窗口。测试要求窗口含 1745 号继续按钮，并记录计分时的模拟帧、主表面更新次数及像素 SHA-256。只保存数值记录，不保存游戏画面。结算测试使用两版独立临时目录和按需补译的本地代码。

| 版本 | 观察 |
|---|---|
| RA2 | 展开前模拟帧 192，出售前 342，结算帧 492。1024×768 计分页显示第 1 局，时长 00:00:31，玩家损失 13 |
| 尤里版 | 展开前模拟帧 180，出售前 329，结算帧 478。800×600 计分页显示第 1 局，时长 00:00:32，玩家损失 15 |

仍缺内置逐图加载和出生点验证、胜利结算、计分后返回菜单及离线浏览器重启验收。

## 分阶段加载回放

[独立 AOT 验证记录](staged.json) 使用每版自己的空用户目录和空内存缓存，逐版运行 `tests/startup.mjs`。设置 `MEDIA=skip SKIRMISH=1 MAP_TEST=score` 和对应的 `STAGED_TREE`，沿用启动器默认设置，仅对地图回放指定 1024×768 的战场分辨率。两版均在原引擎中按名称选中自制图、完成短局失败计分并通过启动事件校验。

| 构建与资源树 | 冷缓存读取次数 | 涉及对象 | 读取字节 | 计分模拟帧 |
|---|---:|---:|---:|---:|
| RA2 · final-ra2 / final-check | 214 | 49 | 94,239,177 | 487 |
| 尤里版 · next-yuri / next-stage | 542 | 29 | 155,571,273 | 478 |

统计只包含资源范围，不含启动器、Wasm、索引或本地自制图。每条读取记录均在对象边界内，无重复区间。供 H2 使用的本地日志位于 `build/final-logs/{ra2,yuri}-score.jsonl`。原 RA2 next 包先后缺少两个回调，补齐后在 final 包独立通过。尤里版沿用已经通过的 next 包结果。

## 网页直接开局

在本机两版安装包中读取 Battle 列表条目对应的地图表指针，按全局索引生成菜单。RA2 列出 71 张，Yuri 列出 105 张。地图名称、人数和下标只针对当前安装包。原版菜单仍可用于旧流程。

网页把地图、国家、颜色、AI 和规则交给会话初始化，在创建 258 号窗口前切入，调用原版模式查找与玩家登记函数，再回到对局初始化。在临时目录按 tests/campaign-batch.mjs 链接可执行包并使用干净存储后运行下列测试。

```sh
node tests/match.mjs
MEDIA=skip DIRECT_SKIRMISH=1 STAGED_TREE=build/local-standalone node tests/startup.mjs "$testdir"
SKIRMISH=1 LANGUAGE=en node tests/browser-aot.mjs ra2 8940 1024x768
SKIRMISH=1 LANGUAGE=zh-CN node tests/browser-aot.mjs yuri 8940 1024x768
```

两版均在 Urban Rush 实测。RA2 索引 1，Yuri 索引 23。脚本核对地图读取、1 到 11 模拟步、资金 10000、部队数 5、速度 4、普通 AI 一名、国家和颜色以及开关值。浏览器验证推进超过 30 步、等比显示和 F10。未逐张对局验证。网页配置不包括自定义地图和手选出生点。局域网服务只管理房间。

### 网页随机地图开局

`SKIRMISH=1 RANDOM_BATTLE=1 LANGUAGE=zh-CN node tests/browser-aot.mjs yuri 8940 1024x768`

Chrome 从中文菜单打开随机地图生成器，选 8 人，应用地图后检查预览及 3 名盟友、4 名敌人和 8 行玩家配置。跳过原版菜单进入模拟，采样到第 38 步。1024×768 画面在 1200×1013 视口中居中显示为 1200×900，F10 和全屏切换通过。此项验证网页配置和实际开局，未验证胜负结算和所有 AI 的外交行为。
