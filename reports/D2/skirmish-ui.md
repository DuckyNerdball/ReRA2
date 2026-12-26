# 网页遭遇战

本机准备资源时运行 `node tools/map_previews.mjs` 和 `python3 tools/menu_clip.py build/direct-yuri build/menu-yuri.webm`。给 tools/stage.py 添加 `--previews build/map-previews --menu-clip build/menu-yuri.webm`。生成的地图图像与无声菜单短片只留在本机。只在打开对应版本时按需读取，按版本加入离线清单。

游戏类型按引擎的编号和地图标签筛选。RA2 7 种，尤里另有团队联盟。合作任务不在遭遇战列表。两版合计 267 个地图条目。尤里可选择队伍和出生点，敌我数量随地图容量调整。自由交战关闭组队。随机地图由网页生成，本局临时挂载，用作战模式启动。支持三种植被密度、两种气候、三档光照、尺寸和矿量，2 至 8 个出生点。未实现原版生成器的全部地貌和保存界面。

## 验证

- node tests/match.mjs 检查模式与地图、人数、队伍、出生点冲突及三种生成尺寸的往返解析。
- python3 tests/launcher.py 验证 Chrome 切换模式、敌我数量、地图和生成预览。python3 tests/menu-display.py build/local-standalone build/menu-yuri.webm 验证菜单动画和战役原生加载显示。
- 在隔离的本地包中用 DIRECT_SKIRMISH=1 和 STAGED_TREE 指向本地站点运行 tests/startup.mjs。RA2 自由交战、尤里邪恶联盟和团队联盟、两版随机地图、尤里 Tournament Map 8 人开局均从模拟帧 1 推进至 11。TEAM=1 TOURNAMENT=1 检查尤里指定出生点及双方队伍。TEAM=1 RANDOM_MAP=1 MAP_SIZE=112 检查三人组队及大型随机地图。只验证开局，未覆盖全图全模式结算。
