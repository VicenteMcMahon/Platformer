#include "scene.h"
#include "main.h"
#include <stdbool.h>
#include <unistd.h>

static const scene_t *current_scene = NULL;
static const scene_t *next_scene = NULL;

void scene_set(const scene_t *scene) { next_scene = scene; }

const scene_t *scene_get_current(void) { return current_scene; }

void scene_update(float delta_time) {
    if (current_scene != NULL)
        current_scene->update(delta_time);

    if (next_scene == current_scene)
        return;

    if (current_scene != NULL)
        current_scene->destroy();

    current_scene = next_scene;

    if (current_scene == NULL)
        game_running = false;
    else
        current_scene->initialise();
}

// static void __attribute__((destructor)) scene_destroy(void) {
//     if (current_scene != NULL) {
//         const scene_t *temporary = current_scene;
//         current_scene = NULL;
//         current_scene->destroy();
//     }
// }