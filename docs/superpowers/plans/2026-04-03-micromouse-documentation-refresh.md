# Micromouse Documentation Refresh Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Rebuild the micromouse documentation into a bilingual developer-first set of docs, then add focused explanatory comments to the refactored runtime modules without changing firmware behavior.

**Architecture:** Refresh the documentation in place. First replace the historical README log with an entry-page README that explains purpose, modes, layout, and verification. Next expand the runtime and regression docs into practical references, then move legacy milestone notes into a dedicated history page and wire the README to it. Finish by tightening comments only in the small set of modules that the new docs rely on directly.

**Tech Stack:** Markdown, STM32F407 bare-metal C, Keil uVision/ARMCC 5 project files, host-side `gcc` tests for pure C modules, `git`, `rg`, `sed`, and `diff` for local verification.

---

## File Structure

**Existing files to rewrite or expand**
- Modify: `README.md`
  Responsibility after refresh: repository landing page for developers, with overview, modes, layout, verification entrypoints, and a short project-evolution summary.
- Modify: `docs/architecture/micromouse-runtime-flow.md`
  Responsibility after refresh: current runtime execution model, interrupt vs foreground boundaries, and key module interaction notes.
- Modify: `docs/hardware/regression-checklist.md`
  Responsibility after refresh: board-level regression procedure with prerequisites, steps, expected observations, and run-record sections.
- Modify: `HARDWARE/mouse_app.h`
  Responsibility after refresh: exported release-mode state machine types and transition contract, with comments that match the architecture doc.
- Modify: `HARDWARE/mouse_app.c`
  Responsibility after refresh: non-obvious release-loop helpers explained with short comments only where state flow is easy to misread.
- Modify: `HARDWARE/mouse_runtime.h`
  Responsibility after refresh: clearly documented split between ISR-safe work and foreground maintenance.
- Modify: `HARDWARE/mouse_runtime.c`
  Responsibility after refresh: runtime maintenance details documented without changing behavior.
- Modify: `HARDWARE/mouse_params.h`
  Responsibility after refresh: grouped parameter exports explained by function instead of leaving raw numeric groups unexplained.
- Modify: `HARDWARE/mouse_persist.h`
  Responsibility after refresh: persistence image layout and flash save/load contract explained at the interface boundary.
- Modify: `HARDWARE/mouse_persist.c`
  Responsibility after refresh: checksum and validate-before-use behavior clarified with short comments.

**New files to create**
- Create: `docs/history/micromouse-project-history.md`
  Responsibility: preserve cleaned-up `V2.1`, `V3.1`, and `V3.2` milestone history outside the README.

## Phase Order

1. Rewrite `README.md` into the bilingual entry page.
2. Expand the runtime architecture document.
3. Expand the hardware regression checklist.
4. Create the dedicated history document and wire the README to it.
5. Add focused source comments and run the final verification pass.

## Shared Verification Rules

- Structure checks for rewritten Markdown files use `rg -n "^#|^##|^###" <file>`.
- Link and content checks use `rg -n "<pattern>" <file>`.
- Formatting sanity after each task uses `git diff --check -- <file-or-dir>`.
- Final comment pass re-runs the existing host-side pure-C checks:
  - `gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_persist.c HARDWARE/mouse_persist.c -o /tmp/test_mouse_persist && /tmp/test_mouse_persist`
  - `gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_app_state.c HARDWARE/mouse_app.c -o /tmp/test_mouse_app_state && /tmp/test_mouse_app_state`
  - `gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_params.c HARDWARE/mouse_params.c -o /tmp/test_mouse_params && /tmp/test_mouse_params`
- When working on the Keil host, the embedded build gate remains:
  - `UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS`

### Task 1: Rewrite the Repository Entry Page

**Files:**
- Modify: `README.md`

- [ ] **Step 1: Replace the current historical note log with a bilingual developer-first README structure**

