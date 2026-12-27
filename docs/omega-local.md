# 本机 Mental Omega 3.3.6 扩展

This product includes software developed by the Ares Contributors.

扩展仅在另行组装的本地版本中启用。保留生成目录的 license_ares.txt。
不要把下面的目录作为 Cloudflare 发布输入。未启用扩展的站点保留任务和地图浏览功能。

## 生成私有源码

在工程根目录运行。此步骤需要本机 3.3.6 补丁、固定版本的尤里程序和已有的尤里翻译源码。
输出目录应当不存在。工具将 Ares 回调和尤里控制流合并为一套 C++，不运行 Windows 安装器或注入器。

```sh
../RecompCore/build/venv/bin/python -B tools/omega_export.py ~/Downloads/MentalOmega336Patch build/omega-ares
../RecompCore/build/venv/bin/python -B tools/omega_link.py build/standalone-src/src/yuri/main build/omega-ares build/omega
```

## 编译和组装

下列编译使用工程的 AOT 工具、运行库、Emscripten 和上一步的源码，不再读取游戏程序或 DLL。
MO 的任务和遭遇战共享一个扩展版尤里模块，复用原来的尤里启动器。
编译后在已有的本机站点副本中组装资源。例如将包含尤里和 MO 目录索引的站点复制到 build/omega-site。
使用当前 web 下的网页模块，并将 omega-content.mjs 和 omega-runtime.mjs 一并放入站点根目录。

```sh
PYTHONPATH=tools python3.11 -B -c "from aot import compile_guest, Path; d=Path('build/omega').resolve(); compile_guest(d/'src',d,8,2,static_arena=True,fast_yuri=True,pixels=True,simd_display=True,bulk=True)"
node tests/omega-extension.mjs build/omega --attach
node tools/omega_stage.mjs build/omega ~/Downloads/MentalOmega330Mod ~/Downloads/MentalOmega336Patch build/omega-site
PYTHONPATH=tools python3.11 -B -c "from site_index import refresh_offline, Path; refresh_offline(Path('build/omega-site'))"
python3.11 tools/serve-stage.py build/omega-site --port 8993
```

在另一终端运行 `PORT=8993 node tests/omega-browser.mjs suite`，依次在独立的 Chrome 配置中验证四个阵营和遭遇战。本机默认端口 8940 可省略 PORT。也可以单独执行以下测试。

```sh
PORT=8993 node tests/omega-browser.mjs campaign
PORT=8993 node tests/omega-browser.mjs campaign SBLEED
PORT=8993 node tests/omega-browser.mjs campaign EPEACE
PORT=8993 node tests/omega-browser.mjs campaign FNOBODY
PORT=8993 node tests/omega-browser.mjs skirmish
```

## 验证范围

浏览器检查盟军、苏军、厄普西隆、焚风各自第一关和标准地图 Action Reaction 能否从首次观测到正数步数起继续推进至少 30 步，并确认只请求 MO 模块和尤里启动器两个 Wasm。
焚风第一关 FNOBODY 会经过条件回调。旧的生成器遗漏了用借位或符号掩码选择的返回地址，
因此在第一步报错 `0x20520 → 0x62fe43`。修复后生成 1,445 个挂接点和 4,704 个额外的尤里代码块。
已有旧源码包需要更新 MO 的翻译源码和目标摘要。仅重新编译旧包不会补齐入口。
`node tests/omega-extension.mjs build/omega --attach` 还检查该入口返回时的栈位置。
遭遇战按地图容量开放席位，最多添加七个电脑。电脑难度和队伍在主界面的各个席位设置，Customize Battle 只负责模式和地图。挑战模式由脚本安排对手，2v2 锦标赛锁定两组各两人。
`node tests/omega-content.mjs --all-maps` 检查 97 个任务和 766 张地图的配置组装。浏览器另测八人标准局、挑战第一关和 2v2 锦标赛开局。这些结果不覆盖完整通关或存读档。

### 本机下载版及联机

使用带有 omega 目录的站点运行
`python3.11 tools/download_build.py build/source-site build/download-mo --local-omega --online-origin https://rera2-online.xingbizhou.workers.dev`。
扩展包附带 Ares 运行库和文件校验清单。启动后选择尤里资源和已合并补丁的 MO 3.3.6 安装目录。基础包不附带扩展。
LAN 和 Internet 房主可在开局前切换模式和地图，变更后双方需重新准备。当前网络对局限两名真人，已验证的同步指令仅包括车辆移动和基地车展开。合作任务的完整流程尚未验证。
meta.json 中的 unsupported 记录仍未翻译的指令入口。若遇到未覆盖的调用，运行时仍报告地址。

