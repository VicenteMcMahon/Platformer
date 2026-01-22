#pragma once
#include "entity.h"
#include "tile_map.h"
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <stdbool.h>
#include <stdint.h>

#define TILES_NUMBER_OF_TILES 7

typedef struct tiles_data {
    const char *name;
    SDL_Color colour;
    void (*on_update)(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
    bool (*can_collide)(const tile_map_t *tile_map, uint64_t tile_x,
                        uint64_t tile_y, entity_t *entity);
    void (*on_collision)(
        tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
        entity_t *entity); // Returns true to handle collisions
                           // normally after or false to ignore.
    bool (*can_place)(const tile_map_t *tile_map, uint64_t tile_x,
                      uint64_t tile_y);
    void (*on_place)(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
    bool (*can_remove)(const tile_map_t *tile_map, uint64_t tile_x,
                       uint64_t tile_y);
    void (*on_remove)(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
    void (*on_load)(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);
} tiles_data_t;

// extern tiles_data_full_t tiles_data[TILES_NUMBER_OF_TILES];

void tile_start(void);
void tile_end(void);

void tile_update(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);

bool tile_can_collide(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                      entity_t *entity);

void tile_collide(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                  entity_t *entity);

bool tile_can_place(const tile_map_t *tile_map, tile_t tile, uint64_t tile_x,
                    uint64_t tile_y);

void tile_place(tile_map_t *tile_map, tile_t tile, uint64_t tile_x,
                uint64_t tile_y);

bool tile_can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                     uint64_t tile_y);

void tile_remove(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);

void tile_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y);

const char *tile_get_name(tile_t tile);

SDL_Color tile_get_colour(tile_t tile);

SDL_Texture *tile_get_name_text_texture(tile_t tile);