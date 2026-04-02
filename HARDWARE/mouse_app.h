#ifndef __MOUSE_APP_H
#define __MOUSE_APP_H

#include <stdbool.h>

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

MouseTask mouse_app_next_task(MouseTask current, const MouseAppInputs *in);
int mouse_app_run_release_loop(void);

#endif
