# Micromouse Architecture Stabilization Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Reduce coupling in the micromouse control stack while preserving current maze-search and spurt behavior on hardware.

**Architecture:** Refactor in place. First extract pure maze-map and persistence logic behind small interfaces that can be validated off-board. Next isolate release-mode state transitions from the current `main.c` monolith. Finally centralize tuning parameters and move non-realtime work out of the interrupt hot path so behavior is easier to reason about and retune.

**Tech Stack:** STM32F407 bare-metal C, Keil uVision/ARMCC 5, STM32 StdPeriph, on-chip Flash, USART debug output, optional host-side `gcc` harness for pure C logic.

---

## File Structure

**Existing files to keep and slim down**
- Modify: `USER/main.c`
  Responsibility after refactor: target entrypoints and hardware init only.
- Modify: `HARDWARE/Mouse_Drive.c`
  Responsibility after refactor: motor control, sensor sampling, realtime motion control, low-level motion primitives.
- Modify: `HARDWARE/main.h`
  Responsibility after refactor: top-level includes and shared type imports only.
- Modify: `HARDWARE/Mouse_Customer.h`
  Responsibility after refactor: compatibility wrapper that includes centralized parameter definitions.
- Modify: `HARDWARE/Mouse_Config.h`
  Responsibility after refactor: maze-size and compile-time search constants only.

**New files to create**
- Create: `HARDWARE/maze_map.h`
  Responsibility: maze map types, wall-bit helpers, goal sealing API, neighbor synchronization API.
- Create: `HARDWARE/maze_map.c`
  Responsibility: implementation of pure maze map update/reset/seal helpers.
- Create: `HARDWARE/mouse_persist.h`
  Responsibility: typed Flash persistence interface and image validation API.
- Create: `HARDWARE/mouse_persist.c`
  Responsibility: save/load maze map with header, version, and checksum.
- Create: `HARDWARE/mouse_app.h`
  Responsibility: release-mode state enum, state transition API, app tick API.
- Create: `HARDWARE/mouse_app.c`
  Responsibility: state-machine orchestration currently buried in `main_a()`.
- Create: `HARDWARE/mouse_params.h`
  Responsibility: grouped tuning structs and external parameter declarations.
- Create: `HARDWARE/mouse_params.c`
  Responsibility: parameter defaults and compatibility shims.
- Create: `HARDWARE/mouse_runtime.h`
  Responsibility: split ISR-safe tick from foreground maintenance tick.
- Create: `HARDWARE/mouse_runtime.c`
  Responsibility: non-realtime maintenance moved out of `SysTick_Handler`.
- Create: `HARDWARE/mouse_debug.h`
  Responsibility: serial/OLED debug helpers and regression dump APIs.
- Create: `HARDWARE/mouse_debug.c`
  Responsibility: map dump, sensor dump, state dump utilities.
- Create: `tests/host/test_maze_map.c`
  Responsibility: assert-based characterization tests for pure maze-map logic.
- Create: `tests/host/test_mouse_persist.c`
  Responsibility: assert-based tests for image validation and checksum logic.
- Create: `tests/host/test_mouse_app_state.c`
  Responsibility: assert-based tests for pure release-mode state transitions.
- Create: `tests/host/test_mouse_params.c`
  Responsibility: assert-based tests for grouped default parameter values.
- Create: `docs/architecture/micromouse-runtime-flow.md`
  Responsibility: current runtime flow and post-refactor module boundary note.
- Create: `docs/hardware/regression-checklist.md`
  Responsibility: exact on-car verification procedure after each refactor phase.

## Phase Order

1. Extract and verify pure maze-map logic.
2. Wrap Flash persistence with typed images and validation.
3. Isolate release-mode state transitions from `main.c`.
4. Centralize tuning parameters without changing current defaults.
5. Split realtime ISR work from foreground maintenance.
6. Add repeatable debug output and hardware regression checklist.

## Shared Verification Rules

- Host-side pure logic tasks must compile with:
  `gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/<test>.c HARDWARE/<module>.c -o /tmp/<binary> && /tmp/<binary>`
- Firmware build gate for every embedded task:
  `UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS`
