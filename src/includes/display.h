#pragma once
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>

void display_draw_rectangle(SDL_FRect rectangle, SDL_Color colour);

void display_fill_rectangle(SDL_FRect rectangle, SDL_Color colour);

void display_fill_and_draw_rectangle(SDL_FRect rectangle, SDL_Color colour_fill,
                                     SDL_Color colour_draw);