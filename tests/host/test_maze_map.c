#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "maze_map.h"

typedef struct
{
    int8_t x;
    int8_t y;
    uint8_t value;
} ExpectedCell;

typedef struct
{
    int8_t x;
    int8_t y;
    uint8_t cleared_mask;
} ClearedBit;

typedef struct
{
    int8_t mouse_x;
    int8_t mouse_y;
    uint8_t mouse_dir;
    ExpectedCell sealed_cells[3];
    ClearedBit cleared_bits[8];
    uint8_t cleared_count;
} GoalSealCase;

static void test_reset_initializes_flood_borders_and_search_defaults(void)
{
    MazeMaps maps;
    uint8_t x;
    uint8_t y;

    memset(&maps, 0xAA, sizeof(maps));

    maze_maps_reset(&maps, MAZETYPE);

    for (x = 0; x < MAZETYPE; ++x)
    {
        for (y = 0; y < MAZETYPE; ++y)
        {
            assert(maps.search[x][y] == 0x10);
            assert(maps.observed[x][y] == 0x00);
        }
    }

    for (x = 1; x < (uint8_t)(MAZETYPE - 1); ++x)
    {
        for (y = 1; y < (uint8_t)(MAZETYPE - 1); ++y)
        {
            assert(maps.flood[x][y] == 0x1f);
        }
    }

    for (y = 0; y < MAZETYPE; ++y)
    {
        assert(maps.flood[0][y] == 0x17 || y == 0 || y == (uint8_t)(MAZETYPE - 1));
        assert(maps.flood[MAZETYPE - 1][y] == 0x1d || y == 0 || y == (uint8_t)(MAZETYPE - 1));
    }

    for (x = 0; x < MAZETYPE; ++x)
    {
        assert(maps.flood[x][0] == 0x1b || x == 0 || x == (uint8_t)(MAZETYPE - 1));
        assert(maps.flood[x][MAZETYPE - 1] == 0x1e || x == 0 || x == (uint8_t)(MAZETYPE - 1));
    }

    assert(maps.flood[0][0] == 0x11);
    assert(maps.flood[0][MAZETYPE - 1] == 0x16);
    assert(maps.flood[MAZETYPE - 1][0] == 0x19);
    assert(maps.flood[MAZETYPE - 1][MAZETYPE - 1] == 0x1c);
}

static void test_apply_cell_updates_three_maps_and_neighbor_sync(void)
{
    MazeMaps maps;
    const int8_t x = 5;
    const int8_t y = 6;
    const uint8_t cell_bits = 0x05;

    memset(maps.search, 0x00, sizeof(maps.search));
    memset(maps.observed, 0x00, sizeof(maps.observed));
    memset(maps.flood, 0x0f, sizeof(maps.flood));

    maze_maps_apply_cell(&maps, x, y, cell_bits);

    assert(maps.search[x][y] == cell_bits);
    assert(maps.observed[x][y] == cell_bits);
    assert(maps.flood[x][y] == cell_bits);

    assert((maps.search[x][y + 1] & 0x04) == 0x04);
    assert((maps.search[x][y - 1] & 0x01) == 0x01);
    assert((maps.search[x + 1][y] & 0x08) == 0x00);
    assert((maps.search[x - 1][y] & 0x02) == 0x00);

    assert((maps.flood[x + 1][y] & 0x08) == 0x00);
    assert((maps.flood[x - 1][y] & 0x02) == 0x00);
    assert((maps.flood[x][y + 1] & 0x04) == 0x04);
    assert((maps.flood[x][y - 1] & 0x01) == 0x01);
}

static void assert_goal_seal_case(const GoalSealCase *test_case)
{
    MazeMaps maps;
    uint8_t index;

    memset(&maps, 0x00, sizeof(maps));
    memset(maps.flood, 0x1f, sizeof(maps.flood));

    maze_maps_seal_goal(&maps, test_case->mouse_x, test_case->mouse_y, test_case->mouse_dir);

    for (index = 0; index < 3; ++index)
    {
        const ExpectedCell *cell = &test_case->sealed_cells[index];

        assert(maps.flood[(uint8_t)cell->x][(uint8_t)cell->y] == cell->value);
        assert(maps.observed[(uint8_t)cell->x][(uint8_t)cell->y] == cell->value);
    }

    for (index = 0; index < test_case->cleared_count; ++index)
    {
        const ClearedBit *bit = &test_case->cleared_bits[index];

        assert((maps.flood[(uint8_t)bit->x][(uint8_t)bit->y] & bit->cleared_mask) == 0x00);
    }
}

static void test_goal_seal_all_existing_center_branches_match_existing_behavior(void)
{
    static const GoalSealCase test_cases[] =
    {
        {
            7, 7, UP,
            {{7, 8, 0x16}, {8, 7, 0x19}, {8, 8, 0x1c}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {7, 9, 0x04}, {8, 9, 0x04},
             {9, 8, 0x08}, {9, 7, 0x08}, {8, 6, 0x01}},
            7
        },
        {
            7, 7, RIGHT,
            {{7, 8, 0x16}, {8, 7, 0x19}, {8, 8, 0x1c}},
            {{6, 8, 0x02}, {7, 9, 0x04}, {8, 9, 0x04}, {9, 8, 0x08},
             {9, 7, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        },
        {
            7, 8, DOWN,
            {{7, 7, 0x13}, {8, 7, 0x19}, {8, 8, 0x1c}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {8, 9, 0x04}, {9, 8, 0x08},
             {9, 7, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        },
        {
            7, 8, RIGHT,
            {{7, 7, 0x13}, {8, 7, 0x19}, {8, 8, 0x1c}},
            {{6, 7, 0x02}, {7, 9, 0x04}, {8, 9, 0x04}, {9, 8, 0x08},
             {9, 7, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        },
        {
            8, 7, UP,
            {{7, 7, 0x13}, {7, 8, 0x16}, {8, 8, 0x1c}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {7, 9, 0x04}, {8, 9, 0x04},
             {9, 8, 0x08}, {9, 7, 0x08}, {7, 6, 0x01}},
            7
        },
        {
            8, 7, LEFT,
            {{7, 7, 0x13}, {7, 8, 0x16}, {8, 8, 0x1c}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {7, 9, 0x04}, {8, 9, 0x04},
             {9, 8, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        },
        {
            8, 8, DOWN,
            {{7, 7, 0x13}, {7, 8, 0x16}, {8, 7, 0x19}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {7, 9, 0x04}, {9, 8, 0x08},
             {9, 7, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        },
        {
            8, 8, LEFT,
            {{7, 7, 0x13}, {7, 8, 0x16}, {8, 7, 0x19}},
            {{6, 7, 0x02}, {6, 8, 0x02}, {7, 9, 0x04}, {8, 9, 0x04},
             {9, 7, 0x08}, {8, 6, 0x01}, {7, 6, 0x01}},
            7
        }
    };
    uint8_t index;

    for (index = 0; index < (uint8_t)(sizeof(test_cases) / sizeof(test_cases[0])); ++index)
    {
        assert_goal_seal_case(&test_cases[index]);
    }
}

int main(void)
{
    test_reset_initializes_flood_borders_and_search_defaults();
    test_apply_cell_updates_three_maps_and_neighbor_sync();
    test_goal_seal_all_existing_center_branches_match_existing_behavior();

    puts("test_maze_map: all tests passed");
    return 0;
}
