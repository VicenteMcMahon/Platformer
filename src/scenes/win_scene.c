#include "scenes/win_scene.h"
#include "application.h"
#include "camera.h"
#include "display.h"
#include "scene.h"
#include "scenes/main_menu_scene.h"
#include <SDL3/SDL_blendmode.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <wchar.h>

static void initialise(void);
static void update(float delta_time);
static void destroy(void);

const scene_t WIN_SCENE = (scene_t){&initialise, &update, &destroy, NULL};

static SDL_BlendMode original_blend_mode;

static void initialise(void) {
    SDL_GetRenderDrawBlendMode(application_renderer, &original_blend_mode);
    SDL_SetRenderDrawBlendMode(application_renderer, SDL_BLENDMODE_BLEND);

    camera_set_current(NULL);
}

static void update(float delta_time) {
    int window_width, window_height;

    if (!SDL_GetWindowSize(application_window, &window_width, &window_height))
        window_width = window_height = 1024;

    SDL_FRect rectangle = {0, 0, window_width, window_height};

    display_fill_rectangle(rectangle, (SDL_Color){0x30, 0xa0, 0x30, 0x70});

    SDL_RenderPresent(application_renderer);

    SDL_Delay(1000);
    scene_set(&MAIN_MENU_SCENE);
}

static void destroy(void) {
    SDL_SetRenderDrawBlendMode(application_renderer, original_blend_mode);
}