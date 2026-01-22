#include "camera.h"
#include <wchar.h>

static const camera_t *current_camera = NULL;

const camera_t *camera_get_current(void) { return current_camera; }

camera_position_t camera_get_current_position(void) {
    const camera_t *current_camera = camera_get_current();

    if (!current_camera)
        return (camera_position_t){0, 0};

    return current_camera->get_position();
}

void camera_set_current(const camera_t *camera) { current_camera = camera; }