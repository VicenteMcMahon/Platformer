#include "scenes/edit_scene.h"
#include "application.h"
#include "camera.h"
#include "display_ui.h"
#include "display_ui_text.h"
#include "global_scene_data.h"
#include "scene.h"
#include "scenes/edit_exit_scene.h"
#include "tile.h"
#include "tile_map.h"
#include "utilities.h"
#include <SDL3/SDL_blendmode.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static void initialise(void);
static void update(float delta_time);
static void destroy(void);

static camera_position_t get_camera_position(void);

const scene_t EDIT_SCENE = (scene_t){&initialise, &update, &destroy, NULL};

static tile_map_t tile_map;

static camera_t camera = {&get_camera_position};

static tile_t selected_tile = 1;

static float camera_move_speed = 512;

static camera_position_t camera_position = {0, 0};

static SDL_BlendMode original_blend_mode;

static const display_ui_rectangle_t INVENTORY_UI_RECTANGLE = {
    DISPLAY_UI_RECTANGLE_LOCATION_BOTTOM,
    NULL,
    DISPLAY_UI_VALUE_PIXELS,
    DISPLAY_UI_VALUE_FRACTION,
    0,
    -32,
    .75,
    .125};

static void initialise(void) {
    SDL_GetRenderDrawBlendMode(application_renderer, &original_blend_mode);
    SDL_SetRenderDrawBlendMode(application_renderer, SDL_BLENDMODE_BLEND);

    tile_map_copy(&tile_map, &global_tile_map_read);

    camera_set_current(&camera);
}

static void update(float delta_time) {
    tile_t current_tile;

    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_ESCAPE]) {
        scene_set(&EDIT_EXIT_SCENE);
        return;
    }

    SDL_FRect inventory_rectangle =
        display_ui_to_normal_rectangle(&INVENTORY_UI_RECTANGLE, NULL);

    SDL_FRect inventory_rectangles[TILES_NUMBER_OF_TILES - 1];

    for (size_t i = 1; i < TILES_NUMBER_OF_TILES; i++) {
        display_ui_rectangle_t temporary = {
            DISPLAY_UI_RECTANGLE_LOCATION_CENTRE,
            &INVENTORY_UI_RECTANGLE,
            DISPLAY_UI_VALUE_FRACTION,
            DISPLAY_UI_VALUE_FRACTION,
            (float)i / (TILES_NUMBER_OF_TILES)-.5,
            0,
            (float).5 / (TILES_NUMBER_OF_TILES + 1),
            .5};

        inventory_rectangles[i - 1] =
            display_ui_to_normal_rectangle(&temporary, &inventory_rectangle);
    }

    float mouse_x, mouse_y;
    SDL_MouseButtonFlags mouse_button_flags =
        SDL_GetMouseState(&mouse_x, &mouse_y);

    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_W])
        camera_position.y -= delta_time * camera_move_speed;
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_S])
        camera_position.y += delta_time * camera_move_speed;
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_A])
        camera_position.x -= delta_time * camera_move_speed;
    if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_D])
        camera_position.x += delta_time * camera_move_speed;

    // if (GLOBAL_KEYBOARD_STATE[SDL_SCANCODE_TAB]) {
    //     if (selected_tile == TILES_NUMBER_OF_TILES)
    //         selected_tile = 1;
    //     else
    //         selected_tile++;
    // }

    bool mouse_over_inventory =
        utilities_point_in_rectangle(&inventory_rectangle, mouse_x, mouse_y);

    uint64_t tile_x, tile_y;
    {
        float x, y;
        const camera_t *camera = camera_get_current();

        if (camera == NULL) {
            x = mouse_x - tile_map.header.position_x;
            y = mouse_y - tile_map.header.position_y;
        } else {
            x = mouse_x + camera_position.x - tile_map.header.position_x;
            y = mouse_y + camera_position.y - tile_map.header.position_y;
        }

        tile_x =
            (x < 0 || y < 0) ? -1 : (uint64_t)(x / tile_map.header.tile_size);
        tile_y =
            (x < 0 || y < 0) ? -1 : (uint64_t)(y / tile_map.header.tile_size);
    }

    if ((mouse_button_flags & SDL_BUTTON_LMASK) != 0 && mouse_over_inventory) {
        for (size_t i = 1; i < TILES_NUMBER_OF_TILES; i++)
            if (utilities_point_in_rectangle(inventory_rectangles + i - 1,
                                             mouse_x, mouse_y)) {
                selected_tile = i;
                break;
            }
    } else if ((mouse_button_flags & SDL_BUTTON_LMASK) != 0) {
        if (tile_x == -1 && tile_y == -1)
            goto finish;

        tile_map_update_tile_if_air(&tile_map, tile_x, tile_y, selected_tile,
                                    false);
    } else if ((mouse_button_flags & SDL_BUTTON_RMASK) != 0 &&
               !mouse_over_inventory) {
        if (tile_x == -1 && tile_y == -1)
            goto finish;

        tile_map_update_tile(&tile_map, tile_x, tile_y, 0, false);
    }

