# Micromouse Regression Checklist / 电脑鼠硬件回归清单

## 测试环境与前置条件 / Test Environment and Prerequisites
- 使用与本次验证记录一致的固件版本，并在记录中写明提交 SHA；不要把本文档当作“已跑过”的证明。
- 串口观察端接到当前发布路径使用的 `USART3`，波特率按 `usart3_init(9600)` 配置为 `9600`。
- 准备稳定电源、目标迷宫、起跑门触发条件、记录纸或串口日志保存方式。
- 如需判读 IR 偏差，先记下当前固件中的 `g_sensor_params`。仓库默认值在 [mouse_params.c](/home/shirosora/micromouse/HARDWARE/mouse_params.c) 中为左直行阈值 `131`、右直行阈值 `126`、左远距 `475`、右远距 `345`。
- 建议本次验证至少保留以下串口标记的原始日志：`TASK=`、`SENSORS IR=`、`MAP_SAVE`、`MAP_LOAD`、`MAP_DUMP LEN=`、`SPURT_START`。

## 上电检查 / Boot Checks
- 前置条件：已连接电源和串口，车体先放在安全位置或支架上，避免上电后意外触地滑行。
- 步骤：
  - 上电或按复位，确认系统进入当前发布循环的空闲态，而不是直接进入搜索或冲刺。
  - 检查串口在 `9600` 下是否能稳定接收可读文本；本仓库当前流程不要求上电后出现固定 banner。
  - 在未触发起跑按钮和门信号之前，观察是否出现意外的 `MAP_SAVE`、`MAP_LOAD`、`SPURT_START` 或持续电机动作。
- 期望结果：
  - 上电后板子保持可控空闲态，电机不应自行长时间输出。
  - 串口链路正常，后续调试标记可读；如果乱码，先排查波特率、接线和地线。
  - 未经人工触发前，不应提前进入保存、加载或冲刺路径。

## 传感器与执行机构基础检查 / Sensor and Actuator Sanity Checks
- 前置条件：已完成上电检查，系统停在等待态，操作者可安全接近 IR 传感器和车轮。
- 步骤：
  - 若当前构建或当前操作路径能直接输出 `SENSORS IR=...`，先记录无遮挡时的 4 路 IR，再用手或挡板分别靠近左右和前向感测区域，确认 4 个通道各自会变化。这类直接 IR 可视性才可用于完整的 4 通道确认。
  - 如果本次构建没有 `SENSORS IR=` 或等价的直接 IR 可视输出，则只做部分前向检查：在现有前门触发条件附近重复靠近或移开前方墙面，确认前向门相关反应稳定、可重复；同时在运行记录中注明“side-channel validation not directly observed in this run”。
  - 仅在存在直接 IR 可视输出时，再将左右 IR 变化趋势与本次固件的 `g_sensor_params.ir_go_straight_limit_l`、`g_sensor_params.ir_go_straight_limit_r` 对照，确认没有明显常高、常低或左右失衡。
  - 执行机构只通过当前板上已有入口做安全确认，不依赖未公开的单步指令；如需带电观察，先架空车轮，再触发一次正式起跑流程，确认左右轮启动、停止和回零没有异常声响或单侧拖滞。
- 期望结果：
  - 若存在 `SENSORS IR=` 或等价直接输出，则 4 路 IR 对遮挡和移开应有可重复响应，且没有一路完全不变。
  - 若不存在直接 IR 可视输出，则本轮只能确认前向门相关反应，不能把该结果当作左右侧通道已经验证；该限制需要写入运行记录。
  - 仅在直接观测到左右 IR 时，才要求其变化方向与阈值配置相符；若明显偏离，应先记录 `g_sensor_params` 和实际读数再继续。
  - 电机与机械传动在短时动作中无持续抖动、卡滞或单侧不转。

## 搜索模式验证 / Search-Mode Validation
- 前置条件：板子已重新进入等待态，迷宫与起跑门已摆好，本次 run 准备按当前发布路径做正常搜索。
- 步骤：
  - 使用当前等待态的正常搜索入口触发 run：按一次起跑输入，并给出左门或右门信号，让状态从 `MOUSE_TASK_WAIT` 进入起跑流程。
  - 观察串口是否先出现 `TASK=START`，随后在搜索接管后出现 `TASK=MAZESEARCH X=... Y=... DIR=...`。
  - 让车完成当前搜索流程并回家，记录过程中是否出现异常停顿、撞墙、长时间原地修正，及最终是否进入自动保存阶段。
  - 搜索结束后，检查是否出现 `MAP_SAVE START` 和对应的 `MAP_SAVE OK CRC=...`；当前流程会在回家阶段执行保存，正常情况下会看到两次保存起始与结果。
