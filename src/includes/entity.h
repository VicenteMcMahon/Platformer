#pragma once
#include "tile_map.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct entity {
    tile_map_t *tile_map;
    float x, y, velocity_x, velocity_y;
    void (*on_update)(struct entity *entity, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y);
    void (*on_death)(struct entity *entity, bool real);
    void (*on_win)(struct entity *entity);
    void *data;
} entity_t;

extern const float ENTITY_GRAVITY;
extern const float ENTITY_FRACTION_REMAINING;
extern const float ENTITY_MOVEMENT_SPEED;
extern const float ENTITY_JUMP_SPEED;
extern float entity_time_since_start;

entity_t *entity_create(
    tile_map_t *tile_map, float x, float y, float velocity_x, float velocity_y,
    void (*on_update)(struct entity *entity, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y),
    void (*on_death)(struct entity *entity, bool real),
    void (*on_win)(struct entity *entity), void *data);

void entity_update_all(float delta_time);
void entity_draw_all(void);

void entity_kill(entity_t *entity);
void entity_win(entity_t *entity);

void entity_kill_all(void);