```md
# Micromouse / 电脑鼠

## 项目简介 / Overview
这是一个基于 STM32F407 的电脑鼠固件项目，围绕迷宫搜索、路径记录、路径复现与冲刺展开。
This repository contains STM32F407 firmware for maze search, map persistence, and replay or spurt execution on a micromouse platform.

## 当前运行模式 / Modes
- `DEBUG`：用于传感器观测、串口输出、状态确认与问题定位。
- `TRAIN`：用于搜索迷宫、更新墙图并准备后续复现数据。
- `RUN`：基于已保存的数据执行主程序复现或冲刺流程。

## 当前架构摘要 / Architecture Snapshot
- `USER/main.c` 保留入口与模式调用关系。
- `HARDWARE/mouse_app.*` 负责发布态任务切换。
- `HARDWARE/mouse_runtime.*` 划分中断侧与前台维护逻辑。
- `HARDWARE/mouse_persist.*` 负责迷宫图像的保存与加载。
- `HARDWARE/mouse_params.*` 统一集中运动、传感与冲刺参数。

## 仓库结构 / Repository Layout
- `USER/`：Keil 工程、启动文件、中断入口、主流程。
- `HARDWARE/`：与电脑鼠相关的板级和业务模块。
- `SYSTEM/`：通用 MCU 服务，例如延时、串口与系统初始化。
- `docs/architecture/`：运行时结构说明。
- `docs/hardware/`：硬件回归检查单。

## 构建与验证 / Build and Verification
- Keil 构建：`UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS`
- 关键纯逻辑模块可通过 `tests/host/` 下的 `gcc` 检查进行快速回归。
- 真实行为仍需在硬件上分别验证 `DEBUG`、搜索和复现流程。

## 文档导航 / Documentation Index
- [运行时架构 / Runtime Flow](docs/architecture/micromouse-runtime-flow.md)
- [硬件回归清单 / Regression Checklist](docs/hardware/regression-checklist.md)

## 项目演进摘要 / Project Evolution Summary
项目早期经历了链表版路径存储、动态数组版路径存储，以及最近一次围绕运行时职责边界的整理。
Detailed milestone history is kept in a dedicated document to keep this README focused on current development.
```

- [ ] **Step 2: Verify that the new README headings exist and the raw timestamp log is gone**

Run:
```bash
grep -Ec "^## " README.md
```

Expected:
```text
7
```

Run:
```bash
grep -Ec "2022-09-24 19:36|2022-10-28 15:54" README.md
```

Expected:
```text
0
```

- [ ] **Step 3: Check diff formatting and commit the README rewrite**

Run:
```bash
git diff --check -- README.md
```

Expected:
```text
no output
```

Commit:
```bash
git add README.md
git commit -m "docs: rewrite project README"
```

### Task 2: Expand the Runtime Architecture Document

**Files:**
- Modify: `docs/architecture/micromouse-runtime-flow.md`
- Reference: `HARDWARE/mouse_runtime.h`
- Reference: `HARDWARE/mouse_runtime.c`
- Reference: `HARDWARE/mouse_app.h`
- Reference: `HARDWARE/mouse_persist.h`

- [ ] **Step 1: Replace the brief runtime note with a document that explains execution boundaries and module ownership**

```md
# Micromouse Runtime Flow / 电脑鼠运行时流程

## 运行总览 / Runtime Overview
当前固件将职责分成三层：入口层、实时控制层、前台维护层。
The current firmware separates startup and mode entrypoints from realtime control and slower foreground maintenance.

## 启动与主循环路径 / Startup and Main-Loop Path
1. `USER/main.c` 完成基础初始化并进入主流程。
2. 发布态任务切换由 `mouse_app_next_task()` 管理，状态包括 `WAIT`、`START`、`MAZESEARCH`、`SPURTL`。
3. 需要实时响应的运动控制通过 `mouse_runtime_isr_tick()` 保持在中断路径内。
4. 电量告警和心跳灯切换放在 `mouse_runtime_foreground_tick()` 中，避免继续塞在实时路径中。

## 中断保留职责 / ISR Keep List
- 编码器采样与已有实时控制节拍保持不变。
- `mouse_drive_realtime_tick()` 仍负责实时运动与当前仍依赖采样节拍的传感逻辑。
- 不在 ISR 内做地图打印、保存结果串口输出或 GPIO 心跳维护。

## 前台维护职责 / Foreground Responsibilities
- 调用 `low_Battrey_Warning(MouseCar_V)`。
- 维护发布循环中的 GPIO 心跳。
- 为保存、读取、调试打印等非实时操作保留空间。

## 模块边界 / Module Boundaries
- `mouse_app.*`：状态流转与发布态流程编排。
- `mouse_runtime.*`：中断侧与前台侧职责切分。
- `mouse_persist.*`：带版本和校验的地图镜像存取。
- `mouse_params.*`：运动、传感与冲刺参数分组。

## 当前仍耦合的点 / Known Coupling
- 传感器自动校准仍依赖当前采样节拍，因此仍留在实时路径附近。
- 发布态内部仍有部分旧流程式逻辑，但接口边界已经独立出来，后续可继续收缩。
```

