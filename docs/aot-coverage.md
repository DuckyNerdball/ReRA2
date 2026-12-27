# 战役和遭遇战的 AOT 覆盖检查

日常构建使用[本地源码包](source-kit.md)。以下步骤用于维护私有翻译源。只有扩展翻译范围时才需要匹配的原始输入、RecompCore 和翻译环境。浏览器和下载版均不加载翻译器。

## 扩展翻译

在仓库根目录使用新的输出目录。以已导出的源码包和本机 3.3.6 为例。

```sh
PY=../RecompCore/build/venv/bin/python
"$PY" -B tools/aot_expand.py ra2 build/standalone-src/src/ra2 build/expanded/ra2
"$PY" -B tools/aot_expand.py yuri build/standalone-src/src/yuri build/expanded/yuri
"$PY" -B tools/omega_export.py ~/Downloads/MentalOmega336Patch build/expanded/ares
"$PY" -B tools/omega_link.py build/expanded/yuri/main build/expanded/ares build/expanded/omega
```

先扫描已翻译的代码指针、带索引的表和只读表中与已知入口相邻的槽位，再沿新入口的控制流继续翻译，直到没有新的候选入口。对无法判定为函数的数值，保留在 coverage.json 的 review 数组中。不能把落在代码段里的颜色值、偏移量或跳转表数据当作函数编译。扩展版同时保留 Ares 挂接点、原始代码别名和回调。

在开发源码包副本中将 src/{ra2,yuri}/{main,launcher} 替换为相应的扩展目录，排除 pe.bin。用 omega/src 替换 src/omega/main 并放入 license_ares.txt。保持工具、头文件和网页模板为本次构建的版本。按源码包说明使用 --development 生成开发 Wasm。新代码覆盖的字节可能改变初始化数据，因此必须同步更新资源。

```sh
python3 tools/aot_stage.py build/local-standalone build/expanded build/dev-wasm build/expanded-site --omega build/expanded/omega
python3 tools/source_kit.py build/expanded-src --ra2 build/expanded/ra2 --yuri build/expanded/yuri --omega build/expanded/omega --stage build/expanded-site
python3 tools/aot_audit.py build/expanded-src --report build/coverage.json
node tests/aot-renderers.mjs build/expanded-site
```

再从导出的源码包按固定摘要编译，重新采集开场资源访问记录，并运行 tools/verify_openings.py 检查新站点。不要复用旧构建的预加载清单。

## 回归边界

尤里盟军第四关 Tomb Raided 的 0x75683e 经体素绘制表第 6 号槽跳转到 0x757980。测试在 RA2、尤里和 MO 各自的实际表上调用全部 32 个槽，使用空绘制区间检查分派、返回地址和栈平衡。画面与剧情仍需实机回归。

本次五个模块共 837,542 个块。已知静态目标、列明的回调和 1,448 条扩展绑定检查通过。仍可能由运行时状态产生未见过的间接目标。发现此类地址时，应保留调用点、目标、版本、地图和触发操作，验证指针来源后扩展离线翻译，并添加回归用例。
