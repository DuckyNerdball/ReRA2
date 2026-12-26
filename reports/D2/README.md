# D2 · 原版战役选关（部分通过）

[逐关记录](../campaign.csv) 按 A4 的 RA2 1.006、YR 1.001 分版，语言未独立核验。采用本地安装的原版任务初始化和跳过视频路径。独立开局的通过条件是引擎实际请求目标地图，并在同一次启动中观察到至少 10 个递增的模拟帧计数差。此条件不证明简报内容、触发器、难度、初始单位、完整胜负流程或相邻任务衔接正确。

## 最终独立开局结果

[最终记录](final.jsonl) 包括 RA2 26/26、YR 14/14。所有 40 个任务均由桌面 Node 运行本地 Wasm 和部署资源，在各自的新进程和空用户目录中请求目标地图。实测计数从 1 增至 11，产生可解析的同名自动档，且每关的读取轨迹均非空并匹配相应 Wasm 摘要。该结果不等于浏览器通关。[S1](../S1/README.md) 已用对应模块逐关重开，40 关的初始自动档均在空目录中导入并恢复。

RA2 在补译苏军第五关缺失的分支后，先单独复测该关，再用相同构建重跑其余 25 关，总并发最多 3。YR 保留第二轮全部 14 关的成功记录，没有把未测的新构建计入通过项。下列串行命令使用相同部署和隔离策略。

```sh
mkdir -p build/final-logs build/scene-logs
STAGED_TREE=build/final-check TRACE_DIR=build/final-logs node tests/campaign-batch.mjs build/final-ra2
STAGED_TREE=build/next-stage TRACE_DIR=build/scene-logs node tests/campaign-batch.mjs build/next-yuri
```

## 第二轮部署资源复测

[第二轮全量记录](next.jsonl) 使用本机部署树，40 关都独立启动了新进程和空用户目录。RA2 通过 25/26，YR 通过 14/14。39 个通过项都从模拟计数 1 推进到 11，产生可解析的同名自动档和非空读取轨迹。自动档恢复仅由 S1 另测两版盟军第二关。此轮只验开局，不计作通关。

第二轮的 RA2 苏军第五关 sov05u.map 已请求正确的地图，但 0x40aed7 → 0x4b25e0 缺少翻译块，未观察到模拟推进。该失败没有完整的关卡读取轨迹。

复测使用相同的 STAGED_TREE 和 TRACE_DIR 环境变量，实际分别先跑盟军第二关，再跑剩余任务，总并发最多 3。下列串行命令使用相同的独立目录策略。结果附带 Wasm 摘要，读取日志仅保存在本机。

```sh
mkdir -p build/scene-logs
STAGED_TREE=build/next-stage TRACE_DIR=build/scene-logs node tests/campaign-batch.mjs build/next-ra2
STAGED_TREE=build/next-stage TRACE_DIR=build/scene-logs node tests/campaign-batch.mjs build/next-yuri
```

## 核对目录

在仓库根目录运行以下命令。

```sh
../RecompCore/build/venv/bin/python tools/campaign.py | diff - reports/D2/catalog.json
node tests/campaign.mjs
node tests/launcher.mjs
python3 tests/launcher.py
```

脚本只读取安装镜像中已知资源的明文战役配置，匹配 A1 的 SHA-256，再与 A4 的编辑器和可执行文件标识核对。RA2 的 12 个盟军、12 个苏军、2 个训练任务都匹配。两个额外的开发测试项 E31、E32 不计入零售版战役，通过 [catalog.json](catalog.json) 单独跟踪。YR 盟军、苏军各 7 关，地图名包含地形字符和 md 后缀。两个 RA2 地图包各有 17 个 Basic 段，YR 包有 14 个。段落数量包含重复或额外地图，不能直接证明某个文件名在包中可打开。

[请求快照](requests.json) 区分原版连续入口、独立选关和读档。40 关的合成测试检查分版文件名、阵营配置、对话框顺序、徽章坐标及冲突拒绝。无头 Chrome 测试验证首页只列部署声明的本版任务，以及选中第二关后传给运行时的请求。合成测试不计作逐关开局。

## 宿主和验证方式

保持普通“开始游戏”入口。具备战役代码的部署可以在 versions.json 里给各版单独声明可用地图，如 `"campaign":["all02s.map"]`。未声明的菜单构建不显示额外入口。选择原版连续战役保留原版菜单及配置。独立任务只在本次 Files 挂载中提供 battle.ini 或 battlemd.ini，不写回镜像或用户存储。发现已有同名或扩展战役配置会拒绝覆盖。引擎通过原有 226 → 256 → 148 对话框和对应阵营徽章开始游戏。独立任务启动使用游戏默认难度。后续手动重开该阵营仍使用本次选关，回首页重新启动即可清除。