- Manual hardware regression after every firmware-affecting task:
  1. Power-on idle is stable for 10 seconds.
  2. Start gating still distinguishes left/right/front obstacle conditions.
  3. Maze search still advances one cell at a time and updates wall data.
  4. Save/load cycle preserves a dumped wall map.
  5. Goal reach, return-to-start, and first spurt still execute.

### Task 1: Extract Pure Maze Map Logic

**Files:**
- Create: `HARDWARE/maze_map.h`
- Create: `HARDWARE/maze_map.c`
- Create: `tests/host/test_maze_map.c`
- Modify: `HARDWARE/Mouse_Drive.c`
- Modify: `USER/main.c`
- Test: `tests/host/test_maze_map.c`

- [ ] **Step 1: Write host-side characterization tests for map reset, neighbor sync, and goal sealing**

```c
#include <assert.h>
#include "maze_map.h"

static void test_reset_initializes_borders(void)
{
    MazeMaps maps;
    maze_maps_reset(&maps, 16);
    assert(maps.flood[0][0] == 0x11);
    assert(maps.flood[15][0] == 0x19);
    assert(maps.flood[0][15] == 0x16);
    assert(maps.flood[15][15] == 0x1c);
}

static void test_apply_updates_neighbor_bits(void)
{
    MazeMaps maps;
    maze_maps_reset(&maps, 16);
    maze_maps_apply_cell(&maps, 4, 4, 0x1a);
    assert(maps.search[4][4] == 0x1a);
    assert((maps.search[5][4] & 0x08) != 0);
}

static void test_goal_seal_marks_center_exit_shape(void)
{
    MazeMaps maps;
    maze_maps_reset(&maps, 16);
    maze_maps_seal_goal(&maps, 7, 7, UP);
    assert(maps.flood[7][8] == 0x16);
    assert(maps.flood[8][7] == 0x19);
    assert(maps.flood[8][8] == 0x1c);
}

int main(void)
{
    test_reset_initializes_borders();
    test_apply_updates_neighbor_bits();
    test_goal_seal_marks_center_exit_shape();
    return 0;
}
```

- [ ] **Step 2: Run the host test and confirm it fails because the new module does not exist yet**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_maze_map.c HARDWARE/maze_map.c -o /tmp/test_maze_map
```

Expected:
```text
fatal error: maze_map.h: No such file or directory
```

- [ ] **Step 3: Implement the maze map module with explicit map roles and helper APIs**

```c
/* HARDWARE/maze_map.h */
typedef struct {
    uint8_t search[MAZETYPE][MAZETYPE];
    uint8_t observed[MAZETYPE][MAZETYPE];
    uint8_t flood[MAZETYPE][MAZETYPE];
} MazeMaps;

void maze_maps_reset(MazeMaps *maps, uint8_t maze_size);
void maze_maps_apply_cell(MazeMaps *maps, int8_t x, int8_t y, uint8_t cell_bits);
void maze_maps_seal_goal(MazeMaps *maps, int8_t x, int8_t y, uint8_t mouse_dir);
```

```c
/* HARDWARE/maze_map.c */
void maze_maps_reset(MazeMaps *maps, uint8_t maze_size)
{
    memset(maps->search, 0x10, sizeof(maps->search));
    memset(maps->observed, 0x00, sizeof(maps->observed));
    memset(maps->flood, 0x1f, sizeof(maps->flood));
    /* Reproduce current border initialization from floodwall(). */
}

void maze_maps_apply_cell(MazeMaps *maps, int8_t x, int8_t y, uint8_t cell_bits)
{
    maps->observed[x][y] = cell_bits;
    maps->search[x][y] = cell_bits;
    maps->flood[x][y] = cell_bits;
    /* Sync reciprocal walls to neighbors using named masks. */
}
```

- [ ] **Step 4: Replace direct wall-bit writes in the current code with calls into `maze_map.c`**

Apply these substitutions:
- Replace `floodwall()` body in [USER/main.c](/home/shirosora/micromouse/USER/main.c) with `maze_maps_reset(...)`.
- Replace the body of `goalwall()` in [USER/main.c](/home/shirosora/micromouse/USER/main.c) with `maze_maps_seal_goal(...)`.
- Replace `__wallCheck()` write-back logic in [HARDWARE/Mouse_Drive.c](/home/shirosora/micromouse/HARDWARE/Mouse_Drive.c) with `maze_maps_apply_cell(...)`.

Verification build:
```bash
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

