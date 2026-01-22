#include "entities/player.h"
#include "entity.h"
#include "global_scene_data.h"
#include "scene.h"
#include "scenes/loose_scene.h"
#include "scenes/win_scene.h"
#include <SDL3/SDL_scancode.h>
#include <stdbool.h>

static void on_update(entity_t *player, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y);

static void on_death(entity_t *player, bool real);
static void on_win(entity_t *player);

entity_t *player_create(tile_map_t *tile_map, float x, float y,
                        float velocity_x, float velocity_y) {
    return entity_create(tile_map, x, y, velocity_x, velocity_y, &on_update,
                         &on_death, &on_win, NULL);
}

static void on_update(entity_t *player, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y) {
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_SPACE] && can_move_y_negative &&
        !can_move_y_positive)
        player->velocity_y = -ENTITY_JUMP_SPEED * delta_time;
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_A] && can_move_x_negative)
        player->velocity_x -= ENTITY_MOVEMENT_SPEED * delta_time;
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_D] && can_move_x_positive)
        player->velocity_x += ENTITY_MOVEMENT_SPEED * delta_time;
}

static void on_death(entity_t *player, bool real) {
    if (real)
        scene_set(&LOOSE_SCENE);
}

static void on_win(entity_t *player) { scene_set(&WIN_SCENE); }