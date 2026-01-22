#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef uint64_t tile_t;

typedef struct tile_map_header {
    char magic[3];   // Used to verify that a file is a tile map file, this will
                     // always be "TMF" for tile map file.
    uint8_t version; // The version of the tile map file.
    uint64_t width;
    uint64_t height;
    float position_x;
    float position_y;
    float tile_size;
    float update_time;
} tile_map_header_t;

typedef struct tile_map {
    tile_map_header_t header;
    tile_t *tiles;
} tile_map_t;

bool tile_map_create(tile_map_t *tile_map, uint64_t width, uint64_t height,
                     uint8_t version);

bool tile_map_load(tile_map_t *tile_map, const char *file_path);

bool tile_map_save(const tile_map_t *tile_map, const char *file_path);

bool tile_map_copy(tile_map_t *destination, const tile_map_t *source);

void tile_map_destroy(tile_map_t *tile_map);

bool tile_map_update_tile(tile_map_t *tile_map, uint64_t x, uint64_t y,
                          tile_t tile, bool force);
bool tile_map_update_tile_if_air(tile_map_t *tile_map, uint64_t x, uint64_t y,
                                 tile_t tile, bool force);

tile_t tile_map_get_tile(const tile_map_t *tile_map, uint64_t x, uint64_t y);

void tile_map_draw(const tile_map_t *tile_map, tile_t selected_tile,
                   uint64_t tile_x, uint64_t tile_y);

void tile_map_update(tile_map_t *tile_map);

void tile_map_load_tiles(tile_map_t *tile_map);

bool tile_map_create_default(tile_map_t *tile_map, uint64_t width,
                             uint64_t height, uint8_t version);