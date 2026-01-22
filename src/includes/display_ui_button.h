#pragma once
#include "display_ui.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

typedef struct display_ui_button {
    display_ui_anchor_location_t anchor;
    const struct display_ui_rectangle *anchored_to;

    display_ui_value_type_t offset_type;
    float offset_x, offset_y;
    float scale;

    SDL_Texture *text_texture;
    // SDL_Color background_colour;
    SDL_Color outline_colour;
} display_ui_button_t;

SDL_FRect
display_ui_button_to_normal_rectangle(const display_ui_button_t *button,
                                      const SDL_FRect *anchored_rectangle);

display_ui_rectangle_t
display_ui_button_to_ui_rectangle(const display_ui_button_t *button);

void display_ui_button_draw(const display_ui_button_t *button,
                            const SDL_FRect *anchored_rectangle);

void display_ui_button_draw_with_rectangle(const display_ui_button_t *button,
                                           const SDL_FRect *rectangle);