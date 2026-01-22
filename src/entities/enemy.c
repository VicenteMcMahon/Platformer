#include "entities/enemy.h"
#include "entity.h"
#include "scene.h"
#include "tile.h"
#include "tile_map.h"
#include "utilities.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_stdinc.h>
#include <stdbool.h>
#include <stdint.h>

const float ENEMY_LOOK_AHEAD_DISTANCE_MULTIPLIER = 0.005;

static void on_update(entity_t *enemy, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y);

entity_t *enemy_create(tile_map_t *tile_map, float x, float y, float velocity_x,
                       float velocity_y) {
    return entity_create(tile_map, x, y, velocity_x, velocity_y, &on_update,
                         NULL, NULL, NULL);
}

static void on_update(entity_t *enemy, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y) {
    if (scene_get_current() == NULL || scene_get_current()->get_player == NULL)
        return;

    entity_t *TARGET = *scene_get_current()->get_player();

    if (TARGET->x > enemy->x + enemy->tile_map->header.tile_size &&
        can_move_x_positive)
        enemy->velocity_x += ENTITY_MOVEMENT_SPEED * delta_time;
    else if (TARGET->x < enemy->x - enemy->tile_map->header.tile_size &&
             can_move_x_negative)
        enemy->velocity_x -= ENTITY_MOVEMENT_SPEED * delta_time;

    int64_t from, to;
    SDL_FRect enemy_rectangle, player_rectangle;

    from = enemy->velocity_x > 0
               ? tile_x
               : (tile_x >= -ENEMY_LOOK_AHEAD_DISTANCE_MULTIPLIER *
                                enemy->velocity_x
                      ? tile_x + ENEMY_LOOK_AHEAD_DISTANCE_MULTIPLIER *
                                     enemy->velocity_x
                      : -1);
    to = enemy->velocity_x > 0
             ? tile_x + ENEMY_LOOK_AHEAD_DISTANCE_MULTIPLIER * enemy->velocity_x
             : tile_x;

    // for (int64_t x = from; x < to + 1; x++)
    //     if (can_move_y_negative && !can_move_y_positive &&
    //         (x == -1 ||
    //          tile_map_get_tile(enemy->tile_map, x, tile_y + 1) == 0 ||
    //          (tiles_data[tile_map_get_tile(enemy->tile_map, x, tile_y)]
    //               .tiles_data->can_collide &&
    //           tiles_data[tile_map_get_tile(enemy->tile_map, x, tile_y)]
    //               .tiles_data->can_collide(enemy->tile_map, x, tile_y,
    //               enemy))))
    //         enemy->velocity_y = -ENTITY_JUMP_SPEED * delta_time;

    for (int64_t x = from; x < to + 1; x++)
        if (can_move_y_negative && !can_move_y_positive && x != -1 &&
            tile_can_collide(enemy->tile_map, x, tile_y + 1, enemy))
            enemy->velocity_y = -ENTITY_JUMP_SPEED * delta_time;

    enemy_rectangle =
        (SDL_FRect){enemy->x, enemy->y, enemy->tile_map->header.tile_size,
                    enemy->tile_map->header.tile_size};
    player_rectangle =
        (SDL_FRect){TARGET->x, TARGET->y, TARGET->tile_map->header.tile_size,
                    TARGET->tile_map->header.tile_size};

    if (utilities_rectangles_overlap(&enemy_rectangle, &player_rectangle))
        entity_kill(TARGET);
}