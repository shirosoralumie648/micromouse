# Micromouse Runtime Flow

## ISR Keep List
- `__Encoder()`
- `TIM6_DAC_IRQHandler()`
- motion-state dispatch and `__PIDContr()` through `mouse_drive_realtime_tick()`

## Foreground Move List
- GPIO heartbeat toggle
- `low_Battrey_Warning()` call site
- release-loop maintenance hook via `mouse_runtime_foreground_tick()`

## Notes
- Auto sensor calibration bookkeeping is still coupled to the current sensor sample cadence, so it remains inside `mouse_drive_realtime_tick()` for now.
- Debug/map dump helpers are already outside `SysTick_Handler()` and can be consolidated further in Task 6.
