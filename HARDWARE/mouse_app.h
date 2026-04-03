#ifndef __MOUSE_APP_H
#define __MOUSE_APP_H

#include <stdbool.h>

/*
 * Release mode uses these coarse phases to move from idle, to search, to the
 * saved-map spurt path. The helper transition API only covers the pure
 * decision points that are shared across host tests and firmware code.
 */
typedef enum
{
    MOUSE_TASK_WAIT = 0,
    MOUSE_TASK_START,
    MOUSE_TASK_MAZESEARCH,
    MOUSE_TASK_SPURTL
} MouseTask;

typedef struct
{
    bool start_pressed;
    bool left_gate;
    bool right_gate;
    bool search_finished;
    bool returned_home;
} MouseAppInputs;

/* Pure state transition helper used by the host tests and release loop. */
MouseTask mouse_app_next_task(MouseTask current, const MouseAppInputs *in);

/* Runs the board-side release loop when the embedded target is enabled. */
int mouse_app_run_release_loop(void);

#endif
