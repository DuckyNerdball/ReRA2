# 局域网双端组合测试

用不含战役影片的本地发布目录生成临时下载包。在项目根目录运行以下命令，下载包目录需为空。

```sh
python3.11 -B tools/download_build.py build/cloudflare/site build/benchmarks/f7-local
NODE_PATH="$(npm root -g)/wrangler/node_modules" TEST_STAGE=build/cloudflare/site \
  TEST_DOWNLOAD=build/benchmarks/f7-local node tests/internet.mjs --lan --matrix
```

每组启动新的本机 Chrome，使用两个同源子页面。网页端由本地测试服务加载工作区脚本，
下载端使用打包脚本并通过文件选择器挂载测试资源。目录使用下载包中的
`lan.py` 和临时端口，测试将默认回环地址映射至此端口。两端必须自动列房、
点击加入、准备并直连。进入游戏后，测试让后续目录请求失败，要求双方仍能
推进至少 40 步且采样差不超过两步，随后向加入端发送 `gameexit`，确认双方退出。

表内数字依次为房主和加入端退出前采样的模拟步数。

| 房主 | 加入端 | RA2 | Yuri |
| --- | --- | --- | --- |
| 网页 | 网页 | 40 / 41 | 42 / 41 |
| 下载 | 网页 | 40 / 40 | 41 / 41 |
| 网页 | 下载 | 42 / 41 | 41 / 42 |
| 下载 | 下载 | 42 / 41 | 41 / 41 |

八组均通过。本轮仅验证短局与主动退出。尚需验证自然胜负结算、跨设备与独立
浏览器存储环境。未覆盖无本地服务、弱网或 MO 对战。未连接 Cloudflare。