- [ ] **Step 2: Verify that the document names the key runtime entrypoints and module boundaries**

Run:
```bash
grep -q "mouse_runtime_isr_tick" docs/architecture/micromouse-runtime-flow.md && grep -q "mouse_runtime_foreground_tick" docs/architecture/micromouse-runtime-flow.md && grep -q "mouse_app_next_task" docs/architecture/micromouse-runtime-flow.md && grep -q "mouse_persist" docs/architecture/micromouse-runtime-flow.md && echo "runtime symbols present"
```

Expected:
```text
runtime symbols present
```

Run:
```bash
git diff --check -- docs/architecture/micromouse-runtime-flow.md
```

Expected:
```text
no output
```

- [ ] **Step 3: Commit the runtime-flow document refresh**

Commit:
```bash
git add docs/architecture/micromouse-runtime-flow.md
git commit -m "docs: expand runtime flow guide"
```

### Task 3: Turn the Regression Note into an Executable Checklist

**Files:**
- Modify: `docs/hardware/regression-checklist.md`

- [ ] **Step 1: Expand the checklist into a repeatable hardware validation document**

```md
# Micromouse Regression Checklist / 电脑鼠硬件回归清单

## 测试环境与前置条件 / Test Environment and Prerequisites
- 固件来源：记录分支、提交号、构建时间。
- 板卡状态：记录电池电压、迷宫尺寸、是否连接串口。
- 验证模式：注明本次覆盖 `DEBUG`、搜索、保存读取或冲刺中的哪些部分。

## 上电检查 / Boot Checks
前置条件：
- 断电后重新上电，电机悬空或处于安全位置。
步骤：
1. 上电并观察 10 秒。
2. 检查 LED 或心跳输出是否稳定。
3. 确认没有异常复位和异常串口刷屏。
期望结果：
- 系统稳定空转，无明显异常发热或抖动。

## 传感器与执行机构基础检查 / Sensor and Actuator Sanity Checks
前置条件：
- 允许读取传感器原始值，IR 发射可控。
步骤：
1. 打开 IR，记录左右与前向通道变化。
2. 观察起跑门判定输入是否能区分左右条件。
3. 检查电机与风扇控制输出是否可控。
期望结果：
- 传感器值对障碍变化有响应，执行器输出与控制命令一致。

## 搜索模式验证 / Search-Mode Validation
步骤：
1. 让小车从起点进入搜索。
2. 每前进一格，确认坐标更新和墙图更新一致。
3. 到达中心并返回后，记录终点状态。
期望结果：
- 搜索路径连续，墙图数据可解释，返回流程不丢状态。

## 持久化验证 / Persistence Validation
步骤：
1. 触发地图保存。
2. 断电重启。
3. 触发地图读取。
4. 通过串口或调试输出比对加载后的地图摘要。
期望结果：
- 保存后可读取，读取结果与保存前一致。

## 冲刺或复现验证 / Spurt or Replay Validation
步骤：
1. 以保存地图作为输入进入复现或冲刺流程。
2. 记录到达中心和返回起点表现。
3. 如失败，记录失败格点、方向、传感器现象。
期望结果：
- 能基于已保存数据完成稳定复现，且行为与预期路径一致。

## 运行记录模板 / Run Record Template
- 日期：
- 提交号：
- 迷宫编号：
- 验证模式：
- 结果：
- 异常现象：
- 后续动作：
```

- [ ] **Step 2: Verify that the checklist now contains prerequisites, steps, expected results, and a run-record template**