Expected:
```text
0 Error(s), 0 Warning(s)
```

- [ ] **Step 5: Run host test, run one on-car search pass, then commit**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_maze_map.c HARDWARE/maze_map.c -o /tmp/test_maze_map && /tmp/test_maze_map
```

Expected:
```text
process exits with status 0
```

Manual hardware check:
- Search one short maze.
- Dump the wall map over USART.
- Confirm the center seal still matches the previous behavior.

Commit:
```bash
git add HARDWARE/maze_map.h HARDWARE/maze_map.c HARDWARE/Mouse_Drive.c USER/main.c tests/host/test_maze_map.c
git commit -m "refactor: extract maze map helpers"
```

### Task 2: Wrap Flash Persistence in a Typed Interface

**Files:**
- Create: `HARDWARE/mouse_persist.h`
- Create: `HARDWARE/mouse_persist.c`
- Create: `tests/host/test_mouse_persist.c`
- Modify: `USER/main.c`
- Modify: `HARDWARE/main.h`
- Test: `tests/host/test_mouse_persist.c`

- [ ] **Step 1: Write host-side tests for persistence image validation**

```c
#include <assert.h>
#include <string.h>
#include "mouse_persist.h"

static void test_rejects_bad_magic(void)
{
    MazePersistImage image;
    memset(&image, 0, sizeof(image));
    image.magic = 0;
    assert(mouse_persist_validate_image(&image) == false);
}

static void test_accepts_valid_image(void)
{
    MazePersistImage image;
    mouse_persist_build_image(&image, (const uint8_t (*)[MAZETYPE])0);
    assert(mouse_persist_validate_image(&image) == true);
}
```

- [ ] **Step 2: Run the host test and confirm it fails because the module does not exist yet**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_persist.c HARDWARE/mouse_persist.c -o /tmp/test_mouse_persist
```

Expected:
```text
fatal error: mouse_persist.h: No such file or directory
```

- [ ] **Step 3: Implement typed persistence with header and checksum**

```c
/* HARDWARE/mouse_persist.h */
#define MOUSE_PERSIST_MAGIC 0x4D415A45u
#define MOUSE_PERSIST_VERSION 1u

typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t maze_size;
    uint32_t payload_crc;
    uint8_t map[MAZETYPE][MAZETYPE];
} MazePersistImage;

bool mouse_persist_validate_image(const MazePersistImage *image);
void mouse_persist_build_image(MazePersistImage *image, const uint8_t map[MAZETYPE][MAZETYPE]);
bool mouse_persist_save_map(const uint8_t map[MAZETYPE][MAZETYPE]);
bool mouse_persist_load_map(uint8_t map[MAZETYPE][MAZETYPE]);
```

Implementation note:
- Keep all direct `STMFLASH_Read` and `STMFLASH_Write` usage inside `mouse_persist.c`.
- Remove direct raw save/load logic from `main.c`.

- [ ] **Step 4: Replace `wallsave()` and `wallget()` bodies with the new persistence API**

Required replacements in [USER/main.c](/home/shirosora/micromouse/USER/main.c):
- `wallsave()` becomes a thin wrapper around `mouse_persist_save_map(GucMapBlock)`.
- `wallget()` becomes a thin wrapper around `mouse_persist_load_map(GucMapBlock)`.
- `wallget1()` is either deleted or converted into a debug-only alternate load target with the same validator.

Firmware build:
```bash
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

Manual hardware check:
- Save a searched map.
- Reset power.
- Reload the map.
- Dump both versions over USART and compare them byte-for-byte.

- [ ] **Step 5: Run validation test and commit**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_persist.c HARDWARE/mouse_persist.c -o /tmp/test_mouse_persist && /tmp/test_mouse_persist
```

Commit:
```bash
git add HARDWARE/mouse_persist.h HARDWARE/mouse_persist.c USER/main.c HARDWARE/main.h tests/host/test_mouse_persist.c
git commit -m "refactor: wrap maze map persistence"
```

### Task 3: Isolate Release-Mode State Transitions

