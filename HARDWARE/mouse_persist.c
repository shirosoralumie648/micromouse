#include "mouse_persist.h"

#include <stddef.h>
#include <string.h>

#if defined(STM32F40_41xxx) && defined(USE_STDPERIPH_DRIVER)
#include "stmflash.h"
#define MOUSE_PERSIST_HAS_FLASH 1
#else
#define MOUSE_PERSIST_HAS_FLASH 0
#endif

#define MOUSE_PERSIST_WORD_COUNT ((uint32_t)(sizeof(MazePersistImage) / sizeof(uint32_t)))

typedef char mouse_persist_image_word_aligned[
    (sizeof(MazePersistImage) % sizeof(uint32_t)) == 0u ? 1 : -1];

/* Small standalone CRC keeps the image format testable off-board. */
static uint32_t mouse_persist_crc32(const uint8_t *data, size_t length)
{
    uint32_t crc = 0xFFFFFFFFu;
    size_t index;
    uint8_t bit;

    for (index = 0; index < length; ++index)
    {
        crc ^= (uint32_t)data[index];
        for (bit = 0; bit < 8u; ++bit)
        {
            if ((crc & 1u) != 0u)
            {
                crc = (crc >> 1) ^ 0xEDB88320u;
            }
            else
            {
                crc >>= 1;
            }
        }
    }

    return ~crc;
}

bool mouse_persist_validate_image(const MazePersistImage *image)
{
    if (image == NULL)
    {
        return false;
    }

    if (image->magic != MOUSE_PERSIST_MAGIC)
    {
        return false;
    }

    if (image->version != MOUSE_PERSIST_VERSION)
    {
        return false;
    }

    if (image->maze_size != MAZETYPE)
    {
        return false;
    }

    return image->payload_crc == mouse_persist_crc32(&image->map[0][0], sizeof(image->map));
}

void mouse_persist_build_image(MazePersistImage *image, const uint8_t map[MAZETYPE][MAZETYPE])
{
    if ((image == NULL) || (map == NULL))
    {
        return;
    }

    memset(image, 0x00, sizeof(*image));
    image->magic = MOUSE_PERSIST_MAGIC;
    image->version = MOUSE_PERSIST_VERSION;
    image->maze_size = MAZETYPE;
    memcpy(image->map, map, sizeof(image->map));
    image->payload_crc = mouse_persist_crc32(&image->map[0][0], sizeof(image->map));
}

bool mouse_persist_save_map(const uint8_t map[MAZETYPE][MAZETYPE])
{
    if (map == NULL)
    {
        return false;
    }

#if MOUSE_PERSIST_HAS_FLASH
    MazePersistImage image;
    MazePersistImage verify_image;

    /* Read-back verification prevents release mode from trusting partial writes. */
    mouse_persist_build_image(&image, map);
    STMFLASH_Write(MAPE_SAVE_ADDRESS, (uint32_t *)&image, MOUSE_PERSIST_WORD_COUNT);
    STMFLASH_Read(MAPE_SAVE_ADDRESS, (uint32_t *)&verify_image, MOUSE_PERSIST_WORD_COUNT);
    if (!mouse_persist_validate_image(&verify_image))
    {
        return false;
    }

    return memcmp(&image, &verify_image, sizeof(image)) == 0;
#else
    return false;
#endif
}

bool mouse_persist_load_map(uint8_t map[MAZETYPE][MAZETYPE])
{
    if (map == NULL)
    {
        return false;
    }

#if MOUSE_PERSIST_HAS_FLASH
    MazePersistImage image;

    STMFLASH_Read(MAPE_SAVE_ADDRESS, (uint32_t *)&image, MOUSE_PERSIST_WORD_COUNT);
    if (!mouse_persist_validate_image(&image))
    {
        return false;
    }

    memcpy(map, image.map, sizeof(image.map));
    return true;
#else
    return false;
#endif
}
