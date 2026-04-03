# Micromouse Project History / 电脑鼠项目演进

## 时间线概览 / Timeline Summary
- `2022-09-24 V2.1`: 完成链表初始化、DFS 路径检索与动作函数基础接线。 / Completed linked-list initialization, DFS route search, and the first pass of motion-action wiring.
- `2022-09-24 V3.1`: 补齐传感器驱动、OLED、主函数框架、Flash 存储与遍历。 / Added sensor drivers, OLED output, the main-function scaffold, Flash storage, and route traversal.
- `2022-10-28 V3.2`: 路线存储由链表切到动态数组，降低内存管理复杂度。 / Switched route storage from linked lists to dynamic arrays to simplify memory handling.
- `2026-04-02`: 围绕运行时职责边界完成一轮模块整理，拆出地图、持久化、参数与运行时辅助模块。 / Completed a runtime-boundary cleanup that split out maze, persistence, parameter, and runtime helper modules.

## V2.1 阶段 / Phase V2.1
关键完成项：
- 链表初始化与插入。
- DFS 路径检索函数。
- 与路径检索逻辑配套的动作函数配置。

当时遗留问题：
- 测距传感器底层驱动尚未完成。
- OLED 显示、主程序框架、Flash 存储链表、遍历链表仍待接入。
- Flash 中结构体尺寸和读写字数关系仍需要继续核对。

## V3.1 阶段 / Phase V3.1
关键完成项：
- 补齐测距传感器底层驱动。
- 增加 OLED 屏显示和主函数框架。
- 打通 Flash 存储链表与遍历链表的主流程。
- 将动作函数与 DFS 搜索流程接起来。

当时遗留问题：
- Flash 中结构体或链表存取仍不稳定。
- `sizeof(p->data)`、写入字数与读取步长的关系仍需要反复调试。

## V3.2 阶段 / Phase V3.2
关键完成项：
- 改用动态数组存储迷宫路线，替代链表版本。
- 缓解链表方案的内存分配与调试复杂度。

当时遗留问题：
- 存储结构仍需继续调试。
- 传感器读取值仍需整定。
- 走一格、左转、右转等动作函数仍需继续校准。

## 与当前架构整理的关系 / Relation to the Current Refactor
最近一次整理没有改变项目目标，而是把旧实现里已经存在但分散的职责收敛成了更清楚的模块边界：
- `maze_map.*`：集中地图重置、邻格同步与目标区封口逻辑。
- `mouse_persist.*`：集中迷宫地图镜像的保存、加载与校验。
- `mouse_runtime.*`：把实时路径和前台维护路径分开描述。
- `mouse_app.*`：把 release 路径中的任务推进逻辑收敛到独立模块。
- `mouse_params.*`：把运动、传感和冲刺参数收敛到统一出口。

这意味着旧阶段关注的“能不能跑通”和“能不能存起来”问题，现在已经进一步转化为“边界是否清晰、验证是否可重复、调参是否可追踪”的维护问题。 / The recent cleanup turns earlier “can it run” and “can it store the route” concerns into maintainability concerns around clearer boundaries, repeatable validation, and traceable parameter tuning.
