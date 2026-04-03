# Micromouse Runtime Flow / 电脑鼠运行时流程

## 运行总览 / Runtime Overview
本文只描述当前 release 路径的运行边界，不覆盖 `USER/main.c` 中其余 debug 入口，也不枚举仓库里的其他中断处理函数。
This note only describes the current release-path runtime boundaries. It does not cover the other debug entrypoints in `USER/main.c` or enumerate other interrupt handlers in the repo.

在这条 release 路径里，运行时分为两条主要执行路径: 一条是 `SysTick_Handler()` 进入的实时路径，另一条是前台主循环路径。
Within this release path, the runtime is split into two main execution paths: a realtime path from `SysTick_Handler()` and a foreground main-loop path.

实时路径只保留必须按固定节拍执行的控制逻辑；前台路径负责低频维护和 release 任务推进。
The realtime path keeps only fixed-cadence control logic; the foreground path handles low-frequency maintenance and release-task progression.

## 启动与主循环路径 / Startup and Main-Loop Path
启动入口在 `USER/main.c` 的 `main()`。对当前 release 路径来说，当 `MOUSE_RESEASE` 使能时，`main()` 进入 `mouse_app_run_release_loop()`；同一个入口函数里仍保留其他非 release 分支。
Startup begins in `main()` in `USER/main.c`. For the current release path, `main()` enters `mouse_app_run_release_loop()` when `MOUSE_RESEASE` is enabled, while the same entry function still keeps other non-release branches.

在 release 主循环中，前台每轮先调用 `mouse_runtime_foreground_tick()`，然后按任务状态机处理业务流程。
In the release loop, each foreground iteration first calls `mouse_runtime_foreground_tick()`, then advances the task-state flow.

`mouse_app_next_task()` 参与 release 状态推进，负责 `WAIT -> START`、`START -> MAZESEARCH`，以及 `MAZESEARCH` 向 `SPURTL` 的交接；当前 release 流程里也仍有直接赋值和提前返回，因此不是所有跳转都只经过这个 helper，`SPURTL` 的完整行为也不由它定义。
`mouse_app_next_task()` participates in release-state progression and handles `WAIT -> START`, `START -> MAZESEARCH`, and the handoff from `MAZESEARCH` toward `SPURTL`; the current release flow still has direct assignments and early returns, so not every transition goes only through this helper, and it does not define the full `SPURTL` behavior.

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
`mouse_app.*`: 负责任务状态机与流程编排，承载 release 主循环行为；其中 `mouse_app_next_task()` 负责 `WAIT -> START`、`START -> MAZESEARCH` 和 `MAZESEARCH` 向 `SPURTL` 的交接，但并不覆盖全部跳转，也不单独定义全部 `SPURTL` 行为。
`mouse_app.*`: owns task-state orchestration and hosts release-loop flow; `mouse_app_next_task()` handles `WAIT -> START`, `START -> MAZESEARCH`, and the handoff from `MAZESEARCH` toward `SPURTL`, but it does not cover every transition or define all `SPURTL` behavior on its own.

`mouse_runtime.*`: 负责执行边界划分，提供 `mouse_runtime_isr_tick()` 与 `mouse_runtime_foreground_tick()` 两个入口，分别对应 realtime 与 foreground。
`mouse_runtime.*`: defines execution boundaries with `mouse_runtime_isr_tick()` and `mouse_runtime_foreground_tick()` for realtime and foreground paths.

`mouse_persist.*`: 负责迷宫地图镜像校验、构建与存取（save/load），不参与实时节拍调度。
`mouse_persist.*`: owns maze image validate/build/save/load, and is outside realtime cadence scheduling.

`mouse_params.*`: 负责运动、传感器、冲刺相关参数常量（`g_motion_params`, `g_sensor_params`, `g_spurt_params`）的集中声明，不承担运行时调度。
`mouse_params.*`: centralizes motion/sensor/spurt parameter constants (`g_motion_params`, `g_sensor_params`, `g_spurt_params`) and does not own runtime scheduling.

## 当前仍耦合的点 / Known Coupling
传感器自动标定仍依赖当前采样节拍（sampling cadence），因此目前仍贴近 realtime 路径，尚未完全从 `mouse_drive_realtime_tick()` 周边解耦。
Sensor auto-calibration still depends on the current sampling cadence, so it remains close to the realtime path and is not fully decoupled from the `mouse_drive_realtime_tick()` vicinity yet.
