#include "display.h"
#include "application.h"
#include "camera.h"
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

void display_draw_rectangle(SDL_FRect rectangle, SDL_Color colour) {
    SDL_SetRenderDrawColor(application_renderer, colour.r, colour.g, colour.b,
                           colour.a);

    camera_position_t current_camera_position = camera_get_current_position();

    // if ((current_camera_position = camera_get_current_position()) == NULL) {
    //     SDL_RenderRect(application_renderer, &rectangle);
    //     return;
    // }

    SDL_FRect local_rectangle = {rectangle.x - current_camera_position.x,
                                 rectangle.y - current_camera_position.y,
                                 rectangle.w, rectangle.h};

    SDL_RenderRect(application_renderer, &local_rectangle);
}

void display_fill_rectangle(SDL_FRect rectangle, SDL_Color colour) {
    SDL_SetRenderDrawColor(application_renderer, colour.r, colour.g, colour.b,
                           colour.a);

    camera_position_t current_camera_position = camera_get_current_position();

    // if ((current_camera_position = camera_get_current()) == NULL) {
    //     SDL_RenderFillRect(application_renderer, &rectangle);
    //     return;
    // }

    SDL_FRect local_rectangle = {rectangle.x - current_camera_position.x,
                                 rectangle.y - current_camera_position.y,
                                 rectangle.w, rectangle.h};

    SDL_RenderFillRect(application_renderer, &local_rectangle);
}

void display_fill_and_draw_rectangle(SDL_FRect rectangle, SDL_Color colour_fill,
                                     SDL_Color colour_draw) {
    SDL_SetRenderDrawColor(application_renderer, colour_fill.r, colour_fill.g,
                           colour_fill.b, colour_fill.a);

    camera_position_t current_camera_position = camera_get_current_position();

    // if ((current_camera_position = camera_get_current()) == NULL) {
    //     SDL_RenderFillRect(application_renderer, &rectangle);

    //     SDL_SetRenderDrawColor(application_renderer, colour_draw.r,
    //                            colour_draw.g, colour_draw.b, colour_draw.a);
    //     SDL_RenderRect(application_renderer, &rectangle);

    //     return;
    // }

    SDL_FRect local_rectangle = {rectangle.x - current_camera_position.x,
                                 rectangle.y - current_camera_position.y,
                                 rectangle.w, rectangle.h};

    SDL_RenderFillRect(application_renderer, &local_rectangle);

    SDL_SetRenderDrawColor(application_renderer, colour_draw.r, colour_draw.g,
                           colour_draw.b, colour_draw.a);
    SDL_RenderRect(application_renderer, &local_rectangle);
}