#include "tiles/2-rotator_tile.h"
#include "tile.h"
#include "tile_map.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

static void on_update(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
static bool can_place(const tile_map_t *tile_map, uint64_t tile_x,
                      uint64_t tile_y);

static const struct {
    int8_t x;
    int8_t y;
} POSITIONS[8] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0},
                  {1, 1},   {0, 1},  {-1, 1}, {-1, 0}};

tiles_data_t rotator_tile_data = {"Rotator",  {0x40, 0xa0, 0xa0, 0xff},
                                  &on_update, NULL,
                                  NULL,       &can_place,
                                  NULL,       NULL,
                                  NULL,       NULL};

static void on_update(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    tile_t previous = tile_map_get_tile(tile_map, tile_x + POSITIONS[7].x,
                                        tile_y + POSITIONS[7].y);

    for (uint8_t i = 0; i < 8; i++) {
        tile_t current = tile_map_get_tile(tile_map, tile_x + POSITIONS[i].x,
                                           tile_y + POSITIONS[i].y);

        tile_map_update_tile(tile_map, tile_x + POSITIONS[i].x,
                             tile_y + POSITIONS[i].y, previous, false);

        previous = current;
    }
}

static bool can_place(const tile_map_t *tile_map, uint64_t tile_x,
                      uint64_t tile_y) {
    if (tile_x < 2 || tile_y < 2 || tile_x + 3 > tile_map->header.width ||
        tile_y + 3 > tile_map->header.height)
        return false;

    for (int8_t y = -2; y < 3; y++)
        for (int8_t x = -2; x < 3; x++)
            if (tile_map_get_tile(tile_map, tile_x + x, tile_y + y) == 2)
                return false;

    return true;
}