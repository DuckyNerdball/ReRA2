# S1 · 单机存档（部分通过）

首页从已部署版本的 `saves` 配置启用「存档管理」和「继续游戏」。同一入口按保存时间选择最近可校验的存档。读取期间只让原版的载入列表枚举选定文件，依次操作 226/1667、256/1673、183/1039，提交后恢复全部档位。部署的 AOT 模块仍需有对应的读取和对局代码。仅含菜单的模块无法完成恢复。

## 存储和文件格式

- C4 的 IStorage.Commit 先构造完整复合文档，然后一次替换。浏览器通过 OPFS 的 createWritable 关闭提交，本机诊断通过同目录临时文件重命名。提交失败返回写入错误，容量不足返回 STG_E_MEDIUMFULL，旧档保持可用。资源块使用 `blocks/`，存档独立放在 `saves/<入口>/<兼容摘要>/`。清除整个站点数据会删除存档。
- `.r2save` 由四字节小端清单长度、UTF-8 JSON、未改动的 SAV 字节和覆盖前三部分的 SHA-256 十六进制尾标组成。清单记录格式、游戏、发布版本、构建和资源摘要、原版内部版本、模式、时间、原文件名、长度与 SHA-256、任务或地图信息及 Mod 标记。兼容摘要由入口、发布版本、程序构建和挂载内容计算。当前按完全匹配处理。校验值仅检测完整性。
- 读取复合文档的 Scenario Description 和 Scenario Number，缺描述时显示未知。两版战役实测 GameType 0，遭遇战实测 5。两版遭遇战默认描述均为 Skirmish Game，无法用该字段确定具体地图。战役自动档另由文件名推断任务标识。自制地图按描述匹配已导入的名称或路径，匹配后保存并核对路径和摘要。内置内容由挂载清单摘要约束。缺描述、玩家改名和未匹配的自制地图尚需引擎提供精确地图标识。
- 导入先检查包和原始文件，再检查版本、入口及已记录的依赖。同名追加序号，不替换已有存档。未引入原始安装资产。正式入口不接受裸 SAV，未验证 MO、扩展伴随文件或下载版跨端迁移。

## 验证

```sh
node tests/saves.mjs
node tests/campaign.mjs
node tests/compound.mjs
node tests/launcher.mjs
python3 tests/launcher.py
python3 tests/stage.py
```

两版合成测试涵盖新建、覆盖、重启、资源块清理、并发同名导入、反向迁移、截断、损坏、错入口、错版本、缺地图、缺 Mod、写入失败和容量不足。无头 Chrome 使用合成模块验证 OPFS 重新打开、导入同名另存、读取和继续游戏请求。测试未操作浏览器的实际下载对话框。

在本地用 `node tests/saves.mjs <RA2自动档> <YR自动档>` 核对 D2 生成的两个战役档。RA2 all02s.sav 为 987136 字节，Internal Version 166092。YR all02umd.sav 为 1730560 字节，Internal Version 178328。分别导出并导入独立目录，逐字节相同。

## 引擎诊断

```sh
GAME=ra2 MEDIA=skip SKIRMISH=1 LOAD_SAVE="本地自动档路径" ../RecompCore/build/venv/bin/python tools/startup.py
GAME=yuri MEDIA=skip SKIRMISH=1 LOAD_SAVE="本地自动档路径" ../RecompCore/build/venv/bin/python tools/startup.py
```

将路径占位符换成对应版本在诊断中生成的本地文件。已有足够覆盖的独立诊断包也可以用 `LOAD_SAVE=本地档路径 node tests/startup.mjs 诊断目录`。驱动在诊断目录构造并导入包，再用原版菜单读取。通过要求包括 StgOpenStorage、OleLoadFromStream、预期菜单操作和至少 10 帧模拟计数差。不会把列表预览或文件打开当作恢复成功。

- RA2 all02s.sav 在 D2 的本地 320 MiB 诊断构建上通过。首次命中 0x781deb 的间接调用时缺少 0x69fc00。核对 0x69fc46、0x69fc64 传入的排序比较器后加入回调表，重跑成功。验证时目录另有同名档，本次导入选择 save0001_2.sav。原版加载流程命中 StgOpenStorage 和 OleLoadFromStream，0xa40d2c 从 1 增至 11。
- YR all02umd.sav 在 D2 的本地 320 MiB 诊断构建上通过。首次恢复在 0x7567ab → 0x7df9c0 缺少渲染分派目标。启用 SKIRMISH=1 的已核验渲染表后，同名另存为 save0001_2.sav。观察到载入对话框、对象恢复、主表面重建，0xa8ed84 从 1 增至 11。

## 独立 AOT 包复测

以下脚本从只读 AOT 包启动两个独立 Node 进程。第一个进程通过引擎自动保存战役，或在遭遇战中点击暂停和保存。第二个进程使用空用户目录导入单文件包，通过原版菜单读回。脚本检查导入后字节一致、恢复首帧与保存边界一致，以及随后至少 10 个模拟帧的计数差。所有运行输出都写入临时目录，退出时删除。

```sh
node tests/save-roundtrip.mjs build/next-ra2
node tests/save-roundtrip.mjs build/next-ra2 all02s.map
node tests/save-roundtrip.mjs build/next-yuri all02umd.map
node tests/save-roundtrip.mjs build/ready-yuri
```

