#include "tiles/0-air_tile.h"
#include "tile.h"
#include <stdbool.h>
#include <wchar.h>

static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity);

tiles_data_t air_tile_data = {"Air", {0x00, 0x00, 0x00, 0x00},
                              NULL,  &can_collide,
                              NULL,  NULL,
                              NULL,  NULL,
                              NULL,  NULL};

static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity) {
    return false;
}