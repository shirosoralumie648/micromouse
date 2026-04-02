# Micromouse Documentation Design / 电脑鼠文档重构设计

## 1. Context / 背景

The repository has already completed a runtime-architecture stabilization pass on `main`, but the documentation still reflects an older project stage. The current `README.md` is mostly a chronological note log, while the architecture and regression docs are too brief to serve as developer references.

仓库已经在 `main` 上完成了一轮运行时架构整理，但现有文档仍主要停留在较早阶段。当前 `README.md` 仍以版本随笔为主，`architecture` 与 `regression checklist` 文档又过于简略，无法承担开发者入口和维护参考的作用。

This design defines a documentation-first cleanup that keeps the repository developer-friendly, preserves project history, and avoids mixing historical notes with current operating guidance.

本设计定义一次“文档优先”的整理工作，目标是在保留项目历史的同时，让仓库重新具备开发者入口、当前架构说明和硬件验证参考三种作用，并避免把历史记录和当前使用说明混在一起。

## 2. Goals / 目标

- Rebuild `README.md` into a bilingual developer-first entry page.
- Expand the runtime architecture document so contributors can understand the current execution boundaries without reverse-engineering the whole codebase.
- Expand the hardware regression checklist into an actionable validation document.
- Move historical `V2.1 / V3.1 / V3.2` notes into a dedicated history document and leave only a short summary in `README.md`.
- Add or improve comments only for the key refactored modules directly referenced by the new documentation.

- 将 `README.md` 重写为双语、开发者优先的入口页。
- 扩写运行时架构文档，使维护者无需通读全仓即可理解当前执行边界。
- 将硬件回归检查单扩写为可执行、可记录的验证文档。
- 将 `V2.1 / V3.1 / V3.2` 历史记录迁移到独立历史文档，在 `README.md` 中只保留摘要与链接。
- 仅为新文档直接涉及的关键重构模块补充或整理注释，不做全仓逐文件清理。

## 3. Non-Goals / 非目标

- No functional behavior changes.
- No broad refactor outside documentation and targeted comments.
- No promise of completing Keil flashing or hardware execution in the current environment.
- No attempt to rewrite every legacy note, comment, or driver header in the repository.

- 不修改功能行为。
- 不借机进行与文档无关的大范围重构。
- 不承诺在当前环境完成 Keil 烧录或真实硬件执行验证。
- 不对仓库内所有历史注释、旧笔记或驱动头文件做全量重写。

## 4. Audience / 受众

### Primary audience / 主要受众

Developers maintaining or extending the STM32F407 micromouse firmware.

维护或扩展 STM32F407 电脑鼠固件的开发者。

### Secondary audience / 次要受众

Readers who want to understand the project evolution, architecture direction, or research/competition context.

希望了解项目演进、架构方向或竞赛/研究背景的读者。

## 5. Key Decisions / 关键决策

### 5.1 Documentation structure / 文档结构

Use a layered documentation model with `README.md` as the entry point and deeper material placed in focused docs under `docs/`.

采用“README 作为入口，细节文档下沉到 `docs/`”的分层结构。

### 5.2 History handling / 历史处理

Historical version notes will move to a dedicated history document. `README.md` keeps only a short project-evolution summary and a link to the full history page.

历史版本记录迁移到独立历史文档。`README.md` 仅保留项目演进摘要与跳转链接。

### 5.3 Language style / 语言风格

Documentation is bilingual with Chinese-first headings such as `项目简介 / Overview`. Chinese remains the primary narrative language, while English mirrors key concepts closely enough for external contributors.

文档采用双语形式，标题使用 `中文 / English`。正文以中文为主，英文用于补足核心信息，保证外部协作者也能快速理解。

### 5.4 Delivery order / 交付顺序

Documentation comes first, then targeted source comments for key modules referenced by the docs.

先整理文档，再补关键模块注释。

## 6. Information Architecture / 信息架构

### 6.1 `README.md`

Role:
Project entry page for developers, with enough context to understand what the project is, how it is organized, and where to look next.

作用：
作为开发者首页，回答“这是什么项目、现在能做什么、代码从哪里看起、怎么验证”。

Planned sections:

