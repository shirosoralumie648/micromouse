#ifndef __MAZE_MAP_H
#define __MAZE_MAP_H

#include <stdint.h>
#include "Micromouse.h"
#include "Mouse_Config.h"

typedef struct
{
    uint8_t search[MAZETYPE][MAZETYPE];
    uint8_t observed[MAZETYPE][MAZETYPE];
    uint8_t flood[MAZETYPE][MAZETYPE];
} MazeMaps;

void maze_maps_reset(MazeMaps *maps, uint8_t maze_size);
void maze_maps_apply_cell(MazeMaps *maps, int8_t x, int8_t y, uint8_t cell_bits);
void maze_maps_seal_goal(MazeMaps *maps, int8_t x, int8_t y, uint8_t mouse_dir);

#endif