**Files:**
- Create: `HARDWARE/mouse_app.h`
- Create: `HARDWARE/mouse_app.c`
- Create: `tests/host/test_mouse_app_state.c`
- Modify: `USER/main.c`
- Modify: `HARDWARE/main.h`
- Test: `tests/host/test_mouse_app_state.c`

- [ ] **Step 1: Write host-side tests for pure task-state transitions**

```c
#include <assert.h>
#include "mouse_app.h"

static void test_wait_to_start_transition(void)
{
    MouseAppInputs in = { .start_pressed = true, .left_gate = true };
    assert(mouse_app_next_task(MOUSE_TASK_WAIT, &in) == MOUSE_TASK_START);
}

static void test_search_to_spurt_transition(void)
{
    MouseAppInputs in = { .search_finished = true, .returned_home = true };
    assert(mouse_app_next_task(MOUSE_TASK_MAZESEARCH, &in) == MOUSE_TASK_SPURTL);
}
```

- [ ] **Step 2: Run the host test and confirm it fails because the module does not exist yet**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_app_state.c HARDWARE/mouse_app.c -o /tmp/test_mouse_app_state
```

Expected:
```text
fatal error: mouse_app.h: No such file or directory
```

- [ ] **Step 3: Implement a pure transition API and then layer effectful handlers on top**

```c
typedef enum {
    MOUSE_TASK_WAIT = 0,
    MOUSE_TASK_START,
    MOUSE_TASK_MAZESEARCH,
    MOUSE_TASK_SPURTL
} MouseTask;

typedef struct {
    bool start_pressed;
    bool left_gate;
    bool right_gate;
    bool search_finished;
    bool returned_home;
} MouseAppInputs;

MouseTask mouse_app_next_task(MouseTask current, const MouseAppInputs *in);
void mouse_app_run_release_loop(void);
```

Implementation rule:
- `mouse_app_next_task()` stays pure and host-testable.
- `mouse_app_run_release_loop()` contains the side effects currently embedded in `main_a()`.

- [ ] **Step 4: Move `main_a()` logic into `mouse_app.c` and leave `USER/main.c` as a shallow dispatcher**

Target outcome in [USER/main.c](/home/shirosora/micromouse/USER/main.c):

```c
int main(void)
{
    if (MOUSE_RESEASE) {
        return mouse_app_run_release_loop();
    }
    if (MOUSE_GPRO_DEBUG) {
        return main_gpro();
    }
    if (MOUSE_BLOCK_DEBUG) {
        return main_block();
    }
    if (MPU6050_DEBUG) {
        return main_MPU6050();
    }
    while (1) { }
}
```

Manual hardware check:
- WAIT mode still idles.
- Single start action still enters search.
- Search complete still returns home and arms first spurt.

- [ ] **Step 5: Run host test, build firmware, and commit**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_app_state.c HARDWARE/mouse_app.c -o /tmp/test_mouse_app_state && /tmp/test_mouse_app_state
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

Commit:
```bash
git add HARDWARE/mouse_app.h HARDWARE/mouse_app.c USER/main.c HARDWARE/main.h tests/host/test_mouse_app_state.c
git commit -m "refactor: isolate release state machine"
```

### Task 4: Centralize Tuning Parameters

**Files:**
- Create: `HARDWARE/mouse_params.h`
- Create: `HARDWARE/mouse_params.c`
- Create: `tests/host/test_mouse_params.c`
- Modify: `HARDWARE/Mouse_Customer.h`
- Modify: `HARDWARE/Mouse_Config.h`
- Modify: `HARDWARE/Mouse_Drive.c`
- Test: `tests/host/test_mouse_params.c`

- [ ] **Step 1: Write a small host test that locks down current default values**

```c
#include <assert.h>
#include "mouse_params.h"

int main(void)
{
    assert(g_motion_params.one_block == 42200);
    assert(g_sensor_params.ir_go_straight_limit_l == 131);
    assert(g_sensor_params.ir_go_straight_limit_r == 126);
    assert(g_spurt_params.max_speed == 170);
    return 0;
}
```

- [ ] **Step 2: Run the host test and confirm it fails because the module does not exist yet**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_params.c HARDWARE/mouse_params.c -o /tmp/test_mouse_params
```

Expected:
```text
fatal error: mouse_params.h: No such file or directory
```

