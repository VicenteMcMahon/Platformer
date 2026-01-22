#include "display_ui.h"
#include "application.h"
#include "camera.h"
#include "display.h"
#include <SDL3/SDL_rect.h>

SDL_FRect
display_ui_to_normal_rectangle(const display_ui_rectangle_t *rectangle,
                               const SDL_FRect *anchored_rectangle) {
    int window_width, window_height;

    if (!SDL_GetWindowSize(application_window, &window_width, &window_height))
        window_width = window_height = 1024;

    SDL_FRect anchor =
        anchored_rectangle == NULL
            ? rectangle->anchored_to == NULL
                  ? (SDL_FRect){0, 0, window_width, window_height}
                  : display_ui_to_normal_rectangle(rectangle->anchored_to, NULL)
            : *anchored_rectangle;

    // float real_offset_x = rectangle->offset_type ==
    // DISPLAY_UI_VALUE_PIXELS
    //                           ? rectangle->offset_x
    //                           : rectangle->offset_x * outer_width;
    // float real_offset_y = rectangle->offset_type ==
    // DISPLAY_UI_VALUE_PIXELS
    //                           ? rectangle->offset_y
    //                           : rectangle->offset_y * outer_height;

    // float real_width = rectangle->scale_type == DISPLAY_UI_VALUE_PIXELS
    //                        ? rectangle->width
    //                        : rectangle->width * outer_width;
    // float real_height = rectangle->scale_type == DISPLAY_UI_VALUE_PIXELS
    //                         ? rectangle->height
    //                         : rectangle->height * outer_height;

    // float real_position_x =
    //     ((rectangle->anchor % 3) * ((float)outer_width - real_width)) / 2
    //     + real_offset_x;

    // const int HEIGHT_VALUE =
    //     (int)rectangle->anchor / 3; // Here to remove clang warning.

    // float real_position_y =
    //     ((HEIGHT_VALUE) * ((float)outer_height - real_height)) / 2 +
    //     real_offset_y;

    float real_offset_x = (rectangle->offset_type == DISPLAY_UI_VALUE_PIXELS
                               ? rectangle->offset_x
                               : rectangle->offset_x * anchor.w) +
                          anchor.x;
    float real_offset_y = (rectangle->offset_type == DISPLAY_UI_VALUE_PIXELS
                               ? rectangle->offset_y
                               : rectangle->offset_y * anchor.h) +
                          anchor.y;

    float real_width = rectangle->scale_type == DISPLAY_UI_VALUE_PIXELS
                           ? rectangle->width
                           : rectangle->width * anchor.w;
    float real_height = rectangle->scale_type == DISPLAY_UI_VALUE_PIXELS
                            ? rectangle->height
                            : rectangle->height * anchor.h;

    float real_position_x =
        ((rectangle->anchor % 3) * ((float)anchor.w - real_width)) / 2 +
        real_offset_x;

    const int HEIGHT_VALUE =
        (int)rectangle->anchor / 3; // Here to remove clang warning.

    float real_position_y =
        ((HEIGHT_VALUE) * ((float)anchor.h - real_height)) / 2 + real_offset_y;

    return (SDL_FRect){real_position_x, real_position_y, real_width,
                       real_height};
}

void display_ui_draw_rectangle(const SDL_FRect *rectangle, SDL_Color colour) {
    const camera_t *current_camera = camera_get_current();
    camera_set_current(NULL);

    display_draw_rectangle(*rectangle, colour);

    camera_set_current(current_camera);
}

void display_ui_fill_rectangle(const SDL_FRect *rectangle, SDL_Color colour) {
    const camera_t *current_camera = camera_get_current();
    camera_set_current(NULL);

    display_fill_rectangle(*rectangle, colour);

    camera_set_current(current_camera);
}

void display_ui_fill_and_draw_rectangle(const SDL_FRect *rectangle,
                                        SDL_Color colour_fill,
                                        SDL_Color colour_draw) {

    const camera_t *current_camera = camera_get_current();
    camera_set_current(NULL);

    display_fill_and_draw_rectangle(*rectangle, colour_fill, colour_draw);

    camera_set_current(current_camera);
}

void display_ui_draw_ui_rectangle(const display_ui_rectangle_t *rectangle,
                                  SDL_Color colour,
                                  const SDL_FRect *anchored_rectangle) {
    SDL_FRect converted_rectangle =
        display_ui_to_normal_rectangle(rectangle, anchored_rectangle);
    display_ui_draw_rectangle(&converted_rectangle, colour);
}

void display_ui_fill_ui_rectangle(const display_ui_rectangle_t *rectangle,
                                  SDL_Color colour,
                                  const SDL_FRect *anchored_rectangle) {
    SDL_FRect converted_rectangle =
        display_ui_to_normal_rectangle(rectangle, anchored_rectangle);
    display_ui_fill_rectangle(&converted_rectangle, colour);
}

void display_ui_fill_and_draw_ui_rectangle(
    const display_ui_rectangle_t *rectangle, SDL_Color colour_fill,
    SDL_Color colour_draw, const SDL_FRect *anchored_rectangle) {
    SDL_FRect converted_rectangle =
        display_ui_to_normal_rectangle(rectangle, anchored_rectangle);
    display_ui_fill_and_draw_rectangle(&converted_rectangle, colour_fill,
                                       colour_draw);
}