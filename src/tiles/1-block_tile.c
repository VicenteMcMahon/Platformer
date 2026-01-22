#include "tiles/1-block_tile.h"
#include "tile.h"
#include <stdbool.h>
#include <unistd.h>

static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y);

tiles_data_t block_tile_data = {"Block", {0x30, 0x30, 0xa0, 0xff},
                                NULL,    NULL,
                                NULL,    NULL,
                                NULL,    &can_remove,
                                NULL,    NULL};

static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y) {
    return tile_x != 0 && tile_y != 0 && tile_x != tile_map->header.width - 1 &&
           tile_y != tile_map->header.height - 1;
}