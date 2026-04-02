#ifndef __MOUSE_PERSIST_H
#define __MOUSE_PERSIST_H

#include <stdbool.h>
#include <stdint.h>

#include "Mouse_Config.h"

#define MOUSE_PERSIST_MAGIC 0x4D415A45u
#define MOUSE_PERSIST_VERSION 1u

typedef struct
{
    uint32_t magic;
    uint16_t version;
    uint16_t maze_size;
    uint32_t payload_crc;
    uint8_t map[MAZETYPE][MAZETYPE];
} MazePersistImage;

bool mouse_persist_validate_image(const MazePersistImage *image);
void mouse_persist_build_image(MazePersistImage *image, const uint8_t map[MAZETYPE][MAZETYPE]);
bool mouse_persist_save_map(const uint8_t map[MAZETYPE][MAZETYPE]);
bool mouse_persist_load_map(uint8_t map[MAZETYPE][MAZETYPE]);

#endif
