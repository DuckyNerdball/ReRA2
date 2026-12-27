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
PYTHONPATH=tools python3.11 -B -c "from aot import compile_guest, Path; d=Path('build/omega').resolve(); compile_guest(d/'src',d,8,1)"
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

## 本机回归记录

独立包默认编译和隔离开发构建的 MO 模块 SHA-256 均为
`9cdb67fb6bbd7e6d1987b0d0c75eb6ef092cb0edb83c3e183e021eb49aee669a`。
Chrome 首次观测到达到测试阈值时，盟军、苏军、厄普西隆和焚风分别为第 32、32、35、123 步，
Action Reaction 为第 33 步。8940 站点返回相同摘要，焚风再次运行到第 126 步。
这些数字是测试结束时的模拟步数，不代表帧率。

浏览器回归测试还检查实际请求的资源。组装站点上的 FNOBODY 和 Action Reaction
分别推进至第 125 和 31 步，均请求了 omega/debug.wasm、omega/meta.json 和
omega/data.bin，另一个 Wasm 请求是尤里启动器。两次均未发现 DLL 请求。

在 8940 上运行 suite，五次均从第 1 步开始观测。盟军、苏军、厄普西隆、焚风第一关分别推进至第 32、32、36、126 步，Action Reaction 推进至第 34 步。五次都只加载扩展版 Wasm 和尤里启动器，未请求 DLL。
