#include "mouse_runtime.h"

#include "main.h"

#define MOUSE_RUNTIME_HEARTBEAT_TICKS 200u

void mouse_drive_realtime_tick(void);

void mouse_runtime_isr_tick(void)
{
    mouse_drive_realtime_tick();
}

void mouse_runtime_foreground_tick(void)
{
    static uint16_t heartbeat_ticks = 0u;

    low_Battrey_Warning(MouseCar_V);

    /*
     * The release loop currently sleeps for about 5 ms per iteration, so 200
     * foreground ticks keeps the old ~1 s heartbeat without running GPIO work
     * in the ISR.
     */
    heartbeat_ticks++;
    if (heartbeat_ticks >= MOUSE_RUNTIME_HEARTBEAT_TICKS)
    {
        heartbeat_ticks = 0u;
        GPIO_ToggleBits(GPIOB, GPIO_Pin_13);
    }
}
