#pragma once
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3_ttf/SDL_ttf.h>

#define APPLICATION_FONT_FILE                                                  \
    "./fonts/OpenSans/OpenSans-VariableFont_wdth,wght.ttf"
#define APPLICATION_FONT_SIZE 144.

extern SDL_Window *application_window;
extern SDL_Renderer *application_renderer;
extern TTF_Font *application_font;
extern bool application_error_starting;