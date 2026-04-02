#include "maze_map.h"

static uint8_t maze_maps_is_valid(const MazeMaps *maps, uint8_t maze_size)
{
    if (maps == 0)
    {
        return 0;
    }

    if ((maze_size == 0u) || (maze_size > MAZETYPE))
    {
        return 0;
    }

    return 1;
}

void maze_maps_reset(MazeMaps *maps, uint8_t maze_size)
{
    uint8_t x;
    uint8_t y;

    if (!maze_maps_is_valid(maps, maze_size))
    {
        return;
    }

    for (x = 0; x < maze_size; ++x)
    {
        for (y = 0; y < maze_size; ++y)
        {
            maps->observed[x][y] = 0x00;
            maps->flood[x][y] = 0x1f;
        }
    }

    for (y = 0; y < maze_size; ++y)
    {
        maps->flood[0][y] = 0x17;
        maps->flood[maze_size - 1u][y] = 0x1d;
    }

    for (x = 0; x < maze_size; ++x)
    {
        maps->flood[x][0] = 0x1b;
        maps->flood[x][maze_size - 1u] = 0x1e;
    }

    maps->flood[maze_size - 1u][maze_size - 1u] = 0x1c;
    maps->flood[0][maze_size - 1u] = 0x16;
    maps->flood[0][0] = 0x11;
    maps->flood[maze_size - 1u][0] = 0x19;

    for (x = 0; x < maze_size; ++x)
    {
        for (y = 0; y < maze_size; ++y)
        {
            maps->search[x][y] = 0x10;
        }
    }
}

void maze_maps_apply_cell(MazeMaps *maps, int8_t x, int8_t y, uint8_t cell_bits)
{
    if ((maps == 0) ||
        (x < 0) ||
        (y < 0) ||
        (x >= MAZETYPE) ||
        (y >= MAZETYPE))
    {
        return;
    }

    maps->observed[(uint8_t)x][(uint8_t)y] = cell_bits;
    maps->search[(uint8_t)x][(uint8_t)y] = cell_bits;
    maps->flood[(uint8_t)x][(uint8_t)y] = cell_bits;

    if (y < (int8_t)(MAZETYPE - 1))
    {
        maps->flood[(uint8_t)x][(uint8_t)(y + 1)] &= (uint8_t)~(((uint8_t)(~cell_bits) & 0x01u) * 4u);
        maps->search[(uint8_t)x][(uint8_t)(y + 1)] |= (uint8_t)((cell_bits & 0x01u) * 4u);
    }
    if (x < (int8_t)(MAZETYPE - 1))
    {
        maps->flood[(uint8_t)(x + 1)][(uint8_t)y] &= (uint8_t)~(((uint8_t)(~cell_bits) & 0x02u) * 4u);
        maps->search[(uint8_t)(x + 1)][(uint8_t)y] |= (uint8_t)((cell_bits & 0x02u) * 4u);
    }
    if (y > 0)
    {
        maps->flood[(uint8_t)x][(uint8_t)(y - 1)] &= (uint8_t)~((((uint8_t)(~cell_bits) & 0x04u) / 4u));
        maps->search[(uint8_t)x][(uint8_t)(y - 1)] |= (uint8_t)((cell_bits & 0x04u) / 4u);
    }
    if (x > 0)
    {
        maps->flood[(uint8_t)(x - 1)][(uint8_t)y] &= (uint8_t)~((((uint8_t)(~cell_bits) & 0x08u) / 4u));
        maps->search[(uint8_t)(x - 1)][(uint8_t)y] |= (uint8_t)((cell_bits & 0x08u) / 4u);
    }
}

#if MAZETYPE != 16
#error "maze_maps_seal_goal assumes the fixed 16x16 center goal layout"
#endif

/*
 * This logic preserves the existing 16x16 center-goal sealing behavior.
 * The hard-coded 7/8/9 indices are part of that contract.
 */
void maze_maps_seal_goal(MazeMaps *maps, int8_t x, int8_t y, uint8_t mouse_dir)
{
    if (maps == 0)
    {
        return;
    }

    if ((x == 7) && (y == 7))
    {
        if (mouse_dir == UP)
        {
            maps->flood[7][8] = 0x16;
            maps->flood[8][7] = 0x19;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->observed[7][8] = 0x16;
            maps->observed[8][7] = 0x19;
            maps->observed[8][8] = 0x1c;
        }
        if (mouse_dir == RIGHT)
        {
            maps->flood[7][8] = 0x16;
            maps->flood[8][7] = 0x19;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][8] = 0x16;
            maps->observed[8][7] = 0x19;
            maps->observed[8][8] = 0x1c;
        }
    }
    if ((x == 7) && (y == 8))
    {
        if (mouse_dir == DOWN)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[8][7] = 0x19;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[8][7] = 0x19;
            maps->observed[8][8] = 0x1c;
        }
        if (mouse_dir == RIGHT)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[8][7] = 0x19;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][7] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[8][7] = 0x19;
            maps->observed[8][8] = 0x1c;
        }
    }
    if ((x == 8) && (y == 7))
    {
        if (mouse_dir == UP)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[7][8] = 0x16;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[7][8] = 0x16;
            maps->observed[8][8] = 0x1c;
        }
        if (mouse_dir == LEFT)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[7][8] = 0x16;
            maps->flood[8][8] = 0x1c;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[7][8] = 0x16;
            maps->observed[8][8] = 0x1c;
        }
    }
    if ((x == 8) && (y == 8))
    {
        if (mouse_dir == DOWN)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[7][8] = 0x16;
            maps->flood[8][7] = 0x19;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[9][8] &= 0xf7;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[7][8] = 0x16;
            maps->observed[8][7] = 0x19;
        }
        if (mouse_dir == LEFT)
        {
            maps->flood[7][7] = 0x13;
            maps->flood[7][8] = 0x16;
            maps->flood[8][7] = 0x19;
            maps->flood[6][7] &= 0xfd;
            maps->flood[6][8] &= 0xfd;
            maps->flood[7][9] &= 0xfb;
            maps->flood[8][9] &= 0xfb;
            maps->flood[9][7] &= 0xf7;
            maps->flood[8][6] &= 0xfe;
            maps->flood[7][6] &= 0xfe;
            maps->observed[7][7] = 0x13;
            maps->observed[7][8] = 0x16;
            maps->observed[8][7] = 0x19;
        }
    }
}
