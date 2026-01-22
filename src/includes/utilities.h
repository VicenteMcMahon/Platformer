#pragma once
#include <SDL3/SDL_rect.h>
#include <stdbool.h>

bool utilities_point_in_rectangle(SDL_FRect *rectangle, float x, float y);

bool utilities_rectangles_overlap(SDL_FRect *rectangle1, SDL_FRect *rectangle2);