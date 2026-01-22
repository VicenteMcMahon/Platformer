#include "entity.h"
#include "display.h"
#include "entity.h"
#include "scene.h"
#include "scenes/main_scene.h"
#include "tile.h"
#include "tile_map.h"
#include "utilities.h"
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_stdinc.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

const float ENTITY_GRAVITY = 1024;
const float ENTITY_FRACTION_REMAINING = 0.125;
const float ENTITY_MOVEMENT_SPEED = 1024;
const float ENTITY_JUMP_SPEED = 36864;
static const float ENTITY_UPDATE_DELAY =
    .5f; // This delay is to prevent a bug of jumping when the game starts
         // leading to the entity going out of bounds.

#define COLLISION_UP                                                           \
    entity->y = tile_rectangle.y + tile_rectangle.h;                           \
    entity->velocity_y = 0;                                                    \
    can_move_y_negative = false;
#define COLLISION_DOWN                                                         \
    entity->y = tile_rectangle.y - tile_rectangle.h;                           \
    entity->velocity_y = 0;                                                    \
    can_move_y_positive = false;
#define COLLISION_LEFT                                                         \
    entity->x = tile_rectangle.x + tile_rectangle.w;                           \
    entity->velocity_x = 0;                                                    \
    can_move_x_negative = false;
#define COLLISION_RIGHT                                                        \
    entity->x = tile_rectangle.x - tile_rectangle.w;                           \
    entity->velocity_x = 0;                                                    \
    can_move_x_positive = false;

float entity_time_since_start = 0;

static void draw_entity(const entity_t *entity) {
    display_fill_rectangle((SDL_FRect){entity->x, entity->y,
                                       entity->tile_map->header.tile_size,
                                       entity->tile_map->header.tile_size},
                           (SDL_Color){0xe0, 0xe0, 0xe0, 0xff});
}

static void update_entity(entity_t *entity, float delta_time) {
    uint64_t tile_x = (2 * (entity->x - entity->tile_map->header.position_x) /
                           entity->tile_map->header.tile_size +
                       1) /
                      2;
    uint64_t tile_y = (2 * (entity->y - entity->tile_map->header.position_y) /
                           entity->tile_map->header.tile_size +
                       1) /
                      2;

    SDL_FRect entity_rectangle = {entity->x, entity->y,
                                  entity->tile_map->header.tile_size,
                                  entity->tile_map->header.tile_size};
    SDL_FRect tile_rectangle = {0, 0, entity->tile_map->header.tile_size,
                                entity->tile_map->header.tile_size};

    bool can_move_x_positive = true, can_move_x_negative = true,
         can_move_y_positive = true, can_move_y_negative = true;
    // bool collision_centre = false;

    for (int8_t y = -1; y < 2; y++)
        for (int8_t x = -1; x < 2; x++) {
            tile_rectangle.x =
                (tile_x + x) * entity->tile_map->header.tile_size +
                entity->tile_map->header.position_x;
            tile_rectangle.y =
                (tile_y + y) * entity->tile_map->header.tile_size +
                entity->tile_map->header.position_y;

            tile_t tile =
                tile_map_get_tile(entity->tile_map, tile_x + x, tile_y + y);

            bool collision = utilities_rectangles_overlap(&entity_rectangle,
                                                          &tile_rectangle) &&
                             tile_can_collide(entity->tile_map, tile_x + x,
                                              tile_y + y, entity);

            if (collision)
                tile_collide(entity->tile_map, tile_x + x, tile_y + y, entity);

            if (scene_get_current() != &MAIN_SCENE)
                return;

            if (collision == true) {
                if (entity->y >= tile_rectangle.y && x == 0 && y == -1) {
                    COLLISION_UP
                } else if (entity->y <= tile_rectangle.y && x == 0 && y == 1) {
                    COLLISION_DOWN
                } else if (entity->x >= tile_rectangle.x && x == -1 && y == 0) {
                    COLLISION_LEFT
                } else if (entity->x <= tile_rectangle.x && x == 1 && y == 0) {
                    COLLISION_RIGHT
                } else if (x == -1 && y == -1) {
                    if (entity->x - tile_rectangle.x >
                        entity->y - tile_rectangle.y) {
                        COLLISION_LEFT
                    } else {
                        COLLISION_UP
                    }
                } else if (x == 1 && y == -1) {
                    if (tile_rectangle.x - entity->x >
                        entity->y - tile_rectangle.y) {
                        COLLISION_RIGHT
                    } else {
                        COLLISION_UP
                    }
                } else if (x == -1 && y == 1) {
                    if (entity->x - tile_rectangle.x >
                        tile_rectangle.y - entity->y) {
                        COLLISION_LEFT
                    } else {
                        COLLISION_DOWN
                    }
                } else if (x == 1 && y == 1) {
                    if (tile_rectangle.x - entity->x >
                        tile_rectangle.y - entity->y) {
                        COLLISION_RIGHT
                    } else {
                        COLLISION_DOWN
                    }
                }
            }
        }

    if (entity_time_since_start > ENTITY_UPDATE_DELAY)
        entity->on_update(entity, delta_time, can_move_x_positive,
                          can_move_x_negative, can_move_y_positive,
                          can_move_y_negative, tile_x, tile_y);

    // Can be found here:
    // https://stackoverflow.com/questions/43960217/framerate-independent-acceleration-decceleration

    float new_velocity_x =
        entity->velocity_x * SDL_powf(ENTITY_FRACTION_REMAINING, delta_time);

    entity->x += (new_velocity_x - entity->velocity_x) /
                 SDL_logf(ENTITY_FRACTION_REMAINING);

    entity->velocity_x = new_velocity_x;

    entity->y +=
        entity->velocity_y * delta_time +
        (can_move_y_positive ? ENTITY_GRAVITY * delta_time * delta_time : 0);

    entity->velocity_y += ENTITY_GRAVITY * delta_time;
}