- 期望结果：
  - 正常搜索只能由预期的起跑输入和门信号触发，不应误触发。
  - 任务标记顺序应与当前代码一致，即先 `START` 后 `MAZESEARCH`。
  - 搜索结束后能回到起点区域并完成保存；若出现 `MAP_SAVE FAIL`，本轮不应继续当作合格 run。

## 持久化验证 / Persistence Validation
- 前置条件：已有一份已知迷宫地图，来源可以是刚完成的搜索，也可以是此前确认有效的地图镜像。
- 步骤：
  - 通过当前板上已接线的保存/加载路径验证 `wallsave()` 和 `wallget()`，不要改成未记录的手工指令。
  - 在保存阶段记录 `MAP_SAVE START`、`MAP_SAVE OK CRC=...` 或 `MAP_SAVE FAIL`。
  - 做通用功能性加载检查时，可使用等待态中的 `wallget()` 分支确认地图是否能被读回并继续后续路径；这类等待态分支本身不打印 `MAP_LOAD` 或 `MAP_DUMP` 标记。
  - 如需串口证据化的加载检查，必须走冲刺加载路径；只有该路径会打印 `MAP_LOAD OK CRC=...` 或 `MAP_LOAD FAIL`，并在成功后输出 `mouse_debug_dump_map()` 对应的 `MAP_DUMP LEN=...` 与原始字节流。
  - 如需做断电验证，在保存成功后完整断电再上电，再按上面的两种方式之一做加载检查；如果使用冲刺路径，还要比对 CRC 与 `MAP_DUMP` 内容是否与预期迷宫一致。
- 期望结果：
  - 保存和加载都应给出明确结果标记，且成功时 CRC 合理、可复现。
  - 仅在冲刺加载路径上，`MAP_LOAD OK` 后才应跟随 `MAP_DUMP LEN=` 与地图字节流，便于和已知迷宫或前一次 dump 对比。
  - 等待态的 `wallget()` 功能性检查可以证明读回是否成功，但不能要求出现 `MAP_LOAD` 或 `MAP_DUMP` 串口标记。
  - 若加载失败，当前流程会回到 `WAIT` 或停留在等待路径；该情况必须记录，不能记为通过。如需继续验证，应在下一轮手动重新开始搜索。

## 冲刺或复现验证 / Spurt or Replay Validation
- 前置条件：已有可加载的地图，操作者确认本仓库当前公开的是 `MOUSE_TASK_SPURTL` 冲刺路径，而不是单独命名的复现接口。
- 步骤：
  - 按当前等待态中的冲刺入口触发：累计 `3` 到 `4` 次起跑输入，同时左门有效，使等待态直接切到 `MOUSE_TASK_SPURTL`。
  - 观察冲刺前的加载流程，确认依次出现 `MAP_LOAD OK CRC=...`、`MAP_DUMP LEN=...`，随后出现 `SPURT_START GOAL=...`、`TASK=SPURTL`，并记录同一轮的 `SENSORS IR=...`。
  - 现场观察车辆是否按已保存地图向目标推进、停车、掉头并尝试返航；如中途退出，记下最后一个串口标记。
- 期望结果：
  - 未成功加载地图前，不应进入有效冲刺。
  - `SPURT_START` 只应在冲刺真正开始时出现一次，目标坐标应与当前中心目标配置一致。
  - 冲刺和返航过程中不应出现明显脱轨、连续撞墙或无标记静默停机。

## 运行记录模板 / Run Record Template
- Date / 日期：
- Commit SHA / 提交 SHA：
- Maze ID / 迷宫 ID：
- Mode / 模式（BOOT / SENSOR / SEARCH / PERSIST / SPURT）：
- Result / 结果：
- Serial Markers Seen / 观察到的串口标记：
- CRC or Map Dump Reference / CRC 或地图转储记录：
- Abnormal Observations / 异常观察：
- Follow-up Action / 跟进措施：
