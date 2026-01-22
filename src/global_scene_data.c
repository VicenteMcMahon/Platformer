#include "global_scene_data.h"
#include "tile_map.h"
#include <SDL3/SDL_keyboard.h>
#include <stddef.h>

tile_map_t global_tile_map_read;

static const size_t DEFAULT_WIDTH = 128;
static const size_t DEFAULT_HEIGHT = 128;
const char *GLOBAL_TILE_MAP_FILE_NAME = "./tile_map.tmf";

const bool *GLOBAL_KEYBOARD_STATE;
int global_number_of_keys;

static void __attribute__((constructor)) global_scene_data_start(void) {
    GLOBAL_KEYBOARD_STATE = SDL_GetKeyboardState(&global_number_of_keys);

    if (!tile_map_load(&global_tile_map_read, GLOBAL_TILE_MAP_FILE_NAME))
        tile_map_create_default(&global_tile_map_read, DEFAULT_WIDTH,
                                DEFAULT_HEIGHT, 0);
}

static void __attribute__((destructor)) global_scene_data_end(void) {
    tile_map_destroy(&global_tile_map_read);
}