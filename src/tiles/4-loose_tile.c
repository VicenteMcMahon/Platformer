#include "tiles/4-loose_tile.h"
#include "entity.h"
#include "tile.h"
#include <stdbool.h>
#include <unistd.h>

static void on_collision(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                         entity_t *entity);
static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y);

tiles_data_t loose_tile_data = {"Loose",       {0xa0, 0x30, 0x30, 0xff},
                                NULL,          NULL,
                                &on_collision, NULL,
                                NULL,          &can_remove,
                                NULL,          NULL};

static void on_collision(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                         entity_t *entity) {
    entity_kill(entity);
}

static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y) {
    return tile_y != tile_map->header.height - 1;
}