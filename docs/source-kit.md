# 本地源码构建

这是私人构建包，含 RA2 与尤里的复仇的已翻译 C++、启动器、运行库头文件和构建脚本。
将整个源码包保存在站点目录外。不要将源码包、个人存档或构建目录上传到资源桶。

## 只编译 Wasm

使用 Python 3.11+ 和已激活、已初始化的 Emscripten 7.0.5。在源码包根目录执行以下命令。
编译时不需要游戏资源、原版程序、DLL、旧 Wasm、翻译缓存或相邻的 RecompCore 工程。

```sh
python3 tools/source_build.py ../source-wasm -j 5
```

默认生成 ra2.wasm、yuri.wasm、ra2-launcher.wasm 和 yuri-launcher.wasm。每款游戏的战役、读档和遭遇战共用一个主程序。
可用 `--target ra2` 单独编译，重复传入该参数可选多个目标。
每个模块与 targets.json 的 SHA-256 一致才会替换输出文件。
修改源码后可用 `--development` 将不同版本编译至单独目录。默认组装只接受与资源包匹配的版本。

## 组装并启动

另行提供同一版本的 game-data 目录，包含网页、配置、初始化数据、媒体和游戏资源。
组装使用新的空路径，读取资源清单并逐文件校验。Node 22+ 用于额外审计。

```sh
python3 tools/source_site.py ../game-data ../source-site --wasm ../source-wasm
node tools/audit-stage.mjs ../source-site --offline --all-choices
python3 tools/serve-stage.py ../source-site --port 8941
```