- [ ] **Step 3: Implement grouped parameter structs with current values copied exactly**

```c
typedef struct {
    uint16_t one_block;
    float gyro_system_param;
} MotionParams;

typedef struct {
    uint16_t ir_go_straight_limit_l;
    uint16_t ir_go_straight_limit_r;
    uint16_t distance_l_far;
    uint16_t distance_r_far;
} SensorParams;

typedef struct {
    uint16_t max_speed;
    uint16_t min_speed;
    uint16_t speed_level1;
    uint16_t speed_level2;
    uint16_t speed_level3;
} SpurtParams;

extern const MotionParams g_motion_params;
extern const SensorParams g_sensor_params;
extern const SpurtParams g_spurt_params;
```

- [ ] **Step 4: Replace raw macros in control code with grouped params, but keep compatibility aliases during the transition**

Required edits:
- Change high-traffic sites in [HARDWARE/Mouse_Drive.c](/home/shirosora/micromouse/HARDWARE/Mouse_Drive.c) to read from `g_motion_params`, `g_sensor_params`, and `g_spurt_params`.
- Leave compatibility `#define` aliases in [HARDWARE/Mouse_Customer.h](/home/shirosora/micromouse/HARDWARE/Mouse_Customer.h) during this phase so the project still builds.
- Do not change any numeric value in this task.

Firmware build:
```bash
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

- [ ] **Step 5: Run host test, do one straight-run sensor sanity check, and commit**

Run:
```bash
gcc -std=c99 -Wall -Wextra -I./HARDWARE -I./USER tests/host/test_mouse_params.c HARDWARE/mouse_params.c -o /tmp/test_mouse_params && /tmp/test_mouse_params
```

Manual hardware check:
- Straight-run wall following shows the same correction feel as before.
- Turn timing is unchanged.

Commit:
```bash
git add HARDWARE/mouse_params.h HARDWARE/mouse_params.c HARDWARE/Mouse_Customer.h HARDWARE/Mouse_Config.h HARDWARE/Mouse_Drive.c tests/host/test_mouse_params.c
git commit -m "refactor: centralize mouse tuning parameters"
```

### Task 5: Split Realtime ISR Work from Foreground Maintenance

**Files:**
- Create: `HARDWARE/mouse_runtime.h`
- Create: `HARDWARE/mouse_runtime.c`
- Modify: `HARDWARE/Mouse_Drive.c`
- Modify: `USER/main.c`
- Modify: `HARDWARE/main.h`

- [ ] **Step 1: Write down the exact ISR budget and identify non-realtime work to move out**

Document in `docs/architecture/micromouse-runtime-flow.md`:
- Keep in ISR: encoder sample, sensor sample, PID update, pulse accounting.
- Move to foreground: LED heartbeat, low-battery warning call site, auto-calibration state bookkeeping when not strictly time-critical, debug output, mode-management checks.

```md
## ISR Keep List
- __Encoder()
- TIM6_DAC_IRQHandler() sensor scan
- __PIDContr()

## Foreground Move List
- GPIO heartbeat toggle
- low_Battrey_Warning()
- debug/map dump helpers
```

- [ ] **Step 2: Introduce a runtime split API**

```c
/* HARDWARE/mouse_runtime.h */
void mouse_runtime_isr_tick(void);
void mouse_runtime_foreground_tick(void);
```

```c
/* HARDWARE/mouse_runtime.c */
void mouse_runtime_isr_tick(void)
{
    __Encoder();
    TIM6_DAC_IRQHandler();
    mouse_drive_realtime_tick();
}

