#include "tile.h"
#include "display_ui_text.h"
#include "tile_map.h"
#include "tiles/0-air_tile.h"
#include "tiles/1-block_tile.h"
#include "tiles/2-rotator_tile.h"
#include "tiles/3-win_tile.h"
#include "tiles/4-loose_tile.h"
#include "tiles/5-enemy_spawner_tile.h"
#include "tiles/6-player_spawner_tile.h"
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <stddef.h>
#include <stdio.h>

typedef struct tiles_data_full {
    tiles_data_t *tiles_data;
    SDL_Texture *name_text_texture;
} tiles_data_full_t;

static tiles_data_full_t tiles_data[TILES_NUMBER_OF_TILES] = {
    {&air_tile_data, NULL},           {&block_tile_data, NULL},
    {&rotator_tile_data, NULL},       {&win_tile_data, NULL},
    {&loose_tile_data, NULL},         {&enemy_spawner_tile_data, NULL},
    {&player_spawner_tile_data, NULL}};

void tile_start(void) {
    for (size_t i = 0; i < TILES_NUMBER_OF_TILES; i++)
        tiles_data[i].name_text_texture = display_ui_text_get_texture(
            tiles_data[i].tiles_data->name, (SDL_Color){0xa0, 0xa0, 0xa0, 0xff},
            (SDL_Color){0x10, 0x10, 0x10, 0xff});
}

void tile_end(void) {
    for (size_t i = 0; i < TILES_NUMBER_OF_TILES; i++)
        SDL_DestroyTexture(tiles_data[i].name_text_texture);
}

void tile_update(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);
    if (tile >= TILES_NUMBER_OF_TILES)
        return;

    if (tiles_data[tile].tiles_data->on_update != NULL)
        tiles_data[tile].tiles_data->on_update(tile_map, tile_x, tile_y);
}

bool tile_can_collide(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                      entity_t *entity) {
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);
    if (tile >= TILES_NUMBER_OF_TILES)
        return false;

    if (tiles_data[tile].tiles_data->can_collide != NULL)
        return tiles_data[tile].tiles_data->can_collide(tile_map, tile_x,
                                                        tile_y, entity);

    return true;
}

void tile_collide(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y,
                  entity_t *entity) {
    if (!tile_can_collide(tile_map, tile_x, tile_y, entity))
        return;
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);

    if (tiles_data[tile].tiles_data->on_collision != NULL)
        tiles_data[tile].tiles_data->on_collision(tile_map, tile_x, tile_y,
                                                  entity);
}

bool tile_can_place(const tile_map_t *tile_map, tile_t tile, uint64_t tile_x,
                    uint64_t tile_y) {
    if (tile >= TILES_NUMBER_OF_TILES)
        return false;

    if (tiles_data[tile].tiles_data->can_place != NULL)
        return tiles_data[tile].tiles_data->can_place(tile_map, tile_x, tile_y);

    return true;
}

void tile_place(tile_map_t *tile_map, tile_t tile, uint64_t tile_x,
                uint64_t tile_y) {
    if (!tile_can_place(tile_map, tile, tile_x, tile_y))
        return;

    if (tiles_data[tile].tiles_data->on_place != NULL)
        tiles_data[tile].tiles_data->on_place(tile_map, tile_x, tile_y);
}

bool tile_can_remove(const tile_map_t *tile_map, uint64_t tile_x,
                     uint64_t tile_y) {
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);
    if (tile >= TILES_NUMBER_OF_TILES)
        return false;

    if (tiles_data[tile].tiles_data->can_remove != NULL)
        return tiles_data[tile].tiles_data->can_remove(tile_map, tile_x,
                                                       tile_y);

    return true;
}

void tile_remove(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    if (!tile_can_remove(tile_map, tile_x, tile_y))
        return;
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);

    if (tiles_data[tile].tiles_data->on_remove != NULL)
        tiles_data[tile].tiles_data->on_remove(tile_map, tile_x, tile_y);
}

void tile_load(tile_map_t *tile_map, uint64_t tile_x, uint64_t tile_y) {
    tile_t tile = tile_map_get_tile(tile_map, tile_x, tile_y);
    if (tile >= TILES_NUMBER_OF_TILES)
        return;

    if (tiles_data[tile].tiles_data->on_load != NULL)
        tiles_data[tile].tiles_data->on_load(tile_map, tile_x, tile_y);
}

const char *tile_get_name(tile_t tile) {
    if (tile >= TILES_NUMBER_OF_TILES)
        return "";

    return tiles_data[tile].tiles_data->name;
}

SDL_Color tile_get_colour(tile_t tile) {
    if (tile >= TILES_NUMBER_OF_TILES)
        return (SDL_Color){0x00, 0x00, 0x00, 0x00};

    return tiles_data[tile].tiles_data->colour;
}

SDL_Texture *tile_get_name_text_texture(tile_t tile) {
    if (tile >= TILES_NUMBER_OF_TILES)
        return NULL;

    return tiles_data[tile].name_text_texture;
}
