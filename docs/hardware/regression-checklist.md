# Micromouse Regression Checklist / 电脑鼠硬件回归清单

## 测试环境与前置条件 / Test Environment and Prerequisites
- 确保使用的固件版本与 `USER/FreeRTOS.uvprojx` 中的目标 `FreeRTOS` 构建一致，并记录编译日期。
- 连接的调试/串口工具配置为 115200/8N1，同时准备好电源、迷宫地图、墙体记录板（或电子笔记）。
- 载入目标板上的最新校准参数（如 4 路 IR、编码器、PWM）并确认有可用的备份。
- 前置条件：目标电源、电缆和 Debug 接口已连接，且没有其他模式正在运行。

## 上电检查 / Boot Checks
- 前置条件：板子已连接电源，但尚未通电。短按复位确认复位电路的反应可追溯。
- 步骤：
  - 施加电源，查看 LED、电源指示灯、电源轨电压是否在指定范围（3.3V、5V）内。
  - 观察串口输出是否出现预期的启动 banner 和 `main.c` 中的系统初始化日志。
  - 试验 `usart3_init` 输出，确认 `Transfer` 线是否正常发送文本。
- 期望结果：
  - 电源稳定且 LED 状态合理；若未达成，记录电源/稳压模块异常。
  - 串口日志快速输出 `System init` 等关键关键字，若无日志，中断栈或时钟配置需追踪。

## 传感器与执行机构基础检查 / Sensor and Actuator Sanity Checks
- 前置条件：板子完成上电检查并处于空闲状态。
- 步骤：
  - 检查前、左、右传感器（IR/US）输出是否在休眠值范围（参照 `TRAIN/sensor_thresholds`）之内。
  - 让 `Mouse_Drive` 模块执行 `mouse_drive_forward()` 与 `mouse_drive_turn90()` 命令，判定 PWM、编码器回传是否平稳。
  - 打开或发送 `wall_dump`，确认 wall dump 数据与实际墙体布置相符。
- 期望结果：
  - 传感器静态值符合参考阈值；若突变，说明光学遮挡或硬件故障。
  - 轮子/编码器在前进/转弯时无异响、无明显抖动，PWM 占比与预期一致。

## 搜索模式验证 / Search-Mode Validation
- 前置条件：地图为空或已经 `mapReset`，传感器已准备完毕。
- 步骤：
  - 启动搜索模式并监控开门（Start Gate）动作，确认机器人进入搜索。
  - 控制几个最小格子的移动，记录 `coordinate` 是否按整格递增或递减。
  - 每到一格，记录 wall dump 并与现场墙体一致。
- 期望结果：
  - 机器人响应 gate 开门并打印 `Searching maze` 等状态，搜素模块未卡死。
  - 走位后坐标精度在误差 1 个格子以内，若偏差超出需检查定时中断与坐标累加逻辑。
  - wall dump 每次更新且与物理墙体一致，若发现错位需检查传感器同步。

## 持久化验证 / Persistence Validation
- 前置条件：已完成至少一个搜索 run 且产生有效地图。
- 步骤：
  - 通过 UI、指令或 `persistMap()` 保存地图数据，确认写入外部存储（如 SPI Flash）。
  - 断电并重启，然后通过 `loadMap()` 恢复。
  - 再次进行 `wall_dump`，对比与保存前的地图字节。
- 期望结果：
  - 保存过程无挂起并返回成功码，断电后地图仍可读。
  - 读取后的地图与原始字节匹配，任何差异需检查 Flash 校验与备份机制。

## 冲刺或复现验证 / Spurt or Replay Validation
- 前置条件：持久化地图可用，且目标 maze 与当前壁配置一致。
- 步骤：
  - 装载地图后，从起点开始 `spurt`（冲刺）或 `replay`。
  - 观察 robot 是否按计划直奔中心、停留，或回到起点。
  - 同时监控 `wall_dump` 与位置日志，确保每个动作有记录。
- 期望结果：
  - 机器人在冲刺中不发生突变、越界或停止；如有，先捕获电流/温度，再分析路径规划。
  - 复现时每一步都有日志，往返路径与地图一致，回到起点表示闭环成功。

## 运行记录模板 / Run Record Template
- Date / 日期：
- Commit SHA / 提交 SHA：
- Maze ID / 迷宫 ID：
- Mode / 模式（DEBUG/SEARCH/SPURT/TRAINED）：
- Result / 结果：
- Abnormal Observations / 异常观察：
- Follow-up Action / 跟进措施：
