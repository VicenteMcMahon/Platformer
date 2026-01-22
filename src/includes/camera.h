#pragma once

typedef struct camera_position {
    float x;
    float y;
} camera_position_t;

typedef struct camera {
    camera_position_t (*get_position)(void);
} camera_t;

const camera_t *camera_get_current(void);

camera_position_t camera_get_current_position(void);

void camera_set_current(const camera_t *camera);