Run:
```bash
grep -q "前置条件：" docs/hardware/regression-checklist.md && grep -q "步骤：" docs/hardware/regression-checklist.md && grep -q "期望结果：" docs/hardware/regression-checklist.md && grep -q "运行记录模板" docs/hardware/regression-checklist.md && echo "regression template complete"
```

Expected:
```text
regression template complete
```

Run:
```bash
git diff --check -- docs/hardware/regression-checklist.md
```

Expected:
```text
no output
```

- [ ] **Step 3: Commit the expanded regression checklist**

Commit:
```bash
git add docs/hardware/regression-checklist.md
git commit -m "docs: expand hardware regression checklist"
```

### Task 4: Preserve Project History in a Dedicated Document

**Files:**
- Create: `docs/history/micromouse-project-history.md`
- Modify: `README.md`

- [ ] **Step 1: Create the history document and rewrite the milestone notes into cleaned bilingual narrative form**

```md
# Micromouse Project History / 电脑鼠项目演进

## 时间线概览 / Timeline Summary
- `2022-09-24 V2.1`：完成链表初始化、DFS 路径检索和初步动作配置。
- `2022-09-24 V3.1`：补齐传感器驱动、OLED、主函数框架、Flash 存储与遍历。
- `2022-10-28 V3.2`：将路线存储从链表切换到动态数组。
- `2026-04-02`：完成一轮运行时架构整理，抽离地图、持久化、参数与运行时边界模块。

## V2.1 阶段 / Phase V2.1
关键完成项：
- 链表初始化与插入。
- DFS 路径检索函数。
- 与路径检索逻辑配套的动作函数配置。
当时遗留问题：
- 测距传感器底层驱动尚未完成。
- OLED 显示、主程序框架、Flash 存储与链表遍历仍待接入。

## V3.1 阶段 / Phase V3.1
关键完成项：
- 补齐传感器驱动、OLED、主函数框架、Flash 存储与遍历。
- 将搜索、显示和存储流程连成完整主流程。
当时遗留问题：
- Flash 中结构体或链表存取仍不稳定。
- 需要继续核对 `sizeof(p->data)` 与读写字数关系。

## V3.2 阶段 / Phase V3.2
关键完成项：
- 将路线存储改为动态数组，减少链表方案的复杂度与内存管理问题。
当时遗留问题：
- 存储结构仍需调试。
- 传感器读数与动作函数仍需进一步整定。

## 与当前架构整理的关系 / Relation to the Current Refactor
最近一次架构整理没有改变项目目标，而是把旧实现中已经存在的职责边界显式化：
- 地图处理被收敛到 `maze_map.*`。
- 存储流程被收敛到 `mouse_persist.*`。
- 运行时前后台职责被收敛到 `mouse_runtime.*`。
- 发布态任务切换被收敛到 `mouse_app.*`。
```

- [ ] **Step 2: Update the README history section and document index to link to the new history page**

```md
## 文档导航 / Documentation Index
- [运行时架构 / Runtime Flow](docs/architecture/micromouse-runtime-flow.md)
- [硬件回归清单 / Regression Checklist](docs/hardware/regression-checklist.md)
- [项目演进 / Project History](docs/history/micromouse-project-history.md)

## 项目演进摘要 / Project Evolution Summary
项目早期经历了链表路径存储、动态数组路径存储，以及最近一次围绕运行时职责边界的模块化整理。
For the cleaned milestone history and the relation between old versions and the current architecture, see [Project History](docs/history/micromouse-project-history.md).
```

- [ ] **Step 3: Verify that the new history file exists and the README links to it**

Run:
```bash
test -f docs/history/micromouse-project-history.md && echo "history doc exists"
```

Expected:
```text
history doc exists
```

Run:
```bash
grep -Ec "docs/history/micromouse-project-history.md" README.md
```

Expected:
```text
2
```

Run:
```bash
git diff --check -- README.md docs/history/micromouse-project-history.md
```

Expected:
```text
no output
```

- [ ] **Step 4: Commit the history split**

Commit:
```bash
git add README.md docs/history/micromouse-project-history.md
git commit -m "docs: add project history page"
```

### Task 5: Add Focused Source Comments and Run the Final Verification Pass