typedef struct entity_item {
    entity_t entity;
    struct entity_item *next;
} entity_item_t;

typedef struct to_kill_entity_item {
    entity_t *entity;
    struct to_kill_entity_item *next;
} to_kill_entity_item_t;

entity_item_t *entity_list = NULL;
to_kill_entity_item_t *entities_to_kill_list = NULL;

entity_t *entity_create(
    tile_map_t *tile_map, float x, float y, float velocity_x, float velocity_y,
    void (*on_update)(struct entity *entity, float delta_time,
                      bool can_move_x_positive, bool can_move_x_negative,
                      bool can_move_y_positive, bool can_move_y_negative,
                      uint64_t tile_x, uint64_t tile_y),
    void (*on_death)(struct entity *entity, bool real),
    void (*on_win)(struct entity *entity), void *data) {
    entity_item_t *item = malloc(sizeof(entity_item_t));
    item->entity =
        (entity_t){tile_map,  x,        y,      velocity_x, velocity_y,
                   on_update, on_death, on_win, data};
    item->next = entity_list;
    entity_list = item;

    return &entity_list->entity;
}

void entity_update_all(float delta_time) {
    entity_item_t *current = entity_list;

    while (current != NULL) {
        entity_item_t *next = current->next;

        update_entity(&current->entity, delta_time);

        current = next;
    }

    to_kill_entity_item_t *current_to_kill = entities_to_kill_list;

    while (current_to_kill != NULL) {
        entity_item_t *current_item = entity_list;
        to_kill_entity_item_t *next_to_kill = current_to_kill->next;

        if (current_item == NULL)
            goto next;
        if (&current_item->entity == current_to_kill->entity) {
            entity_item_t *temporary = current_item->next;

            if (current_item->entity.on_death)
                current_item->entity.on_death(&current_item->entity, true);

            free(current_item);

            entity_list = temporary;
            goto next;
        }

        while (current_item->next != NULL) {
            if (&current_item->next->entity == current_to_kill->entity) {
                entity_item_t *temporary = current_item->next->next;

                if (current_item->next->entity.on_death)
                    current_item->next->entity.on_death(
                        &current_item->next->entity, true);

                free(current_item->next);

                current_item->next = temporary;
            } else
                current_item = current_item->next;
        }

    next:
        free(current_to_kill);
        current_to_kill = next_to_kill;
    }

    entities_to_kill_list = NULL;
}

void entity_draw_all(void) {
    entity_item_t *current = entity_list;

    while (current != NULL) {
        draw_entity(&current->entity);

        current = current->next;
    }
}

void entity_kill(entity_t *entity) {
    to_kill_entity_item_t *item = malloc(sizeof(to_kill_entity_item_t));

    item->entity = entity;
    item->next = entities_to_kill_list;
    entities_to_kill_list = item;
}

void entity_win(entity_t *entity) {
    if (entity->on_win)
        entity->on_win(entity);
}

void entity_kill_all(void) {
    entity_item_t *current = entity_list;

    while (current != NULL) {
        entity_item_t *next = current->next;

        if (current->entity.on_death)
            current->entity.on_death(&current->entity, false);

        free(current);
        current = next;
    }

    entity_list = NULL;
}