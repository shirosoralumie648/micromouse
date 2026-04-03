#ifndef __MOUSE_PERSIST_H
#define __MOUSE_PERSIST_H

#include <stdbool.h>
#include <stdint.h>

#include "Mouse_Config.h"

#define MOUSE_PERSIST_MAGIC 0x4D415A45u
#define MOUSE_PERSIST_VERSION 1u

/* On-flash image layout used by save/load validation and CRC checking. */
typedef struct
{
    uint32_t magic;
    uint16_t version;
    uint16_t maze_size;
    uint32_t payload_crc;
    uint8_t map[MAZETYPE][MAZETYPE];
} MazePersistImage;

/* Checks header fields and the payload CRC before a map is accepted. */
bool mouse_persist_validate_image(const MazePersistImage *image);

/* Packs the current maze bytes into the persistent image format. */
void mouse_persist_build_image(MazePersistImage *image, const uint8_t map[MAZETYPE][MAZETYPE]);

/* Writes the image to flash and validates the read-back copy when supported. */
bool mouse_persist_save_map(const uint8_t map[MAZETYPE][MAZETYPE]);

/* Reads a previously validated image back into the working maze buffer. */
bool mouse_persist_load_map(uint8_t map[MAZETYPE][MAZETYPE]);

#endif
