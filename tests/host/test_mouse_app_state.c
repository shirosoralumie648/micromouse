#include <assert.h>
#include <stdio.h>

#include "mouse_app.h"

static void test_wait_to_start_transition(void)
{
    MouseAppInputs in = { true, true, false, false, false };

    assert(mouse_app_next_task(MOUSE_TASK_WAIT, &in) == MOUSE_TASK_START);
}

static void test_wait_requires_a_gate_after_start_press(void)
{
    MouseAppInputs in = { true, false, false, false, false };

    assert(mouse_app_next_task(MOUSE_TASK_WAIT, &in) == MOUSE_TASK_WAIT);
}

static void test_wait_to_start_transition_via_right_gate(void)
{
    MouseAppInputs in = { true, false, true, false, false };

    assert(mouse_app_next_task(MOUSE_TASK_WAIT, &in) == MOUSE_TASK_START);
}

static void test_search_to_spurt_transition(void)
{
    MouseAppInputs in = { false, false, false, true, true };

    assert(mouse_app_next_task(MOUSE_TASK_MAZESEARCH, &in) == MOUSE_TASK_SPURTL);
}

static void test_start_to_search_transition(void)
{
    MouseAppInputs in = { false, true, false, false, false };

    assert(mouse_app_next_task(MOUSE_TASK_START, &in) == MOUSE_TASK_MAZESEARCH);
}

static void test_search_stays_active_until_home_is_reached(void)
{
    MouseAppInputs in = { false, false, false, true, false };

    assert(mouse_app_next_task(MOUSE_TASK_MAZESEARCH, &in) == MOUSE_TASK_MAZESEARCH);
}

static void test_null_input_keeps_current_state(void)
{
    assert(mouse_app_next_task(MOUSE_TASK_START, NULL) == MOUSE_TASK_START);
}

static void test_start_waits_for_detected_exit(void)
{
    MouseAppInputs in = { false, false, false, false, false };

    assert(mouse_app_next_task(MOUSE_TASK_START, &in) == MOUSE_TASK_START);
}

int main(void)
{
    test_wait_to_start_transition();
    test_wait_requires_a_gate_after_start_press();
    test_wait_to_start_transition_via_right_gate();
    test_search_to_spurt_transition();
    test_start_to_search_transition();
    test_search_stays_active_until_home_is_reached();
    test_null_input_keeps_current_state();
    test_start_waits_for_detected_exit();

    puts("test_mouse_app_state: all tests passed");
    return 0;
}
