# 源码复用评审与本地实验

[实施依赖](README.md) · [验收矩阵](acceptance.md) · [本地验证工具](../../tools/check_dialogs.py)

本轮检出五个公开仓库，阅读了下列源文件、配置、测试和仓库声明。链接固定到实际检查的提交。仅运行了 redalert2-recomp 的对话框解析器与独立的缩放函数实验。其余结论来自静态审阅，未运行游戏、Rust 引擎、CnCNet 或 Chrono Divide 客户端。

## 复用决策

| 来源 | 建议 | 落点与限制 |
|---|---|---|
| redalert2-recomp | 直接调用 dialogs.py 做离线核对。适配启动检查、交互脚本和文件覆盖测试 | 放在 ReRA2 开发工具中。上游 [MIT](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/LICENSE) 和 [NOTICE](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/NOTICE.md) 区分项目代码、游戏及派生产物。不把上游程序、资源或生成物打入网页 |
| VERA20K | 独立实现嵌套资源范围、确定性回放和慢端测试 | [工作区声明](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/Cargo.toml#L139) 与 [LEGAL](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/LEGAL.md) 需同时查看。当前不引入 Rust 引擎或中继服务 |
| Chrono Divide | 用规则覆盖和机器人示例设计测试输入 | [公开仓库](https://github.com/orgs/chronodivide/repositories) 中本次检查 SDK 和示例。SDK 快照未见根许可，示例 [package.json](https://github.com/chronodivide/game-api-playground/blob/f1474df82d81cc61512c8fc8fca6788b801d8105/package.json) 标记 UNLICENSED。未审阅其完整客户端和资源下载实现，不复制配置或代码 |
| CnCNet | 借鉴任务启动、存档预览、地图索引与房间状态 | [GPLv3 文件](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/LICENSE)。保留 C# 客户端与 ReRA2 的独立实现，测试数据自行构造，不依赖客户端或 spawner |
| 现有 ReBF2 / v86 | 继续作为 D9WG 直接复用候选 | B1 先比较[本地差异](baseline.md)，不为迁就第三方客户端更换渲染器 |

上述选择用于安排工程工作。若以后引入源码，记录来源文件、提交、修改和许可通知，逐项复核分发条件。

## 1. 已验证的直接复用

[dialogs.py](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/tools/dialogs.py#L46-L112) 解析普通和扩展 Win32 对话框模板，返回控件 ID、类别、文本键和坐标。它取每个资源的第一种语言。针对 [assets.csv](assets.csv) 中两份 SHA-256 匹配的程序，使用 RecompCore 已固定的 pefile 2024.8.26 运行上游自测，再逐项核对 PE 资源目录和解析结果中的对话框 ID。两份样本都是每个对话框只有一个语言项。下表为静态计数，不能代替控件语义或运行时覆盖率。

| 输入 | 对话框 | 控件 | 静态导入项 | DDRAW | WSOCK32 | Bink |
|---|---:|---:|---:|---:|---:|---:|
| game.exe | 97 | 1473 | 368 | 1 | 19 | 13 |
| gamemd.exe | 98 | 1656 | 371 | 1 | 19 | 13 |

按 DLL 统计，YR 的 KERNEL32 多 2 项，IMM32 多 1 项。两者均导入 DirectDrawCreate，后续 COM 方法要靠动态记录。WSOCK32 包含 EnumProtocolsA、WSAAsyncSelect、sendto、recvfrom，这些是原程序静态依赖。A3 核对加载需求，F2 验证重编译后的联机不依赖旧协议枚举或其窗口消息路径。禁用视频下载仍需解析 Bink 导入。仅凭导入表不能推断调用频率、必需媒体或原版补丁版本。

从 RedAlert2_Recompile 根目录执行以下命令。UPSTREAM 指向检出提交 c973ad7f6e04079f89a46ad38a905bcda7070e32 的 redalert2-recomp 根目录，RA2 和 YR 指向各自安装目录。工具校验上游脚本 SHA-256，不执行游戏，仅输出摘要。无该外部源码时可跳过本项对照，不阻塞正常构建。多语言模板需先扩展解析器再判定。

```sh
../RecompCore/build/venv/bin/python tools/check_dialogs.py \
  "$UPSTREAM/tools/dialogs.py" "$RA2/game.exe" "$YR/gamemd.exe"
```

## 2. redalert2-recomp 的可移植部分

- **A2、A3**。[run_lift.py](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/run_lift.py#L739-L758) 分开识别输入程序与翻译器变动。ReRA2 分别记录输入 SHA-256、RecompCore 提交、profile 摘要、生成参数及工具链。只改菜单样式不重译游戏，换 profile 不得沿用旧产物。
- **A5、C3**。[conformance.py](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/tools/conformance.py#L54-L73) 按加载、窗口、DDraw、首帧、视频、菜单打点，另比较[翻译异常指标](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/tools/conformance.py#L122-L137)。改成具名事件逐项核对，不能仅看通过总数。无视频模式必须观测跳过后菜单可操作，不能要求出现五帧视频。不要复用其固定地址或 pcrecomp 指标阈值。
- **B3、C4**。[host.c](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/src/runtime/host.c#L518-L555) 将主表面 Blt 与战场帧复制分开计数。分别跟踪写入、提交和画面变化，先用实际调用确认本机路径。勿将其 D3D11 展示器搬到 D9WG。
- **B3、D1**。单独编译 [present.c 的 fit](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/src/runtime/present.c#L280-L295)，输入画布 640×360、游戏 800×600。保持比例输出矩形 (80,0)–(560,360)，整数模式输出 (−80,−120)–(720,480)。后者会超出画布。ReRA2 在容不下 1 倍时临时按比例缩小，显示和鼠标共用同一矩形，不改全局偏好。
- **C4、C6**。[playtest.py](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/tools/playtest.py#L397-L410) 用部署、生产、放置事件验证建造流程，固定坐标依赖分辨率。改用菜单控件 ID、游戏逻辑坐标和事件等待，同时保留独立的真实鼠标测试，避免脚本绕开命中问题。
- **C2、E1**。[mods.c](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/src/runtime/mods.c#L57-L78) 读时回落、保留内容写入时先复制，[枚举](https://github.com/sp00nznet/redalert2-recomp/blob/c973ad7f6e04079f89a46ad38a905bcda7070e32/src/runtime/mods.c#L126-L161) 忽略大小写去重。ReRA2 写入用户层，验证枚举、打开与覆盖命中同一来源。

## 3. VERA20K 的测试策略

- **H1**。[MixArchive](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/src/assets/mix_archive.rs#L494-L518) 为嵌套条目建立共享视图，外部数据另走读取路径。ReRA2 将子范围映射为父对象的偏移与长度，校验跨块、边界和缓存复用。仅在确认直接字节映射时使用。原引擎负责解释文件，R2 层无需另写完整 MIX 引擎。该源码未证明远程冷启动成本。
- **F1**。[逐帧测试](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/src/sim/replay_determinism_tests.rs#L69-L120) 记录到期命令和每帧摘要。[生产回放](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/src/sim/production/production_replay_tests.rs#L192-L245) 对比两次真实执行和一次回放。加入改一条命令的反例，确认摘要能检测差异。原始素材缺失应记 BLOCKED，避免跳过后误报成功。
- **C6、E3**。[低电力建造测试](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/src/sim/production/ares_build_time_tests.rs#L40-62) 提供扩展行为的可测场景。先测足电、缺电和断电，若目标 MO 确实使用该扩展，再验证配置生效及读档恢复。数值取各自参考环境，不能用 VERA20K 代替 MO。
- **F8**。[中继节奏测试](https://github.com/YuriPlanet/vera20k/blob/569f5f89de70044d8157ad4e0d90304d33bd4b29/services/relay-protocol/src/sequenced/tests/pace_replay.rs#L431-L478) 模拟短暂停顿和持续算力不足。分别记录可执行帧积压、缺输入等待与渲染耗时，验证恢复后能继续同步。保留原游戏推进语义，不照搬中继时钟。

## 4. Chrono Divide 的公开边界

- **D3、E1**。[SDK 资源顺序](https://github.com/chronodivide/mod-sdk/blob/e2ebc362de9c1e4d7762a229773b2c356a4f8a12/README.md#L98-L125) 与 [rulescd.ini](https://github.com/chronodivide/mod-sdk/blob/e2ebc362de9c1e4d7762a229773b2c356a4f8a12/src/ra2cd.mix/rulescd.ini#L1-L15) 表明同名文件选择和 INI 键合并是两种操作。设计同名散件、包内同名项、局部键覆盖、撤销 Mod 四类夹具。不要把 CD 的默认游戏规则合入 RA2/YR，也不默认做全局 INI 合并。
- **C4、F1**。[exampleBot.ts](https://github.com/chronodivide/game-api-playground/blob/f1474df82d81cc61512c8fc8fca6788b801d8105/src/exampleBot.ts#L16-L45) 按模拟 tick 观察部署结果，再推进下一步。[事件与收尾](https://github.com/chronodivide/game-api-playground/blob/f1474df82d81cc61512c8fc8fca6788b801d8105/src/exampleBot.ts#L78-L93) 和 [回放保存](https://github.com/chronodivide/game-api-playground/blob/f1474df82d81cc61512c8fc8fca6788b801d8105/src/exampleBot.ts#L144-L153) 可借鉴到无画面场景驱动。每步记录预期事件、最迟模拟帧和失败时的状态。无需依赖其 npm 游戏 API。

## 5. CnCNet 的前端与运行时边界

- **D2、S1、E2**。[SpawnIniWriter](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/ClientCore/Launch/Spawner/SpawnIniWriter.cs#L58-L111) 分开生成新任务、读取任务请求。[任务测试](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/ClientCore.Tests/Launch/SpawnIniWriterMissionTests.cs#L26-102) 覆盖资料片、自定义关和没有任务描述的存档。ReRA2 建立有类型的启动请求，输出规范化快照，不假定原程序原生识别 spawn.ini。MO 单独核实客户端生成的配置和扩展能力。
- **S1**。[OleSavedGameReader](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/DXMainClient/Domain/OleSavedGameReader.cs#L13-L61) 读取复合文档中的 Scenario Description 和可选 CustomMissionID。先确认实际存档容器，识别失败保留原始字节并显示未知，不能据此宣布可恢复。分开报告元数据读取和实际游戏恢复。
- **D3**。[MapLoader](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/DXMainClient/Domain/Multiplayer/MapLoader.cs#L33-L50) 管理版本化缓存，[加载流程](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/DXMainClient/Domain/Multiplayer/MapLoader.cs#L150-L161) 将共享集合的写入串行化。地图解析可并发，写入索引时按稳定顺序提交，缓存键含地图摘要、profile 和解析器版本。
- **F3、F4、F7**。[ChangeMap](https://github.com/CnCNet/xna-cncnet-client/blob/e0a70632eb48ef3b21a1f2ad9853e6f9b5527761/DXMainClient/DXGUI/Multiplayer/GameLobby/MultiplayerGameLobby.cs#L1503-L1517) 更新准备状态并延后自动启动。ReRA2 进一步给房间配置加修订号。换图、规则或 Mod 变化后，旧版准备消息无效，所有成员完成新版预取与校验后才能开局。