- 两版独立 AOT 包均已通过 D2 第二关自动档的单独导入读回及双进程回归。RA2 的 all02s.sav 封装后为 987670 字节，YR 的 all02umd.sav 封装后为 1731109 字节。两版恢复后计数均从 1 增至 11。
- YR 遭遇战保存 save0029.sav，原档 772096 字节。双进程测试的 .r2save 包为 772615 字节，暂停计数始终为 348，读回后从 348 推进到 358。
- RA2 遭遇战的 ready-ra2 构建在 0x5ff63f → 0x53b530 缺少保存面板路径。核对 0x53b857 的 EDX 回调赋值后，使用同一批翻译源码、D2 诊断钩子和独立目录补译 0x53b530 与 0x4b9b90 两批，共 85 块。暂停计数始终为 360，保存 save2833.sav 共 881152 字节。在另一空目录中将本地原档封装后导入，未扩编的 ready-ra2 成功从 360 推进到 370。
- 合入这 85 块后，依次在只读 next-ra2 包复测遭遇战和战役，两项均通过完整双进程测试。遭遇战 save0822.sav 封装后为 881158 字节，暂停和恢复首帧均为 360，随后推进至 370。战役 all02s.sav 封装后为 987670 字节，恢复后从 1 推进至 11。两组导入前后的存档包均逐字节一致。

## 尤里版全部战役自动档

[逐关结果](next-yuri.json) 与 [D2 开局记录](../D2/next.jsonl) 中的尤里版 Wasm 摘要和任务清单一致。对 next-yuri 的盟军 7 关、苏军 7 关逐一重新开局并保存，14/14 通过。每关分别在空目录导入本次生成的自动档，包字节完全相同，恢复首帧均为 1，随后推进至 11。未修改测试判定或补译模块。上方命令中的 all02umd.map 可替换为结果表中任一 mission。记录的字节数包含封装清单和校验值，独立对局的存档内容与大小可能不同。

本地复测未覆盖发布版浏览器实际战场、中途战役任务触发进度、单位和队列对比、恢复后再次保存、跨端双向迁移或 MO。

## 最终模块逐关复核

`node tests/save-batch.mjs build/final-ra2 2` 复测了 12 关盟军、12 关苏军和两个训练任务。
[RA2 26 项](final-ra2.jsonl)和[尤里 14 项](next-yuri.json)的版本、任务名和
Wasm 摘要逐一匹配 [D2 最终开局](../D2/final.jsonl)。每关在新进程中产生自动档，
导出并在第二个空用户目录导入。测试要求包字节一致、恢复首帧匹配并推进至少
10 帧。40 项均从 1 到 11。存档测试使用本地包挂载，另行生成自动档，
与网页冷缓存开局测试分开执行。未验证战役中途手动存档或胜负衔接。

### 战役暂停菜单回归

RA2 ALL02S，在隔离存档目录内加入多个存档后，旧模块在打开保存列表时复现
`0x781ebc → 0x53c650`。新模块包含列表排序比较函数、删除及控制界面的回调。
运行库在关闭存档列表、等待与确认窗口前发出 WM_DESTROY，确保父菜单可以再次接收点击。

在挂载包目录内运行 tests/startup.mjs，参数为当前目录，RA2 使用
`SIDEBAR=1 MISSION=all02s.map`，尤里使用 `SIDEBAR=command MISSION=all01umd.map`。
分别设置 `PAUSE_TEST=controls|load|save|delete|abort`。RA2 模拟侧栏鼠标消息，
尤里直接发游戏内部菜单命令。子菜单均通过控件鼠标消息操作。
两版均验证打开设置、读档、删除界面后返回，取消中止任务，以及保存、确认、继续。
每次都恢复推进至第 61 步。没有确认删除或中止任务。

保存测试使用隔离的内存存档库，开始时两份存档，保存后能解析三份。
RA2 指定 `PAUSE_EXPORT` 导出新档至不存在的 .r2save 路径，
第二个进程以 `LOAD_SAVE` 读取该文件，恢复第 47 步并推进到第 57 步。
另在本地预览运行 `SIDEBAR_CURSOR=save MISSION=all02s.map SPEED=4 node tests/browser-aot.mjs ra2 8940 1024x768`，
无头 Chrome 模拟指针锁定，验证第二个按钮、Save Game、Back、Resume Mission 和恢复推进。

### 战役胜利计分页

RA2 在 0x69a6ae 将窗口 259 的过程 0x69a7d0 写入 EDX，旧版经
0x5ff63f 间接调用时中断。将该入口加入导出列表后增加 72 个翻译块。
Yuri 的对应过程 0x6c8ff0 已在本机源码包内。新增窗口标识和计分页继续时
需要的 CharToOemBuffA，沿用宿主的 1252 和 437 代码页，无法映射时写问号。

运行 `MISSION=sov01t.map CAMPAIGN_SCORE=1 node /项目路径/tests/startup.mjs .`。
在带有 RA2 挂载清单、资源、元数据、主模块及启动器的隔离测试目录执行，
模块按测试约定命名为 debug.wasm 和 launcher/debug.wasm。仅在该进程内存中
提前启用苏军第一关原有胜利触发器。旧版复现上述地址，新版第 120 步结束任务，
显示 259，点击 GUI:Continue 后请求 sov02t.map。未验证第二关后续剧情。
