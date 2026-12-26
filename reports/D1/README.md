# D1 · 入口及全局设置（部分通过）

基线 8f78631。下列入口测试使用合成数据。另见[真实 Wasm 浏览器验收](browser.md)。测试脚本内置输入，SHA-256 前 12 位分别是 0b5f24b7524c、b5e397e75e43。

- `node tests/launcher.mjs` 通过。验证本机 settings.json 重开、静音、临时分辨率和房间速度、按键冲突、合装与分目录、缺件、目录失效、同名错误版本、取消加载。
- `python3 tests/launcher.py` 在 macOS 无头 Chrome 通过。实际打开首页 DOM，使用合成索引与空 Wasm。首次零游戏请求，RA2 → Yuri → Mental Omega → RA2 各自只请求所选配置和模块，旧会话收到中止信号、容器移除。首页与宿主使用同一面板，取消、应用、恢复默认和 OPFS 重读符合预期。

## 宿主接入

默认 web/index.html 读取 versions.json，未部署的入口各自说明原因。部署时在页面模块前提供 window.reRA2 对象，包含 index、C2 store 及 run。下载版另提供 chooseDirectory(id)，返回只读 FileSystemDirectoryHandle，并用 tools/local-store.mjs 的用户数据目录存储。索引按 profile 提供 config URL、release，或 reason。下载版同时提供 required 数组，每项含小写根目录 path、digest，MO 可从 Yuri 补齐的条目标 base。点击后校验 SHA-256。网页配置含相同 profile、release、wasm URL、H1 menu 索引，可提供 supported 分辨率列表。

run 接收编译后的 module、C2 files、id、container、signal、settings、warning 和打开面板的 options 回调。宿主完成挂载后返回，监听 container 的 settings 事件并在 signal 中止时释放资源。

本地 Chrome 已验证 YR 实际菜单画面、鼠标逐级往返及媒体绑定。仍缺公开发行清单、游戏内音量与速度变化、实际 MO 扩展、目录授权跨重启和整局资源请求验证。目录只扫描根层，去重限单次挂载。D1 暂不标为整体验收通过。

## 中文和 English

F10 打开全局设置。语言按钮先预览设置面板，应用后同步首页、战役选择、存档和地图工具。取消或 Esc 不改持久设置。切换不会自动退出对局。游戏内文字随下次启动切换，保留原版语音和视频。网页中文使用简体，两个安装包内的游戏中文为繁体。

默认中文时启动器仅从本次挂载中移除独立的英文 ra2.csf 或 ra2md.csf，让游戏读取 language.mix 或 langmd.mix 中的中文条目。切回英文后，下一次挂载重新提供独立 CSF。原始文件和资源摘要保持不变。自定义内容、外部文件名和部分底层诊断仍可能使用原文。

- `python3 tests/launcher.py` 验证设置预览、取消、选关保留、持久化和切回中文。
- `node tests/options.mjs` 验证双版本的英文 → 中文 → 英文挂载隔离。
- 两版均以临时 Chrome 配置核对了主菜单文字、单人和遭遇战菜单往返。英文测试先在设置中切换并应用，再刷新页面进入游戏。复测命令如 `LANGUAGE=en node tests/browser-aot.mjs yuri 8938 800x600`。

[中文开局抽测](zh-sample.jsonl) 保留五项结果。RA2 盟军第一、第二关和苏军第五关，尤里版盟军第一、第二关。均请求目标地图、推进至少十个模拟帧并产生可解析的自动档。中文资源回归不作逐关通关结论。浏览器另行核对了[两种语言的菜单](menu-languages.json)。

```sh
STAGED_TREE=build/local-standalone node tests/campaign-batch.mjs build/final-ra2 --sample
STAGED_TREE=build/local-standalone node tests/campaign-batch.mjs build/next-yuri --sample
```
