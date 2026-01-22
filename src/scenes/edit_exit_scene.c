#include "scenes/edit_exit_scene.h"
#include "application.h"
#include "display_ui_button.h"
#include "display_ui_text.h"
#include "global_scene_data.h"
#include "scene.h"
#include "scenes/edit_scene.h"
#include "scenes/main_menu_scene.h"
#include "scenes/main_scene.h"
#include "tile_map.h"
#include "utilities.h"
#include <SDL3/SDL_blendmode.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <wchar.h>

static void initialise(void);
static void update(float delta_time);
static void destroy(void);

const scene_t EDIT_EXIT_SCENE = (scene_t){&initialise, &update, &destroy, NULL};

static display_ui_button_t buttons[3] = {
    {DISPLAY_UI_RECTANGLE_LOCATION_TOP, NULL, DISPLAY_UI_VALUE_PIXELS, 0, 32, 1,
     NULL, (SDL_Color){0x20, 0x20, 0x20, 0xff}},
    {DISPLAY_UI_RECTANGLE_LOCATION_CENTRE, NULL, DISPLAY_UI_VALUE_PIXELS, 0, 0,
     1, NULL, (SDL_Color){0x20, 0x20, 0x20, 0xff}},
    {DISPLAY_UI_RECTANGLE_LOCATION_BOTTOM, NULL, DISPLAY_UI_VALUE_PIXELS, 0,
     -32, 1, NULL, (SDL_Color){0x20, 0x20, 0x20, 0xff}}};

static void initialise(void) {
    buttons[0].text_texture = display_ui_text_get_texture(
        "Test Map", (SDL_Color){0xa0, 0xa0, 0xa0, 0xff},
        (SDL_Color){0x40, 0x40, 0x70, 0x80});
    buttons[1].text_texture = display_ui_text_get_texture(
        "Save Map", (SDL_Color){0xa0, 0xa0, 0xa0, 0xff},
        (SDL_Color){0x40, 0x40, 0x70, 0x80});
    buttons[2].text_texture = display_ui_text_get_texture(
        "Main Menu", (SDL_Color){0xa0, 0xa0, 0xa0, 0xff},
        (SDL_Color){0x40, 0x40, 0x70, 0x80});
}

static void update(float delta_time) {
    SDL_FRect button_rectangles[sizeof(buttons) / sizeof(display_ui_button_t)];

    float mouse_x, mouse_y;
    SDL_MouseButtonFlags mouse_button_flags =
        SDL_GetMouseState(&mouse_x, &mouse_y);

    for (size_t i = 0; i < sizeof(buttons) / sizeof(display_ui_button_t); i++) {
        button_rectangles[i] =
            display_ui_button_to_normal_rectangle(buttons + i, NULL);

        if (utilities_point_in_rectangle(button_rectangles + i, mouse_x,
                                         mouse_y)) {
            if ((mouse_button_flags & SDL_BUTTON_LMASK) != 0)
                switch (i) {
                case 0:
                    scene_set(&MAIN_SCENE);
                    SDL_Delay(250);
                    return;
                case 1:
                    tile_map_save(&global_tile_map_read,
                                  GLOBAL_TILE_MAP_FILE_NAME);
                    scene_set(&EDIT_SCENE);
                    SDL_Delay(250);
                    return;
                case 2:
                    scene_set(&MAIN_MENU_SCENE);
                    SDL_Delay(250);
                    return;
                }

            buttons[i].outline_colour = (SDL_Color){0x70, 0x70, 0xa0, 0x80};
        } else
            buttons[i].outline_colour = (SDL_Color){0x40, 0x40, 0x70, 0x80};
    }

    SDL_SetRenderDrawColor(application_renderer, 0x30, 0x30, 0x30, 0xff);
    SDL_RenderClear(application_renderer);

    for (size_t i = 0; i < sizeof(buttons) / sizeof(display_ui_button_t); i++)
        display_ui_button_draw_with_rectangle(buttons + i,
                                              button_rectangles + i);

    SDL_RenderPresent(application_renderer);
}

static void destroy(void) {
    for (size_t i = 0; i < sizeof(buttons) / sizeof(display_ui_button_t); i++)
        SDL_DestroyTexture(buttons[i].text_texture);
}