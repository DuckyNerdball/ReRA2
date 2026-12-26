# E3 的 No Rush 超级武器调度实验

`web/omega-superweapons.mjs` 是独立编写的事件调度器。真实规则读取自用户
3.3.6 补丁的 `INI/Map Code/No Rush.ini`。测试按参数顺序叠加目录，后者优先，
只读配置文件。未复制游戏素材或执行原生扩展。

```sh
node tests/omega-superweapons.mjs
node tests/omega-superweapons.mjs ~/Downloads/MentalOmega330Mod ~/Downloads/MentalOmega336Patch
```

## 调用与恢复

- `omegaSuperweapons(iniText,{ticksPerMinute,state})` 接受该模式的独立 INI 文本。
  使用 `mo/no-rush/sw/1` 标识接口版本。首次启动省略 state，恢复时传入
  `save()` 的 JSON 往返结果。接口版本、已解析调度规则或时间基准不一致时拒绝恢复。
- `create(owner)` 注册所有者。`step(frame,buildings,manual)` 消费连续整数模拟步、
  当前存活建筑列表和可选命令。建筑字段为 id、owner、type、cell、land，
  命令字段为 owner、weapon、cell、land。land 由调用者查询。回调按所有者编号和
  INI 声明顺序产生 ready、rejected、fire 事件，手动命令优先于同帧自动触发。
  同一所有者多个合格建筑共享次数，自动选编号最小的合格陆地建筑。
- `release(owner)` 释放该玩家的计时和次数。`close()` 结束实例。保存时保留帧号、
  每位玩家的到期帧、就绪标志和已用次数。恢复后从下一步开始，避免重放已发射事件。

## 结果与限制

本地两条命令均通过。在第 1 步提供四种建造厂，四位所有者的两项能力都立即就绪，
手动命令被拒绝，随后向己方建造厂自动触发。CeasefireSpawn 只发射一次。
按每游戏分钟 900 步的实验设定，CeasefireSpecial 从第 1 步起每隔 144 步触发，
共 42 次，最后一次在第 5905 步。第 1 步后保存并恢复，反转建筑输入顺序后逐步
比较至第 6100 步，事件与最终状态一致。合成对照关闭初始就绪和自动触发并允许
手动输入，验证充能、无效地形、手动释放、失去建筑和所有者销毁。

`MentalOmegaMaps.ini` 将该模式标为多人专用。上述时间换算、目标优先级和
手动指令顺序是本实验约定，尚未取得原平台逐步记录。未接入战役、实际地图地形、
单位投送、弹头伤害或游戏存档。当前结果只验证调度层，E3 的原版对照与 E4 仍待完成。
