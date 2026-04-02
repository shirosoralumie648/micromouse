#include <assert.h>
#include <stdio.h>

#include "mouse_params.h"

int main(void)
{
    assert(g_motion_params.one_block == 42200u);
    assert(g_motion_params.gyro_system_param == 3.96f);

    assert(g_sensor_params.ir_go_straight_limit_l == 131u);
    assert(g_sensor_params.ir_go_straight_limit_r == 126u);
    assert(g_sensor_params.distance_l_far == 475u);
    assert(g_sensor_params.distance_r_far == 345u);

    assert(g_spurt_params.max_speed == 170u);
    assert(g_spurt_params.min_speed == 130u);
    assert(g_spurt_params.speed_level1 == 160u);
    assert(g_spurt_params.speed_level2 == 150u);
    assert(g_spurt_params.speed_level3 == 140u);

    puts("test_mouse_params: all tests passed");
    return 0;
}