void mouse_runtime_foreground_tick(void)
{
    low_Battrey_Warning(MouseCar_V);
    mouse_debug_tick();
}
```

- [ ] **Step 3: Rewrite `SysTick_Handler()` to call the ISR-safe wrapper only**

Target outcome in [HARDWARE/Mouse_Drive.c](/home/shirosora/micromouse/HARDWARE/Mouse_Drive.c):

```c
void SysTick_Handler(void)
{
    mouse_runtime_isr_tick();
}
```

Target outcome in the release loop:

```c
while (1) {
    mouse_runtime_foreground_tick();
    mouse_app_step();
}
```

- [ ] **Step 4: Build and run the timing-sensitive hardware regression**

Firmware build:
```bash
UV4.exe -b USER/FreeRTOS.uvprojx -t FreeRTOS
```

Manual hardware check:
- Idle current behavior is unchanged.
- Straight-line motion shows no new oscillation.
- Left/right 90-degree turns still terminate correctly.
- Search mode still updates coordinates one cell at a time.

- [ ] **Step 5: Commit the runtime split**

```bash
git add HARDWARE/mouse_runtime.h HARDWARE/mouse_runtime.c HARDWARE/Mouse_Drive.c USER/main.c HARDWARE/main.h docs/architecture/micromouse-runtime-flow.md
git commit -m "refactor: split realtime and foreground runtime work"
```

### Task 6: Add Debug Telemetry and a Repeatable Regression Checklist

**Files:**
- Create: `HARDWARE/mouse_debug.h`
- Create: `HARDWARE/mouse_debug.c`
- Create: `docs/hardware/regression-checklist.md`
- Modify: `USER/main.c`
- Modify: `HARDWARE/Mouse_Drive.c`

- [ ] **Step 1: Add a formal regression checklist document**

Create `docs/hardware/regression-checklist.md` with this initial structure:

```md
# Micromouse Regression Checklist

## Boot
- Board powers on and idles for 10 seconds
- IR emitters can be enabled and disabled

## Search
- Start gate enters search mode
- Coordinate increments match one-cell movement
- Wall dump updates after each cell

## Persistence
- Save map
- Power cycle
- Load map
- Dump map and compare bytes

## Spurt
- Start from saved map
- Reach center
- Return to start
```

- [ ] **Step 2: Implement serial debug helpers behind a dedicated module**

```c
void mouse_debug_dump_map(const uint8_t map[MAZETYPE][MAZETYPE]);
void mouse_debug_dump_state(uint8_t task, int8_t x, int8_t y, uint8_t dir);
void mouse_debug_dump_sensors(const uint16_t ir[4], float battery_v);
```

Implementation rule:
- Move `SendBlook()`, `Sendmap()`, and similar USART helpers out of `main.c` into `mouse_debug.c`.
- Do not print from inside `SysTick_Handler()`.

- [ ] **Step 3: Add one controlled debug dump point at each phase boundary**

Phase boundaries to instrument:
- WAIT -> START
- START -> MAZESEARCH
- MAZESEARCH complete
- before `wallsave()`
- after `wallget()`
- before `mouseSpurt_C()`

Expected serial lines:

```text
TASK=MAZESEARCH X=3 Y=5 DIR=RIGHT
MAP_SAVE OK CRC=....
SPURT_START GOAL=7,8
```

- [ ] **Step 4: Run full regression once and capture the output**

Manual run:
- Execute one full search.
- Save and reload the map.
- Execute one full spurt.
- Store the serial transcript in your work notes.

Acceptance:
- Every checklist item in `docs/hardware/regression-checklist.md` is marked passed or failed with a date and maze ID.

- [ ] **Step 5: Commit docs and debug helpers**

```bash
git add HARDWARE/mouse_debug.h HARDWARE/mouse_debug.c USER/main.c HARDWARE/Mouse_Drive.c docs/hardware/regression-checklist.md
git commit -m "docs: add micromouse regression checklist"
```

## Rollout Notes

- Stop after Task 2 if you want the lowest-risk, highest-value checkpoint.
- Task 3 is the first structural change that materially improves readability.
- Task 5 is the highest-risk task because it can change realtime timing. Do not combine it with any parameter retuning.
- Do not change search algorithm policy in this plan. Keep current floodfill/goal-seal behavior intact while refactoring.
- Do not retune speeds, turn angles, or sensor thresholds until after Task 5 is stable.

## Self-Review

**Spec coverage**
- Architecture cleanup: covered by Tasks 1, 3, and 5.
- Map model cleanup: covered by Task 1.
- Persistence hardening: covered by Task 2.
- Parameter centralization: covered by Task 4.
- Verification/debuggability: covered by Task 6.

**Placeholder scan**
- No `TODO`, `TBD`, or "write tests later" placeholders remain.

**Type consistency**
- `MazeMaps`, `MazePersistImage`, `MouseTask`, and parameter structs are named consistently across their task definitions.