在 Chrome 打开 [本机站点](http://127.0.0.1:8941/)。浏览器存档按来源隔离，换端口后不会自动显示其他端口的存档。
资源包中的 pe.bin、server.bin 是原始输入派生的初始化数据。重新生成这些数据及翻译未覆盖的执行路径仍需要原始输入。
## 本机心灵终结扩展

如果 targets.json 中有 omega，源码包另含扩展版尤里引擎及 Ares 许可文件。
This product includes software developed by the Ares Contributors.
与该扩展配套的独立资源包有 omega/checksums.json。使用这套资源时，在编译四个基础模块后、
组装站点前，另执行以下命令。全部 MO 任务与遭遇战共用这一份扩展引擎及原有尤里启动器。

```sh
python3 tools/source_build.py ../source-wasm --target omega -j 5
```

MO 使用 640 MiB 静态客机内存、常用代码块快速分派和固定目标尾调用。浏览器需支持 WebAssembly 尾调用和 SIMD。直接跳转与普通分派共用每片 8192 个代码块的预算。

组装命令不变。会校验扩展模块、初始化数据、许可、资源索引和各资源文件。
此模块仅供本机，普通下载包和 Cloudflare 导出都不包含它。扩展只覆盖已翻译的执行路径。
MO 的源码和资源需同时匹配本机版本，开发模式不会忽略扩展校验失败。

## 独立开发构建

修改已翻译的 C++ 或构建优化后，可用同一份游戏数据生成独立的本机开发站点。
下例从源码编译四个模块。目录名可自行指定，站点输出目录必须尚不存在。

```sh
python3 tools/source_build.py ../dev-wasm --development -j 5
python3 tools/source_site.py ../game-data ../dev-site --wasm ../dev-wasm --development
node tools/audit-stage.mjs ../dev-site --offline --all-choices
python3 tools/serve-stage.py ../dev-site --port 8945
```

RA2 主程序默认优化步兵寻路查询和音频解码循环。开发版可分别使用 `--no-path-queries` 和 `--no-audio-loops` 关闭它们以对照性能。单位引用扫描仍需显式启用 `--reference-scans`。这三个开关只适用于 RA2 主程序开发构建。尤里主程序开发版可另加 `--pixel-loops`，在六组像素循环内使用局部寄存器副本。
RA2 开发版可用 `--path-lookahead` 测试连续执行移动成本查询，需保留寻路查询优化。当前万人回放中没有明确收益，默认关闭。
RA2、尤里和 MO 主程序默认对符合条件的 REP MOVS 和 REP STOS 启用 Wasm 批量复制和填充。启动器保持原实现。使用 `--development --scalar-strings` 可对比逐项版本。

默认构建要求浏览器支持 Wasm SIMD。两个主程序各自实现 RGB565 像素比较和转换，
每个主程序为画面预留约 11.9 MiB 缓冲区。只有当前游戏的主程序和启动器需要加载。
像素数超过 1920×1080 或宽度为奇数时使用 JavaScript 转换。无需额外的 Wasm 模块。
组装同版游戏数据时不需要附加显示参数。

单独在开发版编译时增加 `--render-probe` 可导出实验重绘入口。仅供本地诊断，
正常游戏不会自动启用额外重绘。启动器不包含 SIMD 显示代码或重绘入口。

只对自己编译的模块使用开发模式。它允许四个指定模块的哈希变化，仍校验其余输入。在开发站点上测试源码包中的显示代码时，给 source_site.py 增加 --simd-display 参数。原始输入校验完成后会从源码包更新 runtime.mjs、rgb565.mjs 和离线清单。
主程序或启动器发生变化时，对应游戏会获得新的构建目录、存档标识及离线索引。
原游戏数据、旧存档和正式站点保持不变。开发版移除原构建的预取记录，保留任务选择，
不能用旧版开局记录通过 `--all-openings` 验收。启动前运行上述 Node 审计检查模块接口。

### 战役影片

本机资源树包含 RA2 的 movies01.mix、movies02.mix 和尤里的 movmd03.mix，
以及从这三个包转换的浏览器视频。Wasm 编译不需要影片、FFmpeg 或原版程序。
从已有 game-data 组装站点时会同时校验并复制影片，转换只在准备资源树时执行。

从带影片的本地 assets.bin 包制备资源时，给 tools/stage.py 加上 `--video`。
已有测试站点也可分别运行 `python3 tools/campaign_clips.py 挂载清单路径 站点目录`。
清单需包含 game、image 以及对应影片包的 entries 区间，image 路径相对工作目录。
转换使用本地 FFmpeg，文件仅存放在私有资源树。下载版需要从用户所选目录挂载相应影片包。

游戏打开影片时按包大小和包内偏移匹配片段。全屏影片可跳过，140×110 通讯影片
跟随游戏视口缩放，触发时机取决于任务脚本。用临时 Chrome 配置测试第二关的示例为

```sh
node tests/briefing-browser.mjs 1024x768 8940 all02s.map
node tests/briefing-browser.mjs 1024x768 8940 all02umd.map
```

开发构建可加 `--profile-names` 保留 Wasm 函数名，供 Chrome CPU 采样使用。
函数名包含内部实现信息，采样模块只在本机使用。发布构建不接受该选项。

若要区分步兵通行判断和主循环的采样，RA2 开发版可同时使用
`--profile-names --limit-inlining --path-queries`。
`--limit-inlining` 将 Binaryen 对单一调用者函数的内联阈值设为 128。
它会改变生成的指令和耗时，仅在 RA2 主模块生效。比较时应保持两侧使用相同的内联设置。

## AOT 完整性检查

在源码包根目录执行以下命令，可以在编译前单独检查所有模块。报告含有本地控制流地址，请保存在私有构建目录中。

```sh
python3 tools/aot_audit.py . --report ../aot-coverage.json
```

每次编译也会检查所选模块的分派清单、C++ 定义、静态调用和跳转、导出时记录的回调、体素绘制表、网页战役和遭遇战入口以及扩展绑定。缺少已知目标会终止编译。扩展的异常处理函数后面紧跟一张跳转表，导出时校验其五个值，审计单独统计这一处不会返回的调用。

报告中的 `computed_call`、`computed_jump` 是运行中计算地址的调用点数。同一处可以有多个目标。静态检查通过不能证明所有间接目标都已覆盖。运行时仍会明确报告未知地址，供离线补译和回归测试使用。
