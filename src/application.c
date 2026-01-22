#include "application.h"
#include "tile.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

SDL_Window *application_window;
SDL_Renderer *application_renderer;
TTF_Font *application_font;
bool application_error_starting = true;

static void __attribute__((constructor)) application_start(void) {
    if (!SDL_Init(SDL_INIT_VIDEO) || !TTF_Init())
        return;

    if (!SDL_CreateWindowAndRenderer(
            "Platformer", 1024, 1024,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED, &application_window,
            &application_renderer))
        return;

    application_font =
        TTF_OpenFont(APPLICATION_FONT_FILE, APPLICATION_FONT_SIZE);

    application_error_starting = false;

    tile_start();
}

static void __attribute__((destructor)) application_end(void) {
    tile_end();

    TTF_CloseFont(application_font);
    SDL_DestroyRenderer(application_renderer);
    SDL_DestroyWindow(application_window);

    TTF_Quit();
    SDL_Quit();
}