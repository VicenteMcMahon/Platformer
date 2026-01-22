#pragma once
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>

typedef enum display_ui_anchor_location {
    DISPLAY_UI_RECTANGLE_LOCATION_TOP_LEFT = 0,
    DISPLAY_UI_RECTANGLE_LOCATION_TOP = 1,
    DISPLAY_UI_RECTANGLE_LOCATION_TOP_RIGHT = 2,
    DISPLAY_UI_RECTANGLE_LOCATION_CENTRE_LEFT = 3,
    DISPLAY_UI_RECTANGLE_LOCATION_CENTRE = 4,
    DISPLAY_UI_RECTANGLE_LOCATION_CENTRE_RIGHT = 5,
    DISPLAY_UI_RECTANGLE_LOCATION_BOTTOM_LEFT = 6,
    DISPLAY_UI_RECTANGLE_LOCATION_BOTTOM = 7,
    DISPLAY_UI_RECTANGLE_LOCATION_BOTTOM_RIGHT = 8,
} display_ui_anchor_location_t;

typedef enum display_ui_value_type {
    DISPLAY_UI_VALUE_PIXELS,
    DISPLAY_UI_VALUE_FRACTION
} display_ui_value_type_t;

typedef struct display_ui_rectangle {
    display_ui_anchor_location_t anchor;
    const struct display_ui_rectangle *anchored_to;
    display_ui_value_type_t offset_type;
    display_ui_value_type_t scale_type;
    float offset_x, offset_y, width, height;
} display_ui_rectangle_t;

SDL_FRect
display_ui_to_normal_rectangle(const display_ui_rectangle_t *rectangle,
                               const SDL_FRect *anchored_rectangle);

void display_ui_draw_ui_rectangle(const display_ui_rectangle_t *rectangle,
                                  SDL_Color colour,
                                  const SDL_FRect *anchored_rectangle);

void display_ui_fill_ui_rectangle(const display_ui_rectangle_t *rectangle,
                                  SDL_Color colour,
                                  const SDL_FRect *anchored_rectangle);

void display_ui_fill_and_draw_ui_rectangle(
    const display_ui_rectangle_t *rectangle, SDL_Color colour_fill,
    SDL_Color colour_draw, const SDL_FRect *anchored_rectangle);

void display_ui_draw_rectangle(const SDL_FRect *rectangle, SDL_Color colour);

void display_ui_fill_rectangle(const SDL_FRect *rectangle, SDL_Color colour);

void display_ui_fill_and_draw_rectangle(const SDL_FRect *rectangle,
                                        SDL_Color colour_fill,
                                        SDL_Color colour_draw);