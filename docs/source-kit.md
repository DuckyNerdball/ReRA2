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
源码包只覆盖当前已翻译的模块，未包含心灵终结 Ares 运行时。

## 独立开发构建

修改已翻译的 C++ 或构建优化后，可用同一份游戏数据生成独立的本机开发站点。
下例从源码编译四个模块。目录名可自行指定，站点输出目录必须尚不存在。

```sh
python3 tools/source_build.py ../dev-wasm --development -j 5
python3 tools/source_site.py ../game-data ../dev-site --wasm ../dev-wasm --development
node tools/audit-stage.mjs ../dev-site --offline --all-choices
python3 tools/serve-stage.py ../dev-site --port 8945
```

需要复测步兵寻路优化时，在开发版编译命令中另加 `--path-queries`。复测单位引用扫描时加 `--reference-scans`。这两个开关可独立使用，均要求开发模式和 RA2 主程序。默认构建仍按原发布摘要验证。

在支持 Wasm SIMD 的浏览器里，可以用以下命令试用主模块内的 RGB565 像素比较与转换。
两条命令都要加 `--simd-display`，分别编译主程序和安装对应的网页显示代码。
这不会新增任何 Wasm 文件。每个启用的主程序预留约 11.9 MiB 画面缓冲。
像素数超过 1920×1080 或宽度为奇数时使用 JavaScript 转换。

```sh
python3 tools/source_build.py ../display-wasm --development --simd-display -j 5
python3 tools/source_site.py ../game-data ../display-site --wasm ../display-wasm --development --simd-display
node tools/audit-stage.mjs ../display-site --offline --all-choices
```

单独在开发版编译时增加 `--render-probe` 可导出实验重绘入口。仅供本地诊断，
正常游戏不会自动启用额外重绘。两个显示开关均跳过启动器。

只对自己编译的模块使用开发模式。它允许四个指定模块的哈希变化，仍校验其余输入。启用 SIMD 显示后，在校验完成后从源码包更新 runtime.mjs、rgb565.mjs 和离线清单。
主程序或启动器发生变化时，对应游戏会获得新的构建目录、存档标识及离线索引。
原游戏数据、旧存档和正式站点保持不变。开发版移除原构建的预取记录，保留任务选择，
不能用旧版开局记录通过 `--all-openings` 验收。启动前运行上述 Node 审计检查模块接口。
