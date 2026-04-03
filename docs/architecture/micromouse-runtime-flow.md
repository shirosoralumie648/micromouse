# Micromouse Runtime Flow / 电脑鼠运行时流程

## 运行总览 / Runtime Overview
当前运行时划分为两条执行路径: 一条是 `SysTick_Handler()` 进入的实时路径，另一条是前台主循环路径。
The runtime is split into two execution paths: a realtime path from `SysTick_Handler()` and a foreground main-loop path.

实时路径只保留必须按固定节拍执行的控制逻辑；前台路径负责低频维护和任务状态推进。
The realtime path keeps only fixed-cadence control logic; the foreground path handles low-frequency maintenance and task progression.

## 启动与主循环路径 / Startup and Main-Loop Path
启动入口在 `USER/main.c` 的 `main()`。当 `MOUSE_RESEASE` 使能时，`main()` 进入 `mouse_app_run_release_loop()`。
Startup begins in `main()` in `USER/main.c`. When `MOUSE_RESEASE` is enabled, `main()` enters `mouse_app_run_release_loop()`.

在 release 主循环中，前台每轮先调用 `mouse_runtime_foreground_tick()`，然后按任务状态机处理业务流程。
In the release loop, each foreground iteration first calls `mouse_runtime_foreground_tick()`, then advances the task-state flow.

任务状态推进由 `mouse_app_next_task()` 完成，状态依次围绕 `WAIT`, `START`, `MAZESEARCH`, `SPURTL`。
Task transition logic is handled by `mouse_app_next_task()` with states `WAIT`, `START`, `MAZESEARCH`, and `SPURTL`.

## 中断保留职责 / ISR Keep List
`SysTick_Handler()` 只调用 `mouse_runtime_isr_tick()`，避免在中断里叠加额外维护逻辑。
`SysTick_Handler()` only calls `mouse_runtime_isr_tick()` and avoids extra maintenance work in interrupt context.

`mouse_runtime_isr_tick()` 当前只保留 `mouse_drive_realtime_tick()`，实时电机/编码器/PID 节拍仍在此路径。
`mouse_runtime_isr_tick()` currently keeps only `mouse_drive_realtime_tick()`, so realtime motor/encoder/PID cadence remains on this path.

## 前台维护职责 / Foreground Responsibilities
`mouse_runtime_foreground_tick()` 在前台循环中负责低频维护，而非实时闭环。
`mouse_runtime_foreground_tick()` performs low-frequency maintenance in the foreground loop instead of realtime control.

当前已在前台执行的职责包括 `low_Battrey_Warning(MouseCar_V)` 和 heartbeat GPIO 翻转。
Current foreground responsibilities include `low_Battrey_Warning(MouseCar_V)` and heartbeat GPIO toggling.

## 模块边界 / Module Boundaries
`mouse_app.*`: 负责任务状态机与流程编排，使用 `mouse_app_next_task()` 在 `WAIT/START/MAZESEARCH/SPURTL` 之间切换，并承载 release 主循环行为。
`mouse_app.*`: owns task-state orchestration, uses `mouse_app_next_task()` for `WAIT/START/MAZESEARCH/SPURTL` transitions, and hosts release-loop flow.

`mouse_runtime.*`: 负责执行边界划分，提供 `mouse_runtime_isr_tick()` 与 `mouse_runtime_foreground_tick()` 两个入口，分别对应 realtime 与 foreground。
`mouse_runtime.*`: defines execution boundaries with `mouse_runtime_isr_tick()` and `mouse_runtime_foreground_tick()` for realtime and foreground paths.

`mouse_persist.*`: 负责迷宫地图镜像校验、构建与存取（save/load），不参与实时节拍调度。
`mouse_persist.*`: owns maze image validate/build/save/load, and is outside realtime cadence scheduling.

`mouse_params.*`: 负责运动、传感器、冲刺相关参数常量（`g_motion_params`, `g_sensor_params`, `g_spurt_params`）的集中声明，不承担运行时调度。
`mouse_params.*`: centralizes motion/sensor/spurt parameter constants (`g_motion_params`, `g_sensor_params`, `g_spurt_params`) and does not own runtime scheduling.

## 当前仍耦合的点 / Known Coupling
传感器自动标定仍依赖当前采样节拍（sampling cadence），因此目前仍贴近 realtime 路径，尚未完全从 `mouse_drive_realtime_tick()` 周边解耦。
Sensor auto-calibration still depends on the current sampling cadence, so it remains close to the realtime path and is not fully decoupled from the `mouse_drive_realtime_tick()` vicinity yet.
