#include "scenes/main_scene.h"
#include "application.h"
#include "camera.h"
// #include "entities/player.h"
#include "entity.h"
#include "global_scene_data.h"
#include "scene.h"
#include "scenes/main_menu_scene.h"
#include "tile_map.h"
#include <SDL3/SDL_render.h>
#include <stdio.h>

static void initialise(void);
static void update(float delta_time);
static void destroy(void);
static entity_t **get_player(void);

static camera_position_t get_camera_position(void);

const scene_t MAIN_SCENE =
    (scene_t){&initialise, &update, &destroy, &get_player};

static tile_map_t tile_map;

static float time_since_tile_map_update;

static camera_t camera = {&get_camera_position};

static SDL_BlendMode original_blend_mode;

static entity_t *player;

static void initialise(void) {
    SDL_GetRenderDrawBlendMode(application_renderer, &original_blend_mode);
    SDL_SetRenderDrawBlendMode(application_renderer, SDL_BLENDMODE_BLEND);

    // player = player_create(&tile_map, 0, 0, 0, 0);

    tile_map_copy(&tile_map, &global_tile_map_read);
    camera_set_current(&camera);

    tile_map_load_tiles(&tile_map);

    time_since_tile_map_update = 0;
    entity_time_since_start = 0;
}

static void update(float delta_time) {
    entity_time_since_start += delta_time;

    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_ESCAPE]) {
        scene_set(&MAIN_MENU_SCENE);
        return;
    }

    time_since_tile_map_update += delta_time;
    if (time_since_tile_map_update > tile_map.header.update_time) {
        tile_map_update(&tile_map);
        time_since_tile_map_update = 0;
    }

    entity_update_all(delta_time);

    SDL_SetRenderDrawColor(application_renderer, 0x70, 0x70, 0x70, 0xff);
    SDL_RenderClear(application_renderer);

    tile_map_draw(&tile_map, 0, -1, -1);

    entity_draw_all();

    SDL_RenderPresent(application_renderer);
}

static void destroy(void) {
    entity_kill_all();

    tile_map_destroy(&tile_map);
    SDL_SetRenderDrawBlendMode(application_renderer, original_blend_mode);

    camera_set_current(NULL);
}

static entity_t **get_player(void) { return &player; }

static camera_position_t get_camera_position(void) {
    int window_width, window_height;

    if (!SDL_GetWindowSize(application_window, &window_width, &window_height))
        window_width = window_height = 1024;

    return (camera_position_t){
        player->x + (tile_map.header.tile_size - window_width) / 2,
        player->y + (tile_map.header.tile_size - window_height) / 2};
}