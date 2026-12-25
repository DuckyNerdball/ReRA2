# S1 · 单机存档（部分通过）

首页从已部署版本的 `saves` 配置启用「存档管理」和「继续游戏」。同一入口按保存时间选择最近可校验的存档。读取期间只让原版的载入列表枚举选定文件，依次操作 226/1667、256/1673、183/1039，提交后恢复全部档位。部署的 AOT 模块仍需有对应的读取和对局代码。仅含菜单的模块无法完成恢复。

## 存储和文件格式

- C4 的 IStorage.Commit 先构造完整复合文档，然后一次替换。浏览器通过 OPFS 的 createWritable 关闭提交，本机诊断通过同目录临时文件重命名。提交失败返回写入错误，容量不足返回 STG_E_MEDIUMFULL，旧档保持可用。资源块使用 `blocks/`，存档独立放在 `saves/<入口>/<兼容摘要>/`。清除整个站点数据会删除存档。
- `.r2save` 由四字节小端清单长度、UTF-8 JSON、未改动的 SAV 字节和覆盖前三部分的 SHA-256 十六进制尾标组成。清单记录格式、游戏、发布版本、构建和资源摘要、原版内部版本、模式、时间、原文件名、长度与 SHA-256、任务或地图信息及 Mod 标记。兼容摘要由入口、发布版本、程序构建和挂载内容计算。当前按完全匹配处理。校验值仅检测完整性。
- 读取复合文档的 Scenario Description 和 Scenario Number，缺描述时显示未知。GameType 0 按战役处理，其他值在单机入口暂按遭遇战处理。战役自动档另由文件名推断任务标识。自制地图按描述匹配已导入的名称或路径，匹配后保存并核对路径和摘要。内置内容由挂载清单摘要约束。缺描述、玩家改名和未匹配的自制地图尚需引擎提供精确地图标识。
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

两次实测使用 D2 的本地已编译模块并按需扩编，未在发布版浏览器中完成真实战场恢复。当前证据仅覆盖战役开局自动档。中途存档的触发进度、资金、单位、队列、再次保存、两版遭遇战端到端恢复和跨端往返仍待验证。C4 有独立的尤里版遭遇战裸档记录，未计入本次管理器验收。
