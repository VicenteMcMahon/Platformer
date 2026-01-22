#pragma once
#include "entity.h"

typedef struct scene {
    void (*initialise)(void);

    void (*update)(float delta_time);

    void (*destroy)(void);

    entity_t **(*get_player)(void);
} scene_t;

void scene_set(const scene_t *scene);

const scene_t *scene_get_current(void);

void scene_update(float delta_time);