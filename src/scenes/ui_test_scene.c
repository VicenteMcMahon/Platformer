#include "scenes/ui_test_scene.h"
#include "application.h"
#include "display_ui.h"
#include "scene.h"
#include <SDL3/SDL_render.h>
#include <wchar.h>

static void initialise(void);
static void update(float delta_time);
static void destroy(void);

const scene_t UI_TEST_SCENE = (scene_t){&initialise, &update, &destroy, NULL};

static const display_ui_rectangle_t RECTANGLE = {
    DISPLAY_UI_RECTANGLE_LOCATION_TOP_LEFT,
    NULL,
    DISPLAY_UI_VALUE_FRACTION,
    DISPLAY_UI_VALUE_FRACTION,
    .25,
    .25,
    .5,
    .25};

static void initialise(void) {}

static void update(float delta_time) {
    SDL_SetRenderDrawColor(application_renderer, 0x30, 0x30, 0x30, 0xff);
    SDL_RenderClear(application_renderer);

    display_ui_fill_ui_rectangle(&RECTANGLE, (SDL_Color){0xee, 0xee, 0xee},
                                 NULL);

    SDL_RenderPresent(application_renderer);
}

static void destroy(void) {}