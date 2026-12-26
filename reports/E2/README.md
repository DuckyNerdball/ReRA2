# E2 心灵终结 3.3.6 本机盘点

固定 3.3.0 基础目录，3.3.6 补丁同路径优先。两个目录只读。复核命令如下，输出必须是新文件。

```sh
python3 tools/mental_omega.py --base ~/Downloads/MentalOmega330Mod --patch ~/Downloads/MentalOmega336Patch --output build/mo-inventory.json
python3 tests/mental_omega.py
```

本机打包时可给 tools/stage.py 添加 `--mo-dirs ~/Downloads/MentalOmega330Mod ~/Downloads/MentalOmega336Patch`。只向版本索引写检测摘要。未提供这两个目录时保留未安装状态。没有为 MO 生成可运行配置、资源对象或存档入口。Chrome 启动器测试检查英文、中文提示以及不可启动状态。

## 清单与来源

补丁 version 的 1450 行有一条重复，按路径计 1449 项。补丁提供 939，基础目录补 510。1445 项匹配清单，4 个音频文件仅核对整 KiB 大小。基础版 expandmo97.mix、expandmo99.mix 与旧清单不符，补丁同名文件均通过新清单。expandmo95.mix、expandmo96.mix 在两版清单之外，只有大小记录。以上检查无法证明安装来源或未列文件的完整性。

YR 1.001 的 gamemd.exe、BINKW32.dll、Blowfish.dll、language.mix、langmd.mix、ra2.mix、ra2md.mix 七项既有盘点记录与项目配置匹配。PE 版本 1.0.1.1，发行来源仍待确认。readmeMO.txt 第 45 行要求明确许可后才能重新上传，MO 文件不进入仓库和发布包。

## 运行边界

| 功能 | 依据与结论 |
|---|---|
| 资源与设置 | 可读取 Resources/ClientDefinitions.ini。客户端为 MentalOmegaClient.exe，设置文件 RA2MO.ini 来自基础目录。必须与 Yuri 设置隔离。 |
| 战役与遭遇战 | INI/BattleClient.ini 有 97 个 Scenario 字段，INI/MentalOmegaMaps.ini 有 708 条地图索引。CopyMissionsToSpawnmapINI 为 false。INI/Game Options、INI/Map Code 的合并顺序、启动器写出的场景与玩家配置仍需参考运行对照。条目数不能作为可玩数。 |
| 原生启动 | 配置指定 Syringe.exe 0.7.3.0、gamemd.exe 和参数 `-CD -SPEEDCONTROL -LOG`。未执行下载程序。Ares.dll 20.333.289.0 及其声明文件存在。网页无法直接加载这些 Win32 扩展。 |
| 其他依赖 | cncnet5.dll、cncnet5mo.dll 存在，单机是否依赖待确认。FHCConfig 中的 Phobos 字样不足以证明必需。 |
| E3 | BLOCKED。缺少已验证且允许移植的 Ares 实现。先以 No Rush 模式的 SW.InitialReady、SW.AutoFire、SW.ManualFire 为对照，记录首次就绪帧、自动触发帧、目标与手动输入结果。需要规则加载、所有者创建和释放、目标查询、逐帧事件及存档恢复接口。重载后比较事件序列，避免重复触发。 |
| E4 | BLOCKED。待扩展验证后，分别测任务、地图、阵营效果及跨端读档。不回退到普通 Yuri。 |

## 战役入口复核

本机 3.3.0 基础目录与 3.3.6 补丁合并校验后，补丁清单没有缺项或不匹配项。
Ares.dll、Ares.dll.inj 和 Syringe.exe 三项匹配。现有 Windows 文件不能直接供
浏览器使用。独立构建包只提供 RA2、Yuri 和两个启动器。站点 MO 索引只有
`inspection` 与 `catalog`，没有启动配置或游戏资源挂载表。当前 97 条简报来自
BattleClient.ini，读取简报不涉及引擎执行。重新导入自定义地图也不能补齐运行时。

本机隔离 Chrome 使用 `tests/launcher.py` 验证中英文提示，使用
`node tests/modes-browser.mjs <本地站点地址>` 验证 MO 可查看首末两条简报、
地图及大厅，简报页不提供无效的启动或难度控件，RA2 和 Yuri 仍保留启动按钮。
尚需完成 E3 的扩展接入、独立资源挂载和任务配置，再用 E4 验证真实任务。
