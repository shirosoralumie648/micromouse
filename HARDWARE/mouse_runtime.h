#ifndef __MOUSE_RUNTIME_H
#define __MOUSE_RUNTIME_H

/* Realtime-safe hook kept on the SysTick-driven control path. */
void mouse_runtime_isr_tick(void);

/* Foreground maintenance hook for slower work that should stay out of the ISR. */
void mouse_runtime_foreground_tick(void);

#endif
