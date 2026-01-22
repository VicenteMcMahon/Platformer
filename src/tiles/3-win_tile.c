#include "tiles/3-win_tile.h"
#include "entity.h"
#include "tile.h"
#include <stdbool.h>
#include <unistd.h>

static void on_collision(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                         entity_t *entity);

tiles_data_t win_tile_data = {"Win",         {0x30, 0xa0, 0x30, 0xff},
                              NULL,          NULL,
                              &on_collision, NULL,
                              NULL,          NULL,
                              NULL,          NULL};

static void on_collision(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                         entity_t *entity) {
    entity_win(entity);
}