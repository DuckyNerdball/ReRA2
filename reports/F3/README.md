# F3 · 网际大厅

在项目根运行 `NODE_PATH="$(npm root -g)/wrangler/node_modules" node tests/online.mjs`（本机 Node 25.6.0、Wrangler 自带 Miniflare 4.20260205.0）。本机 workerd 回环测试返回 `F3 online rooms OK`，结束时 dispose。未部署、未使用游戏资源或公网。

- 同源 GET `/online/v1/{ra2|yuri}/{build}/list`，build 与地图均用 64 位小写十六进制摘要。目录按游戏和构建分开，仅返回等待房的 session、game、build、map、host、count。WebSocket 同路径尾段改用 create 或 session。首条 JSON 分别发 `{"op":"create","name":"A","map":"…"}` 或 `{"op":"join","name":"B"}`，昵称使用 F0 token，房主固定 0，最多八席。
- 每房一个 Room DO，room 广播含 F0 scope、当前 seat、players、game、build、map。map、ready、start 均需 revision，前两者附同名字段。换图或成员变化重置准备和协商代次。全员准备后房主可发 start，房间从目录撤下。每端每 20 秒发 ping，租约 60 秒。leave 主动退出，房主退出或开局后有人离开即关闭房间信令。连接状态驻内存，实例重启需重新组房，目录用租约清理。
- offer、answer、ice 携带 revision、to、generation、value。仅房主向客端发起新代次，服务器按连接附 session 和发送者 seat。value 为 SDP 字符串或单数据通道候选对象，示例见测试。只做结构检查，不解析完整 SDP。大厅准备和开始仅表示组房状态，实际连接、配置摘要校验及模拟启动仍须在后续接入时经 DataChannel 确认。
- 合成三客户端覆盖两房并发、定向信令、重复代次拒绝、不同游戏和构建隔离、成员准备与换图、拒绝旧准备和提前开局、开始后拒绝加入、退出清表、拒绝 input/batch/digest/chat、同源无 Origin 列表与异源拒绝。未实测租约自然超时、真实浏览器 ICE、TURN 或云端负载。
