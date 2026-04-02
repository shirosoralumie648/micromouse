#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "mouse_persist.h"

static void fill_map(uint8_t map[MAZETYPE][MAZETYPE])
{
    uint8_t x;
    uint8_t y;

    for (x = 0; x < MAZETYPE; ++x)
    {
        for (y = 0; y < MAZETYPE; ++y)
        {
            map[x][y] = (uint8_t)((x * MAZETYPE) + y);
        }
    }
}

static void test_build_image_produces_valid_image(void)
{
    MazePersistImage image;
    uint8_t map[MAZETYPE][MAZETYPE];

    fill_map(map);
    memset(&image, 0x00, sizeof(image));

    mouse_persist_build_image(&image, map);

    assert(image.magic == MOUSE_PERSIST_MAGIC);
    assert(image.version == MOUSE_PERSIST_VERSION);
    assert(image.maze_size == MAZETYPE);
    assert(memcmp(image.map, map, sizeof(image.map)) == 0);
    assert(mouse_persist_validate_image(&image));
}

static void test_validate_rejects_bad_magic(void)
{
    MazePersistImage image;
    uint8_t map[MAZETYPE][MAZETYPE];

    fill_map(map);
    mouse_persist_build_image(&image, map);
    image.magic ^= 0x00000001u;

    assert(!mouse_persist_validate_image(&image));
}

static void test_validate_rejects_bad_crc(void)
{
    MazePersistImage image;
    uint8_t map[MAZETYPE][MAZETYPE];

    fill_map(map);
    mouse_persist_build_image(&image, map);
    image.map[3][4] ^= 0x5Au;

    assert(!mouse_persist_validate_image(&image));
}

static void test_validate_rejects_bad_version(void)
{
    MazePersistImage image;
    uint8_t map[MAZETYPE][MAZETYPE];

    fill_map(map);
    mouse_persist_build_image(&image, map);
    image.version = (uint16_t)(MOUSE_PERSIST_VERSION + 1u);

    assert(!mouse_persist_validate_image(&image));
}

static void test_validate_rejects_bad_maze_size(void)
{
    MazePersistImage image;
    uint8_t map[MAZETYPE][MAZETYPE];

    fill_map(map);
    mouse_persist_build_image(&image, map);
    image.maze_size = (uint16_t)(MAZETYPE - 1u);

    assert(!mouse_persist_validate_image(&image));
}

static void test_public_api_rejects_null_maps(void)
{
    assert(!mouse_persist_save_map(NULL));
    assert(!mouse_persist_load_map(NULL));
}

int main(void)
{
    test_build_image_produces_valid_image();
    test_validate_rejects_bad_magic();
    test_validate_rejects_bad_crc();
    test_validate_rejects_bad_version();
    test_validate_rejects_bad_maze_size();
    test_public_api_rejects_null_maps();

    puts("test_mouse_persist: all tests passed");
    return 0;
}