```sh
GAME=ra2 MEDIA=skip SKIRMISH=1 MISSION=all02s.map ../RecompCore/build/venv/bin/python tools/startup.py
GAME=yuri MEDIA=skip SKIRMISH=1 MISSION=all02umd.map ../RecompCore/build/venv/bin/python tools/startup.py
```

SKIRMISH=1 在这里打开原有完整游戏翻译范围和 64 MiB 增量编译区。指定 MISSION 时测试驱动仅执行战役路径。已有本地诊断包可对独立临时用户目录运行 `MISSION=all02s.map node tests/startup.mjs <诊断包目录>`。诊断会写入该目录，避免使用真实存档目录。

对本机已生成的合并包，运行以下命令。省略地图名会依次验证该版所有正式任务，每个任务新建用户目录并在测试结束后移除。程序只向标准输出写 JSON 行。任何遗漏的翻译块都会记录前一条客机指令地址和所需目标，批次继续至最后一个任务并以非零状态退出。目录须为本机信任的开发构建。

```sh
node tests/campaign-batch.mjs build/combined-ra2 all02s.map sov01t.map
node tests/campaign-batch.mjs build/combined-yuri all02umd.map
```

## 原版安装实测

[启动记录](openings.json) 保存原程序哈希、菜单事件、模拟计数和自动档的容器大小与 CONTENTS 流长度。未收录原始安装数据、画面或存档。RA2 读取 0xa40d2c，YR 读取 0xa8ed84。所有通过项均由 tests/startup.mjs 检测指定地图请求及计数 1 → 11，随后用 parseCompound 单独检查自动档。能解析容器不等于读档成功。[S1 单机存档](../S1/README.md) 单独验证了 RA2 all02s 和 YR all02umd 的导出、导入和原版读档流程。同一任务在不同运行中产生的存档大小可能不同。

- RA2 all02s.map 在旧 224 MiB 诊断包中首轮通过。测试从空用户目录启动，合并了 150043 个翻译块，执行 226/1667、256/1672、148/1770。
- RA2 sov01t.map 请求正确。补充 0x5480a5 → 0x473918 等路径后，在 320 MiB 诊断包通过。该目录保留了早先另一任务的自动档。
- YR all02umd.map 在旧 224 MiB 诊断包加载时出现 573 次分配失败，随后在 0x56ca5b 代码块越界。仅在耗尽后分拆空闲块仍然不足。改用 320 MiB 客机并补译后通过。
- RA2 all01t.map、trn01t.map 均请求了指定地图，旧包分别缺少 0x697181 → 0x6757e0、0x6d27b3 → 0x43b7a0。YR all01umd.map 请求正确，旧包缺 0x5657d5 → 0x6d8a4e。三个任务在进一步补译后均通过了独立诊断。

另见[合并包抽测](combined.jsonl)。该轮使用 160006 块的 RA2 合并包和 171593 块的 YR 合并包，两个版本的盟军第二关与 RA2 苏军第一关通过。其余所测任务均正确请求目标地图，但这些较早的合并包缺少分支。每行附构建摘要，不能用后续独立诊断的成功覆盖旧包的失败。

逐关表的 direct_start 按最终独立开局记录，pass 表示独立开局通过，blocked 表示未进入目标关卡的模拟。合并构建的代码覆盖取决于打包时包含的各个本地轨迹，浏览器端完整对局需另验。

## 第一轮全量验证和补译

首次全量验证中，RA2 的 26 关通过 12 关，YR 的 14 关通过 5 关。其余 23 关都正确请求了地图，随后遇到缺失代码块。12 关独立诊断的结果与本轮存在重叠，不可相加。两版盟军第二关均另有 S1 读档证据。后续读回结果见 S1。逐关完成、跨关和结局仍待验证。

[逐关原始结果](ready.jsonl) 按版本记录 Wasm SHA-256、真实菜单事件、模拟计数、自动档容器大小，或首次缺块所在的上一客机代码块和缺失目标。每个任务在独立进程和全新的用户目录运行，未使用自制地图、修改安装包或带入旧档。

以下命令用于本机可信的翻译缓存。两个结果文件由 tests/campaign-batch.mjs 分版生成。编译输入须与被测模块一致，传入含 src/manifest.json 的本地构建目录。不要把游戏文件、存档或生成的译文提交到仓库。