- Overview / 项目简介
- Modes of operation / 运行模式
- Current architecture snapshot / 当前架构摘要
- Repository layout / 仓库结构
- Build and verification / 构建与验证
- Documentation index / 文档导航
- Project evolution summary / 项目演进摘要

### 6.2 `docs/architecture/micromouse-runtime-flow.md`

Role:
Explain how the firmware executes at runtime, especially the boundaries between interrupt-time work, foreground maintenance, mode control, and refactored helper modules.

作用：
解释固件在运行时如何组织，重点覆盖中断职责、前台循环职责、模式控制边界，以及重构后的辅助模块如何协作。

Planned sections:

- Runtime overview / 运行总览
- Startup and main-loop path / 启动与主循环路径
- ISR keep list and rationale / 中断保留职责与原因
- Foreground responsibilities / 前台循环职责
- Module boundaries / 模块边界
- Known coupling and future cleanup points / 当前仍耦合的点与后续整理方向

### 6.3 `docs/hardware/regression-checklist.md`

Role:
Provide a repeatable hardware verification checklist that can be executed after firmware changes affecting motion, sensing, persistence, or mode flow.

作用：
提供可重复执行的硬件验证清单，用于在运动、传感、存储、模式控制等相关改动后进行回归确认。

Planned sections:

- Test environment and prerequisites / 测试环境与前置条件
- Boot checks / 上电检查
- Sensor and actuator sanity checks / 传感器与执行机构基础检查
- Search-mode validation / 搜索模式验证
- Persistence validation / 持久化验证
- Spurt or replay validation / 冲刺或复现验证
- Run record template / 测试记录模板

### 6.4 `docs/history/micromouse-project-history.md`

Role:
Preserve historical context without overloading the entry page.

作用：
保留项目演进脉络，同时避免 README 被历史流水账占据。

Planned sections:

- Project timeline summary / 时间线概览
- Phase `V2.1` / `V2.1` 阶段
- Phase `V3.1` / `V3.1` 阶段
- Phase `V3.2` / `V3.2` 阶段
- What changed in the recent architecture cleanup / 最近架构整理与旧阶段的关系

## 7. Content Depth Rules / 内容深度规则

### 7.1 README depth / README 深度

`README.md` should stay concise. A new developer should be able to understand the project in about five minutes and know where to continue reading. It should not absorb detailed runtime internals or long historical notes.

`README.md` 应保持紧凑。目标是让新开发者在约五分钟内理解项目定位、当前能力、构建方式和阅读入口，而不是把运行细节或历史记录都堆到首页。

### 7.2 Architecture doc depth / 架构文档深度

The runtime-flow document should be detailed enough that a developer editing `mouse_runtime`, `mouse_app`, `mouse_params`, or `Mouse_Drive` can locate the major control boundaries and timing-sensitive areas without scanning unrelated code.

运行时架构文档需要详细到足以支撑开发者修改 `mouse_runtime`、`mouse_app`、`mouse_params` 或 `Mouse_Drive` 时快速定位主要控制边界和实时敏感区域，而无需盲读无关代码。

### 7.3 Regression checklist depth / 回归检查单深度

Each validation section should include prerequisites, execution steps, expected observations, and record fields. The document is meant to guide board-side testing, not merely list topic headings.

每个验证部分都应包含前置条件、执行步骤、预期现象与记录字段。该文档的目标是指导上板测试，而不是只给出几个测试标题。

### 7.4 History doc depth / 历史文档深度

The history document should preserve dates, stage goals, notable completed work, known issues at the time, and a short note connecting those stages to the current architecture. It should not copy large raw debug notes verbatim.

历史文档应保留日期、阶段目标、已完成能力、当时遗留问题，以及这些阶段与当前架构的关系，但不应原样搬运过长的调试碎片。

## 8. Source Comment Scope / 源码注释范围

Comments will be limited to modules that are central to the current architecture and likely to be referenced directly from the rewritten docs:

- `HARDWARE/mouse_app.{h,c}`
- `HARDWARE/mouse_runtime.{h,c}`
- `HARDWARE/mouse_params.{h,c}`
- `HARDWARE/mouse_persist.{h,c}`
- `HARDWARE/maze_map.{h,c}` when needed for persistence or map-flow explanation

