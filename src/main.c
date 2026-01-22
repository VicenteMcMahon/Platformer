#include "main.h"
#include "application.h"
#include "scene.h"
#include "scenes/main_menu_scene.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <stdbool.h>
#include <stdlib.h>

bool game_running = true;

int main(void) {
    if (application_error_starting)
        return 1;

    SDL_Event event;

    scene_set(&MAIN_MENU_SCENE);

    Uint64 last_time = SDL_GetPerformanceCounter();

    while (game_running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                scene_set(NULL);
            default:
                break;
            }
        }

        Uint64 current_time = SDL_GetPerformanceCounter();
        float delta_time =
            (float)(current_time - last_time) / SDL_GetPerformanceFrequency();

        last_time = current_time;

        scene_update(delta_time);

        SDL_Delay(16);
    }

    return 0;
}