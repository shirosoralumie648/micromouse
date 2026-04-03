# Micromouse / 电脑鼠

## 项目简介 / Overview
Micromouse 在 STM32F407 上运行，围绕 DFS 最短路径与迷宫导航算法展开，强调可重复训练、运行模式清晰的机器人控制闭环。Micromouse runs on STM32F407 with a DFS-based maze solving stack, emphasizing repeatable training and an operationally clear robot control loop.

## 当前运行模式 / Modes
- DEBUG：用于传感器读取、动作精度与算法逻辑的步进验证。 / DEBUG: step through sensor reads, motion accuracy, and algorithm logic.
- 训练：在迷宫中自动构建最短路径，并以 Flash 结构存储轨迹。 / Training: build shortest path runs and persist routes in Flash.
- 主程序：读取 persisted 路径并驱动整体行走决策。 / Main Run: replay persisted routes to drive the full run.

## 当前架构摘要 / Architecture Snapshot
核心模块之间分工明确：`USER/main.c` 负责模式切换与调度，`HARDWARE/mouse_app.*` 包含高层策略挂钩，`HARDWARE/mouse_runtime.*` 持续管理实时控制与传感器数据，`HARDWARE/mouse_persist.*` 控制 Flash 路径持久化逻辑，`HARDWARE/mouse_params.*` 提供全局参数表与阈值，所有模块通过统一事件接口协作。 / Core modules are partitioned as follows: `USER/main.c` handles mode dispatch, `HARDWARE/mouse_app.*` contains higher-level strategy hooks, `HARDWARE/mouse_runtime.*` manages real-time control and sensor data, `HARDWARE/mouse_persist.*` handles Flash route persistence, and `HARDWARE/mouse_params.*` supplies global parameters and thresholds; all cooperate through a shared event layer.

## 仓库结构 / Repository Layout
- `USER/`: Keil uVision 项目入口、`main.c` 及模式控制逻辑。 / Keil uVision project entry, `main.c`, and mode orchestration.
- `HARDWARE/`: 运动、传感、Flash、OLED、训练子系统以及 `mouse_*` 组件。 / Motion, sensor, Flash, OLED, training subsystems, and `mouse_*` components.
- `SYSTEM/`: MCU 服务（`sys`, `delay`, `usart` 等）。 / MCU services (`sys`, `delay`, `usart`, etc.).
- `CORE/`, `FWLIB/`: CMSIS 和 STM32F4 StdPeriph 供应商代码，仅做芯片/工具链更新。 / CMSIS and STM32F4 StdPeriph vendor sources, touch only for chip/toolchain updates.
- `docs/`: 架构、硬件检验、调试指南等静态文档。 / Static docs like architecture, hardware checklists, debugging guides.

## 构建与验证 / Build and Verification
1. `UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS` 生成 OBJ/Template.axf 与 hex。 / Build updates `OBJ/Template.axf` and `.hex`.
2. `keilkilll.bat` 清除 Keil 产物，确保干净重建。 / Use `keilkilll.bat` for clean rebuilds.
3. 跑板面测试覆盖 DEBUG/训练/主程序模式，记录传感阈值与串口输出。 / Validate on hardware across DEBUG/training/main modes with sensor thresholds and serial logs recorded.

## 文档导航 / Documentation Index
- [微鼠运行架构流程](docs/architecture/micromouse-runtime-flow.md) / Runtime architecture flow summary.
- [硬件回归检查表](docs/hardware/regression-checklist.md) / Hardware regression checklist for board-level verification.

## 项目演进摘要 / Project Evolution Summary
该仓库以“训练-持久化-主程序”闭环驱动，持续向可重复的轴控与传感配置收敛。秉承“设备闭环、文档先行”的理念，重点保持目录清晰、文档可追踪。 / The repo stays on a training-persistence-main loop, converging toward repeatable motion and sensor configurations, while preserving clear layouts and traceable docs.