finish:
    current_tile = tile_map_get_tile(&tile_map, tile_x, tile_y);

    SDL_SetRenderDrawColor(application_renderer, 0x70, 0x70, 0x70, 0xff);
    SDL_RenderClear(application_renderer);

    bool draw_with_selected_tile = false;
    tile_t selected_tile_highlight = current_tile;
    if (!mouse_over_inventory && current_tile == 0 &&
        current_tile < TILES_NUMBER_OF_TILES) {
        if (tile_can_place(&tile_map, selected_tile_highlight, tile_x,
                           tile_y)) {
            selected_tile_highlight =
                (mouse_button_flags & SDL_BUTTON_RMASK) == 0 ? selected_tile
                                                             : 0;
            draw_with_selected_tile = true;
        } else
            selected_tile_highlight = 0;
    } else
        selected_tile_highlight =
            (mouse_button_flags & SDL_BUTTON_RMASK) == 0 ? selected_tile : 0;

    if (draw_with_selected_tile)
        tile_map_draw(&tile_map, selected_tile_highlight, tile_x, tile_y);
    else
        tile_map_draw(&tile_map, 0, -1, -1);

    display_ui_fill_and_draw_rectangle(&inventory_rectangle,
                                       (SDL_Color){0x50, 0x50, 0x50, 0xaa},
                                       (SDL_Color){0x10, 0x10, 0x10, 0xaa});

    for (size_t i = 1; i < TILES_NUMBER_OF_TILES; i++) {
        SDL_Color outline_colour = selected_tile == i
                                       ? (SDL_Color){0xff, 0xff, 0xff, 0xff}
                                       : (SDL_Color){0x10, 0x10, 0x10, 0xff};
        display_ui_fill_and_draw_rectangle(inventory_rectangles + i - 1,
                                           tile_get_colour(i), outline_colour);
    }

    if (!mouse_over_inventory) {
        if (current_tile != 0)
            display_ui_text_fill_at_position(
                tile_get_name_text_texture(current_tile), mouse_x + 24,
                mouse_y - 24, .125);
    } else {
        for (size_t i = 1; i < TILES_NUMBER_OF_TILES; i++)
            if (utilities_point_in_rectangle(inventory_rectangles + i - 1,
                                             mouse_x, mouse_y)) {
                display_ui_text_fill_at_position(tile_get_name_text_texture(i),
                                                 mouse_x + 24, mouse_y - 24,
                                                 .125);
                break;
            }
    }

    SDL_RenderPresent(application_renderer);
}

static void destroy(void) {
    // tile_map_save(&tile_map, GLOBAL_TILE_MAP_FILE_NAME);

    if (scene_get_current() == NULL) {
        tile_map_destroy(&tile_map);

        return;
    } else {
        tile_map_destroy(&global_tile_map_read);

        global_tile_map_read = tile_map;

        tile_map.tiles = NULL;
    }

    SDL_SetRenderDrawBlendMode(application_renderer, original_blend_mode);

    camera_set_current(NULL);
}

static camera_position_t get_camera_position(void) { return camera_position; }