# E1 本地资源 Mod

在 Red Alert 2 或 Yuri’s Revenge 二级菜单中打开 Mod 面板。每次选择一组散件作为一个包，可附带 mod.json，例如 `{"game":"ra2","name":"Demo","version":"1"}`。可选 release 和 content 用于绑定发行版和内容摘要。文件保存在当前站点，清除站点数据前请备份存档和原始文件。

同名文件忽略大小写，最后启用的包整文件覆盖，面板标出冲突。不合并 INI 键，MIX 包内查找交给引擎。禁用全部包后恢复基础资源和基础存档。启用顺序与包摘要参与存档隔离。只接收白名单资源，不能用此入口安装 DLL 或心灵终结。

## 验证

- node tests/mods.mjs、node tests/launcher.mjs、node tests/options.mjs 和 python3 tests/launcher.py 通过。浏览器使用真实 OPFS 验证两个 INI 包的冲突、顺序和存档隔离。
- 对 build/direct-ra2 和 build/direct-yuri 分别运行 node tests/mod-guest.mjs 包目录 build/local-standalone。使用临时 CSF 副本，两版引擎国家列表依次读到 America、Layer A、Layer B、Layer A、America，对应无包、A、AB、BA、全部禁用。
- MIX 同名覆盖只有合成测试，尚未实机验证包内条目冲突。