## 导出独立构建包

本机站点组装后可将扩展和基础游戏的翻译源码一同独立保存。
从工程根目录运行以下命令，每个输出目录必须是新路径。

```sh
python3.11 -B tools/source_kit.py build/omega-kit --stage build/omega-site --omega build/omega
python3.11 -B tools/source_site.py build/omega-site build/omega-data --extract-data
```

编译和组装方法见独立包内的 README.md。生成的源码包无需原版程序、DLL、资源包或旧版 Wasm 即可编译。

## 1080p 七电脑遭遇战与卷屏复测

在已组装的本机站点运行以下命令。默认端口为 8940，可用 `PORT` 指定其他端口。

```sh
SPEED=6 RESOLUTION=1920x1080 STEPS=3600 node tests/omega-browser.mjs skirmish Standard
node tests/drag-browser.mjs mo
node tests/drag-browser.mjs yuri
node tests/omega-extension.mjs build/local-standalone/omega --attach
```

标准模式选首张八人地图，本次为 (8) Angst Driven，固定八个国家和出生点，校验引擎速度索引 0、七名普通电脑及分辨率。6 速不限制模拟步率。原构建在约第 1675 步遇到另一处析构函数缺失，无法完成同长度测试。补齐 AOT 后，固定视野的对照组约 152.3 步/秒，优化组约 155.2 步/秒。单次差异很小，游戏中单位数量和战况会变化。另一次 7200 步长测约 134.1 步/秒。

右键测试锁定鼠标，连续 10 秒按浏览器动画帧发送相对位移。分别统计模拟步率、提交大面积更新的动画帧和镜头坐标发生变化的动画帧。浏览器能提交画面不保证显示器实际呈现了每一帧。MO 的同轨迹对照中，连续使用 scheduler.yield 时大面积更新约 10.1 次/秒，按住右键时改用普通优先级任务后约 58.8 次/秒。P95 间隔分别为 104 和 20 毫秒。未改动游戏时钟或跳过模拟步骤。

本机 8940 复测时，MO 右键拖动 10 秒，记录到 602 次输入、每秒 58.6 次镜头变化和 93.6 步模拟。单独的建造测试中，确认电厂、兵营和步兵生产栏均已出现，3900 步用时 28.74 秒。

尤里苏军第四关在第 2350 步后测试，避开开场锁定和剧情镜头。旧调度与新调度均为约 31.2 步/秒，镜头更新分别为每秒 30.1 和 28.9 次，间隔 P95 分别为 53.2 和 53.9 毫秒。更改调度预算与同步调用的五次试验也只有每秒 29.7 至 30.5 次镜头变化。该场景没有证实改善，仍有偶发长间隔。

`0x75683e → 0x757980` 属于体素绘制的间接调用。扩展测试逐项调用新增的十二个绘制入口和三个析构入口，并校验返回位置与栈。建造另用实际遭遇战验证，固定坐标点击前应先确认本局基地车的位置。

## 1080p 性能测试

先启动本机站点，再运行下列命令。每次启动独立的 Chrome 配置，选择速度 4 并校验画布尺寸。

```sh
RESOLUTION=1920x1080 STEPS=300 node tests/omega-browser.mjs campaign AREDDAWN
```

`loadMs` 记录从点击开始任务到首个正数模拟步的毫秒数。`tps` 使用引擎步数差和对应的实时时差计算，和浏览器刷新率分开统计。比较两个版本时，串行测试同一台机器上的同一关，并检查输出中的地图、尺寸、起止步数和单位计数。

`pacing.windows` 记录每 30 步的墙钟耗时、Wasm 执行时间和引擎请求的等待时间，单位为毫秒。`pacing.stalls` 列出间隔超过 50 毫秒的画面更新及其结束步数。主画面更新可能晚于模拟完成，这些间隔用于衡量可见卡顿，不代表单步 CPU 用时。

### 第一轮测试

本机 Chrome 无头模式、盟军第一关 Red Dawn Rising，点击开始到第 1 步计为加载，第 1 步至第 301 步计为运行。下表为同机串行各一次的实测值。

