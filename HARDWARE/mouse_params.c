#include "mouse_params.h"

const MotionParams g_motion_params = {
    .one_block = 42200u,
    .gyro_system_param = 3.96f,
};

const SensorParams g_sensor_params = {
    .ir_go_straight_limit_l = 131u,
    .ir_go_straight_limit_r = 126u,
    .distance_l_far = 475u,
    .distance_r_far = 345u,
};

const SpurtParams g_spurt_params = {
    .max_speed = 170u,
    .min_speed = 130u,
    .speed_level1 = 160u,
    .speed_level2 = 150u,
    .speed_level3 = 140u,
};