**Files:**
- Modify: `HARDWARE/mouse_app.h`
- Modify: `HARDWARE/mouse_app.c`
- Modify: `HARDWARE/mouse_runtime.h`
- Modify: `HARDWARE/mouse_runtime.c`
- Modify: `HARDWARE/mouse_params.h`
- Modify: `HARDWARE/mouse_persist.h`
- Modify: `HARDWARE/mouse_persist.c`
- Test: `tests/host/test_mouse_app_state.c`
- Test: `tests/host/test_mouse_persist.c`
- Test: `tests/host/test_mouse_params.c`

- [ ] **Step 1: Add interface comments for the state-machine and runtime boundary modules**

```c
/* HARDWARE/mouse_app.h */
/*
 * MouseTask names the coarse release-mode phases that the foreground control
 * flow can move through. The transition helper is pure logic so it can be
 * characterized off-board.
 */
typedef enum
{
    MOUSE_TASK_WAIT = 0,
    MOUSE_TASK_START,
    MOUSE_TASK_MAZESEARCH,
    MOUSE_TASK_SPURTL
} MouseTask;

/*
 * Compute the next release-mode task from debounced inputs and current state
 * without touching hardware side effects.
 */
MouseTask mouse_app_next_task(MouseTask current, const MouseAppInputs *in);

/* HARDWARE/mouse_runtime.h */
/*
 * Run the timing-sensitive control work that must stay on the realtime path.
 */
void mouse_runtime_isr_tick(void);

/*
 * Run slower maintenance that was intentionally moved out of the ISR path.
 */
void mouse_runtime_foreground_tick(void);
```

- [ ] **Step 2: Add small explanatory comments to parameter and persistence interfaces without changing behavior**

```c
/* HARDWARE/mouse_params.h */
/*
 * MotionParams groups the calibration constants shared by block moves and
 * heading correction.
 */
typedef struct
{
    uint16_t one_block;
    float gyro_system_param;
} MotionParams;

/* HARDWARE/mouse_persist.h */
/*
 * MazePersistImage is the on-flash save image. Validation requires matching
 * magic, version, maze size, and a CRC over the map payload.
 */
typedef struct
{
    uint32_t magic;
    uint16_t version;
    uint16_t maze_size;
    uint32_t payload_crc;
    uint8_t map[MAZETYPE][MAZETYPE];
} MazePersistImage;

/* HARDWARE/mouse_persist.c */
/*
 * Save, read back, and validate the flash image before reporting success so
 * release mode never treats a partial write as a usable maze.
 */
bool mouse_persist_save_map(const uint8_t map[MAZETYPE][MAZETYPE])
{
    if (map == NULL)
    {
        return false;
    }
}
```

- [ ] **Step 3: Run the existing host-side tests, run diff checks, and perform the optional Keil build gate when available**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_persist.c HARDWARE/mouse_persist.c -o /tmp/test_mouse_persist && /tmp/test_mouse_persist
```

Expected:
```text
process exits with status 0
```

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_app_state.c HARDWARE/mouse_app.c -o /tmp/test_mouse_app_state && /tmp/test_mouse_app_state
```

Expected:
```text
process exits with status 0
```

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_params.c HARDWARE/mouse_params.c -o /tmp/test_mouse_params && /tmp/test_mouse_params
```

Expected:
```text
process exits with status 0
```

Run:
```bash
git diff --check -- HARDWARE/mouse_app.h HARDWARE/mouse_app.c HARDWARE/mouse_runtime.h HARDWARE/mouse_runtime.c HARDWARE/mouse_params.h HARDWARE/mouse_persist.h HARDWARE/mouse_persist.c
```

Expected:
```text
no output
```

Run when Keil is available:
```bash
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

Expected:
```text
0 Error(s), 0 Warning(s)
```

- [ ] **Step 4: Commit the comment pass and final verification result**

Commit:
```bash
git add HARDWARE/mouse_app.h HARDWARE/mouse_app.c HARDWARE/mouse_runtime.h HARDWARE/mouse_runtime.c HARDWARE/mouse_params.h HARDWARE/mouse_persist.h HARDWARE/mouse_persist.c
git commit -m "docs: clarify runtime module comments"
```