| 版本 | 加载 | 300 步耗时 | 平均步数/秒 |
| --- | ---: | ---: | ---: |
| 53377c8 | 86.645 秒 | 25.730 秒 | 11.66 |
| 优化版 | 30.685 秒 | 10.856 秒 | 27.63 |

两个版本起点计数均为 `[227,159,402]`，终点均为 `[235,151,402]`，主体画面更新计数均从 47 到 647。优化版的启动阶段 Wasm 执行累计耗时从 56.77 秒降至 17.33 秒。MO 模块从独立源码包重编译得到相同的 SHA-256 值 `9e6741a99612d8da08a2683f43887bdd6f455c768232c77d40264ab1f43bba7d`。

在 8940 切换至新版后，使用相同配置将 `STEPS` 改为 900 复测。加载用时 31.199 秒，第 1 到第 901 步用时 30.342 秒，平均 29.66 步/秒。这段测试覆盖任务开局，未跑完整关卡。

### 第二轮测试

使用相同关卡和分辨率，将步数增加到 900。固定路径优化保留原始格子查询和图形边界计算，遇到其他分支时从实际目标恢复。单机版即时处理无阻塞的锁操作，仍按原有的 32 次调用和 8192 个代码块切换线程。游戏时钟、模拟步数和画面更新规则均未调整。

MO 归档别名共享 128 KiB 页面，最多缓存 192 MiB。浏览器报告设备内存低于 8 GiB 时降至 96 MiB。网页版对尤里资源另有最多 96 MiB 的近期读取缓存。MO 新战役按资源摘要匹配，后台预读其中 60.5 MiB 的常用区段。节省流量模式、低内存设备及本地安装目录不启用此预读。

以下数据来自 8940 本机站点和独立 Chrome 配置，起止计数和画面更新次数一致。单次测试会受到后台负载影响。

| 从第 1 步到第 901 步 | 第一轮版本复测 | 第二轮版本复测 |
| --- | ---: | ---: |
| 加载耗时 | 31.824 秒 | 30.646 秒 |
| 平均步数/秒 | 29.46 | 29.80 |
| 30 步用时超过 1 秒的组数 | 8/30 | 5/30 |
| 步间隔超过 50 毫秒的次数 | 16 | 14 |
| 步间隔 P95 | 43.6 毫秒 | 42.0 毫秒 |
| 步间隔 P99 | 56.3 毫秒 | 61.7 毫秒 |
| 最长间隔 | 817.9 毫秒 | 712.4 毫秒 |

最慢间隔发生在第 15 步至第 16 步。新版从第 31 步至第 901 步平均为 30.63 步/秒，仍有超过一秒的 30 步区间。第二轮独立构建校验值为 `49014439274d12c7c5fe6543d04bbc37fc86e808eb55c9fc53272fa0c96668f8`。

独立的 1200 步复测加载 32.449 秒，运行 40.168 秒，平均 29.87 步/秒。40 个连续区间有 9 个超过 1 秒，最长步间隔为 713.2 毫秒。加载时间仍有波动。未采用高优先级定时器或将全部归档常驻内存的实验方案。

## 优化前的本机回归记录

独立包默认编译和隔离开发构建的 MO 模块 SHA-256 均为
`9cdb67fb6bbd7e6d1987b0d0c75eb6ef092cb0edb83c3e183e021eb49aee669a`。
Chrome 首次观测到达到测试阈值时，盟军、苏军、厄普西隆和焚风分别为第 32、32、35、123 步，
Action Reaction 为第 33 步。8940 站点返回相同摘要，焚风再次运行到第 126 步。
这些数字是测试结束时的模拟步数，不代表帧率。

浏览器回归测试还检查实际请求的资源。组装站点上的 FNOBODY 和 Action Reaction
分别推进至第 125 和 31 步，均请求了 omega/debug.wasm、omega/meta.json 和
omega/data.bin，另一个 Wasm 请求是尤里启动器。两次均未发现 DLL 请求。

在 8940 上运行 suite，五次均从第 1 步开始观测。盟军、苏军、厄普西隆、焚风第一关分别推进至第 32、32、36、126 步，Action Reaction 推进至第 34 步。五次都只加载扩展版 Wasm 和尤里启动器，未请求 DLL。
