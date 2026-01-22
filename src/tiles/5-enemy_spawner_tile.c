#include "tiles/5-enemy_spawner_tile.h"
#include "entities/enemy.h"
#include "entity.h"
#include "tile.h"
#include "tile_map.h"
#include <stdbool.h>
#include <unistd.h>

static void on_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity);

tiles_data_t enemy_spawner_tile_data = {"Enemy Spawner",
                                        {0x11, 0x11, 0x11, 0xff},
                                        NULL,
                                        &can_collide,
                                        NULL,
                                        NULL,
                                        NULL,
                                        NULL,
                                        NULL,
                                        &on_load};

static void on_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    enemy_create(tile_map,
                 (float)tile_x * tile_map->header.tile_size -
                     tile_map->header.position_x,
                 (float)tile_y * tile_map->header.tile_size -
                     tile_map->header.position_y,
                 0, 0);
}

static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity) {
    return false;
}