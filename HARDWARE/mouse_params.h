#ifndef __MOUSE_PARAMS_H
#define __MOUSE_PARAMS_H

#include <stdint.h>

/* Motion calibration shared by cell travel and heading correction code. */
typedef struct
{
    uint16_t one_block;
    float gyro_system_param;
} MotionParams;

/* IR thresholds and derived distance limits that gate wall-follow behavior. */
typedef struct
{
    uint16_t ir_go_straight_limit_l;
    uint16_t ir_go_straight_limit_r;
    uint16_t distance_l_far;
    uint16_t distance_r_far;
} SensorParams;

/* Speed presets used by the saved-map spurt path. */
typedef struct
{
    uint16_t max_speed;
    uint16_t min_speed;
    uint16_t speed_level1;
    uint16_t speed_level2;
    uint16_t speed_level3;
} SpurtParams;

/* Centralized parameter groups exported to both legacy macros and new modules. */
extern const MotionParams g_motion_params;
extern const SensorParams g_sensor_params;
extern const SpurtParams g_spurt_params;

#endif
