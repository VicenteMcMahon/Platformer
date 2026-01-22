#include "display_ui_button.h"
#include "display_ui.h"
#include "display_ui_text.h"
#include <SDL3/SDL_rect.h>

SDL_FRect
display_ui_button_to_normal_rectangle(const display_ui_button_t *button,
                                      const SDL_FRect *anchored_rectangle) {
    display_ui_rectangle_t ui_rectangle =
        display_ui_button_to_ui_rectangle(button);

    return display_ui_to_normal_rectangle(&ui_rectangle, anchored_rectangle);
}

display_ui_rectangle_t
display_ui_button_to_ui_rectangle(const display_ui_button_t *button) {
    return (display_ui_rectangle_t){button->anchor,
                                    button->anchored_to,
                                    button->offset_type,
                                    DISPLAY_UI_VALUE_PIXELS,
                                    button->offset_x,
                                    button->offset_y,
                                    button->text_texture->w * button->scale,
                                    button->text_texture->h * button->scale};
}

void display_ui_button_draw_with_rectangle(const display_ui_button_t *button,
                                           const SDL_FRect *rectangle) {
    // display_ui_fill_and_draw_rectangle(&rectangle, button->background_colour,
    //    button->outline_colour);

    display_ui_text_fill_at_position(button->text_texture, rectangle->x,
                                     rectangle->y, button->scale);

    display_ui_draw_rectangle(rectangle, button->outline_colour);
}

void display_ui_button_draw(const display_ui_button_t *button,
                            const SDL_FRect *anchored_rectangle) {
    SDL_FRect rectangle =
        display_ui_button_to_normal_rectangle(button, anchored_rectangle);

    display_ui_button_draw_with_rectangle(button, &rectangle);
}