注释范围限定在当前架构核心模块，且这些模块会被新文档直接引用：

- `HARDWARE/mouse_app.{h,c}`
- `HARDWARE/mouse_runtime.{h,c}`
- `HARDWARE/mouse_params.{h,c}`
- `HARDWARE/mouse_persist.{h,c}`
- 在需要解释地图与持久化关系时，可补充 `HARDWARE/maze_map.{h,c}`

Comment style rules:

- Explain module purpose, call boundaries, state meaning, and hardware assumptions.
- Do not translate code line by line.
- Prefer short block comments above non-obvious interfaces.

注释风格规则：

- 优先解释模块职责、调用边界、状态含义和硬件假设。
- 不做逐行翻译式注释。
- 对不直观的接口优先使用简短块注释。

## 9. Implementation Sequence / 执行顺序

1. Rewrite `README.md` as the bilingual project entry page.
2. Expand `docs/architecture/micromouse-runtime-flow.md`.
3. Expand `docs/hardware/regression-checklist.md`.
4. Add `docs/history/micromouse-project-history.md`.
5. Update targeted source comments in the key refactored modules.

1. 重写 `README.md`，建立双语入口页。
2. 扩写 `docs/architecture/micromouse-runtime-flow.md`。
3. 扩写 `docs/hardware/regression-checklist.md`。
4. 新增 `docs/history/micromouse-project-history.md`。
5. 为关键重构模块补充定向注释。

## 10. Risks and Mitigations / 风险与应对

### Risk 1 / 风险 1

History can become either too compressed to be useful or too detailed for maintainability.

历史内容可能被压缩得失去信息，也可能写得过长导致难维护。

Mitigation:
Keep README limited to a summary, and move detailed stage content into the dedicated history doc.

应对：
README 只保留摘要，详细阶段信息全部下沉到独立历史文档。

### Risk 2 / 风险 2

Architecture documentation may drift from the actual runtime if it over-specifies future cleanup rather than current behavior.

如果架构文档过多描述未来理想状态而不是当前事实，后续容易与真实运行流程脱节。

Mitigation:
Document current behavior first, and mark only a small “known coupling” section for future cleanup opportunities.

应对：
先记录当前实际行为，仅用一个小节标注已知耦合点与后续整理机会。

### Risk 3 / 风险 3

The regression checklist may look complete but still be unusable on hardware if it lacks concrete steps or record fields.

回归检查单可能看起来完整，但若缺少步骤和记录项，实际上仍无法指导上板验证。

Mitigation:
Every major test area must include prerequisites, steps, expected results, and a run-record section.

应对：
每个主要测试区域都必须包含前置条件、步骤、预期结果和记录栏位。

## 11. Acceptance Criteria / 验收标准

- `README.md` is bilingual, developer-first, and no longer stores the raw `V2.1 / V3.1 / V3.2` note log.
- Runtime flow documentation clearly explains interrupt-time work, foreground work, mode boundaries, and key modules.
- Regression checklist is actionable enough for a future hardware run without relying on oral context.
- A dedicated history document exists and preserves the old milestone information in a cleaner form.
- Key architecture modules contain improved explanatory comments where the docs depend on code-level interpretation.

- `README.md` 变为双语、开发者优先的入口页，不再直接承载原始 `V2.1 / V3.1 / V3.2` 笔记。
- 运行流文档能清楚说明中断侧职责、前台职责、模式边界和关键模块关系。
- 回归检查单具备可执行性，未来上板时无需依赖口头补充即可使用。
- 独立历史文档存在，并以更清晰的方式保留旧里程碑信息。
- 文档所依赖的关键架构模块具备更清楚的说明性注释。

## 12. Verification Plan / 验证计划

- Review document structure locally after edits.
- Run a quick consistency pass to ensure README links point to the new docs.
- If source comments are updated, inspect the touched files for comment clarity and formatting consistency.
- Hardware execution remains a follow-up activity outside this environment.

- 本地检查文档结构与章节完整性。
- 做一次链接一致性检查，确保 README 能正确指向新增或扩写文档。
- 若补充源码注释，则检查相关文件的注释清晰度与格式一致性。
- 真实硬件执行验证仍属于当前环境之外的后续工作。
