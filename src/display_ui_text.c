#include "display_ui_text.h"
#include "application.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stddef.h>

SDL_Texture *display_ui_text_get_texture(const char *text,
                                         SDL_Color foreground_colour,
                                         SDL_Color background_colour) {
    SDL_Surface *surface =
        TTF_RenderText_Shaded(application_font, text, strlen(text),
                              foreground_colour, background_colour);

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(application_renderer, surface);

    SDL_DestroySurface(surface);

    return texture;
}

void display_ui_text_fill_at_position(SDL_Texture *texture, float x, float y,
                                      float scale) {
    SDL_FRect rectangle = {x, y, texture->w * scale, texture->h * scale};

    SDL_RenderTexture(application_renderer, texture, NULL, &rectangle);
}