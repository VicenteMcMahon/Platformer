#pragma once
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdint.h>

SDL_Texture *display_ui_text_get_texture(const char *text,
                                         SDL_Color foreground_colour,
                                         SDL_Color background_colour);

void display_ui_text_fill_at_position(SDL_Texture *texture, float x, float y,
                                      float scale);