```sh
PY=../RecompCore/build/venv/bin/python
"$PY" tests/campaign_targets.py
node tests/campaign-batch.mjs build/ready-ra2 >build/ra2-check.jsonl
node tests/campaign-batch.mjs build/ready-yuri >build/yuri-check.jsonl
"$PY" tools/campaign_targets.py build/d2/runra2 build/ready-ra2 build/ra2-check.jsonl build/ra2-add.trace \
  --merge build/full-ra2.trace --merge build/d3/runra2 --merge build/s1/ra2
"$PY" tools/campaign_targets.py build/d2/runyuri build/ready-yuri build/yuri-check.jsonl build/yuri-add.trace \
  --merge build/full-yuri.trace --merge build/d3/runyuri --merge build/d3/customyuri --merge build/s1/yuri
```

本次还附上 [YR 浏览器补充观测](browser-yuri.jsonl)，同一版本 all02umd.map 在浏览器运行时出现 0x6ddf3e → 0x447110。复现本次补译时，如 Wasm 摘要一致，可在生成 YR trace 前将这条记录追加到本地 yuri-check.jsonl。本次 RA2 9 个不同目标增补 191 块，YR 6 个目标增补 110 块。

先核对测试记录的模块摘要、版本和原翻译清单。对于尚未在可信缓存中出现的目标，检查间接分派指令，再验证已知虚表中相应槽位的值等于实际跳转地址。OleSaveToStream 的客机回调仅匹配 web/storage.mjs 实际调用的 IPersistStream 方法。未匹配的跳转拒绝补译。独立输出只包含缺失的已验证目标和翻译器追踪到的后继块。重建时在原先 tools/aot.py 参数上追加相应的 `--merge` 文件，再复测。补译成功本身不算开局通过。

### RA2 盟军第一关拖框卡死

英文 1920×1080 等到第 950 步后在左下角和战场内拖框。原版构建在
0x6aad27 → 0x49c3f0 停止。0x49be56 将回调地址压栈并调用 0x6aa610。
补译 18 块后同样操作结束时为第 983 步，继续推进到 1044，F10 正常。
[新构建三关记录](selection-ra2.jsonl)。其余 23 关仅保留上版开场证据。
新构建使用独立存档命名空间。

```sh
../RecompCore/build/venv/bin/python tools/selection.py build/final-ra2 build/selection-ra2
python3 tools/stage.py build/test-input build/selection-ra2 --release local1
mkdir -p build/selection-logs
STAGED_TREE=build/test-input TRACE_DIR=build/selection-logs node tests/campaign-batch.mjs build/selection-ra2 --sample > build/selection.jsonl
cp build/final-logs/yuri-*.json build/selection-logs/
python3 tools/stage.py build/selection-local build/selection-ra2 build/next-yuri --release local1 --evidence reports/D2/final.jsonl --evidence build/selection.jsonl --traces build/selection-logs --ra2-callback-base build/final-ra2
# Serve the new tree locally on 8942 before this test.
LANGUAGE=en BOX_SELECT=1 MISSION=all01t.map node tests/browser-aot.mjs ra2 8942 1920x1080
```

### 框选排序回调回归

用 tools/selection.py --drag 补齐两个版本的框选比较函数。分别执行
`DRAG_TEST=1 node tests/frame-replay.mjs build/drag-ra2` 和
`DRAG_TEST=1 node tests/frame-replay.mjs build/drag-yuri`，两个版本各有 13 个不同单位收到移动命令，推进至第 145 帧，见 drag-selection.jsonl。
campaign-batch.mjs --sample 仅复测 3+2 关的开局和自动保存，见 drag.jsonl。
其余 35 关沿用此前记录。程序哈希改变，旧存档保留在旧版本空间。

### 盟军第 12 关右键回归

`RIGHT_DRAG=1 MISSION=all12s.map node tests/browser-aot.mjs ra2 8940 1024x768`

Chrome 单独打开用户反馈的关卡，先把鼠标移入画面，框选 3 名海豹部队。临时截图确认三条血条和游戏绘制的光标，画布计算样式为 cursor:none。右键按下、小幅移动、拖动再释放，实测触发 13 次拖动阈值查询，模拟从 572 到 634。网页菜单和 F10 设置不受隐藏光标的样式影响。SM_CXDRAG 与 SM_CYDRAG 使用 4 个游戏像素作为兼容值。
