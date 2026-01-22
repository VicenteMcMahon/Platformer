#include "tiles/6-player_spawner_tile.h"
#include "entities/player.h"
#include "entity.h"
#include "scene.h"
#include "tile.h"
#include "tile_map.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity);
static void on_place(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y);
static void on_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);

tiles_data_t player_spawner_tile_data = {"Player Spawner",
                                         {0xee, 0xee, 0xee, 0xff},
                                         NULL,
                                         &can_collide,
                                         NULL,
                                         NULL,
                                         &on_place,
                                         &can_remove,
                                         NULL,
                                         &on_load};

static bool can_collide(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity) {
    return false;
}

static void on_place(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    for (uint64_t x = 0; x < tile_map->header.width; x++)
        for (uint64_t y = 0; y < tile_map->header.height; y++)
            if (tile_map_get_tile(tile_map, x, y) == 6 &&
                (x != tile_x || y != tile_y)) {
                tile_map_update_tile(tile_map, x, y, 0, true);
                break;
            }
}

static bool can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y) {
    return tile_map_get_tile(tile_map, tile_x, tile_y) != 6;
}

static void on_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    if (scene_get_current() == NULL || scene_get_current()->get_player == NULL)
        return;

    *scene_get_current()->get_player() = player_create(
        tile_map,
        tile_x * tile_map->header.tile_size - tile_map->header.position_x,
        tile_y * tile_map->header.tile_size - tile_map->header.position_y, 0,
        0);
}