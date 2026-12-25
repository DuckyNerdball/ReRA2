# D1 浏览器 AOT 宿主

用已有的私有 AOT 包在仓库根目录启动只读服务。另开终端运行浏览器测试，或打开服务打印的本地地址，选择对应版本。服务只绑定 127.0.0.1，测试使用临时 Chrome 配置，结束后删除该配置。手动打开时浏览器会在当前站点的 OPFS 缓存已验证的资源块和设置。

```sh
python3 tools/serve-aot.py build/aot-yu --port 8921
node tests/browser-aot.mjs yuri 8921
```

服务默认使用包内的 mount.json 与 assets.bin。已有同一版本的只读磁盘映射时可以加 `--mount build/c6yu/mount.json`，服务直接从镜像读取对应范围。启动时读取允许的文件并建立 SHA-256 分块索引。服务不提供浏览目录、上传、写盘、原始磁盘、EXE 或 DLL 路由。请保持服务私有。测试默认使用 macOS Google Chrome，其他路径用 CHROME 环境变量指定。

页面默认从 versions.json 选择版本，保留 window.reRA2 注入接口。宿主额外读取 config.volume 的 serial、label、sectors，并以主模块 URL 为基准读取 meta.json、pe.bin、server.bin、launcher/debug.wasm、launcher/meta.json、launcher/pe.bin。两份模块异步实例化，入口调用翻译后的启动器和主程序。映射数据的生成与限制见 [AOT 说明](../AOT.md)。

鼠标输入按 Canvas 显示范围换算，再根据当前窗口和可见控件位置投递。画面来自 DirectDraw 主表面的 RGB565 数据。测试通过 Chrome 的鼠标事件点击实际页面并检查对话框编号、画布尺寸与颜色数。未增加测试专用的游戏内命令。

## 范围

当前只验证本地菜单路径。沿用跳过片头的测试方式，缺失电影归档时提供内存中的 10 字节占位文件。支持画面缩放和基本键鼠输入，Web Audio 接入独立上下文，未核验实际听感、热键映射、全屏、游戏分辨率与速度设置、电影、完整对局、联网或外部托管。原始 web/versions.json 保持未部署状态。

本机使用 build/c6yu 的 174630 个主程序块、3822 个启动器块所生成的 C++ 编译为 -O0 Wasm，主模块约 112 MiB。服务使用 --mount 直接读取原镜像。Chrome 测试通过，五次采样的对话框编号为 226 → 256 → 258 → 256 → 226，均为 800×600，分别有 454、453、1169、454、453 种颜色。采样值随时间变化，不能据此判断与原版逐像素一致。另通过 node tests/launcher.mjs、python3 tests/launcher.py 与 node tests/media.mjs。

## RA2 干净构建复测

通过 `MEDIA=skip ../RecompCore/build/venv/bin/python tools/aot.py build/verify-capture --capture ra2 -O2 -j2` 构建，临时译码目录已自动清除。使用同一服务脚本启动包内资源，运行 `node tests/browser-aot.mjs ra2 8937`。本地 Chrome 全新配置下，226 → 256 → 258 → 256 → 226 均为 1024×768，画布分别采得 452、452、863、453、452 种颜色。RA2 的 800×600 菜单在主表面居中，点击位置按两侧各 112、上下各 84 像素修正。该测试止于主菜单。
