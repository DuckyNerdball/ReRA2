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
修改源码后可用 `--development` 将不同版本编译至单独目录。下方组装命令只接受与资源包匹配的版本。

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
