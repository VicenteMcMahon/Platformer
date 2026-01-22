#include "utilities.h"
#include <SDL3/SDL_rect.h>
#include <stdbool.h>

bool utilities_point_in_rectangle(SDL_FRect *rectangle, float x, float y) {
    if (x > rectangle->x && x < rectangle->x + rectangle->w &&
        y > rectangle->y && y < rectangle->y + rectangle->h)
        return true;

    return false;
}

bool utilities_rectangles_overlap(SDL_FRect *rectangle1,
                                  SDL_FRect *rectangle2) {
    float double_delta_x =
        2 * (rectangle1->x - rectangle2->x) + rectangle1->w - rectangle2->w;
    float double_delta_y =
        2 * (rectangle1->y - rectangle2->y) + rectangle1->h - rectangle2->h;

    if ((double_delta_x >= 0 ? double_delta_x : -double_delta_x) <=
            rectangle1->w + rectangle2->w &&
        (double_delta_y >= 0 ? double_delta_y : -double_delta_y) <=
            rectangle1->h + rectangle2->h)
        return true;

    return false;
}