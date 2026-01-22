#include "tile_map.h"
#include "application.h"
#include "camera.h"
#include "display.h"
#include "tile.h"
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

bool tile_map_create(tile_map_t *tile_map, uint64_t width, uint64_t height,
                     uint8_t version) {
    if (version != 0)
        return false;

    tile_map->header =
        (tile_map_header_t){"TMF", version, width, height, 0, 0, 128, 1};

    tile_map->tiles = malloc(sizeof(tile_t) * width * height);

    if (tile_map->tiles == NULL)
        return false;

    return true;
}

bool tile_map_load(tile_map_t *tile_map, const char *file_path) {
    int file = open(file_path, O_RDONLY);
    if (file < 0)
        return false;

    read(file, &tile_map->header, sizeof(tile_map_header_t));

    if (tile_map->header.magic[0] != 'T' || tile_map->header.magic[1] != 'M' ||
        tile_map->header.magic[2] != 'F')
        goto error;

    if (tile_map->header.version != 0)
        goto error;

    tile_map->tiles = malloc(sizeof(tile_t) * tile_map->header.width *
                             tile_map->header.height);
    if (tile_map->tiles == NULL)
        goto error;

    read(file, tile_map->tiles,
         sizeof(tile_t) * tile_map->header.width * tile_map->header.height);

    close(file);

    return true;

error:
    close(file);
    return false;
}

bool tile_map_save(const tile_map_t *tile_map, const char *file_path) {
    int file = open(file_path, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR);

    if (file < 0)
        return false;

    uint8_t *buffer = malloc(sizeof(typeof(tile_map->header)) +
                             sizeof(tile_t) * tile_map->header.width *
                                 tile_map->header.height);
    if (buffer == NULL) {
        close(file);
        return false;
    }

    memcpy(buffer, &tile_map->header, sizeof(typeof(tile_map->header)));
    memcpy(buffer + sizeof(typeof(tile_map->header)), tile_map->tiles,
           tile_map->header.width * tile_map->header.height * sizeof(tile_t));

    if (write(file, buffer,
              sizeof(typeof(tile_map->header)) + sizeof(tile_t) *
                                                     tile_map->header.width *
                                                     tile_map->header.height) !=
        sizeof(typeof(tile_map->header)) +
            sizeof(tile_t) * tile_map->header.width * tile_map->header.height) {
        close(file);
        free(buffer);
        return false;
    }

    close(file);
    free(buffer);
    return true;
}

bool tile_map_copy(tile_map_t *destination, const tile_map_t *source) {
    if (destination == NULL)
        return false;

    tile_map_destroy(destination);

    if (!tile_map_create(destination, source->header.width,
                         source->header.height, source->header.version))
        return false;

    memcpy(destination->tiles, source->tiles,
           sizeof(tile_t) * source->header.width * source->header.height);

    return true;
}

void tile_map_destroy(tile_map_t *tile_map) {
    free(tile_map->tiles);
    tile_map->tiles = NULL;
}

bool tile_map_update_tile(tile_map_t *tile_map, uint64_t x, uint64_t y,
                          tile_t tile, bool force) {
    if (x >= tile_map->header.width || y >= tile_map->header.height)
        return false;

    if (!force) {

        if (!tile_can_remove(tile_map, x, y))
            return false;
        if (!tile_can_place(tile_map, tile, x, y))
            return false;
    }

    tile_map->tiles[y * tile_map->header.width + x] = tile;

    tile_place(tile_map, tile, x, y);

    return true;
}

bool tile_map_update_tile_if_air(tile_map_t *tile_map, uint64_t x, uint64_t y,
                                 tile_t tile, bool force) {
    if (tile_map->tiles[y * tile_map->header.width + x] == 0)
        return tile_map_update_tile(tile_map, x, y, tile, force);

    return false;
}

tile_t tile_map_get_tile(const tile_map_t *tile_map, uint64_t x, uint64_t y) {
    if (x >= tile_map->header.width || y >= tile_map->header.height)
        return 0;

    return tile_map->tiles[y * tile_map->header.width + x];
}

void tile_map_draw(const tile_map_t *tile_map, tile_t selected_tile,
                   uint64_t tile_x, uint64_t tile_y) {
    camera_position_t camera_position = camera_get_current_position();
    int window_width, window_height;

    if (!SDL_GetWindowSize(application_window, &window_width, &window_height))
        window_width = window_height = INT_MAX;

    int start_x = (float)(camera_position.x - tile_map->header.position_x) /
                  tile_map->header.tile_size;
    int start_y = (float)(camera_position.y - tile_map->header.position_y) /
                  tile_map->header.tile_size;

    int end_x = start_x + (float)window_width / tile_map->header.tile_size;
    int end_y = start_y + (float)window_height / tile_map->header.tile_size;

    start_x = start_x < 2 ? 0 : start_x - 2;
    start_y = start_y < 2 ? 0 : start_y - 2;
    end_x =
        end_x + 2 > tile_map->header.width ? tile_map->header.width : end_x + 2;
    end_y = end_y + 2 > tile_map->header.height ? tile_map->header.height
                                                : end_y + 2;

    for (uint64_t y = start_y; y < end_y; y++)
        for (uint64_t x = start_x; x < end_x; x++) {
            tile_t tile;
            if (x == tile_x && y == tile_y)
                tile = selected_tile;
            else
                tile = tile_map_get_tile(tile_map, x, y);

            SDL_Color colour;
            if (tile >= TILES_NUMBER_OF_TILES)
                colour = (SDL_Color){0x00, 0x00, 0x00, 0x00};
            else
                colour = tile_get_colour(tile);

            if (colour.a != 0 && x == tile_x && y == tile_y)
                colour.a = 0x50;

            SDL_FRect rectangle = (SDL_FRect){
                x * tile_map->header.tile_size + tile_map->header.position_x,
                y * tile_map->header.tile_size + tile_map->header.position_y,
                tile_map->header.tile_size, tile_map->header.tile_size};

            if (colour.a != 0x00)
                display_fill_and_draw_rectangle(
                    rectangle, colour, (SDL_Color){0x22, 0x22, 0x22, 0xff});
            else
                display_draw_rectangle(rectangle,
                                       (SDL_Color){0x22, 0x22, 0x22, 0xff});

            if (x == tile_x && y == tile_y)
                display_draw_rectangle(rectangle,
                                       (SDL_Color){0xa0, 0xa0, 0xa0, 0xff});
        }
}

void tile_map_update(tile_map_t *tile_map) {
    for (size_t y = 0; y < tile_map->header.height; y++)
        for (size_t x = 0; x < tile_map->header.width; x++) {
            tile_t tile = tile_map_get_tile(tile_map, x, y);

            tile_update(tile_map, x, y);
        }
}

void tile_map_load_tiles(tile_map_t *tile_map) {
    for (size_t y = 0; y < tile_map->header.height; y++)
        for (size_t x = 0; x < tile_map->header.width; x++)
            tile_load(tile_map, x, y);
}

bool tile_map_create_default(tile_map_t *tile_map, uint64_t width,
                             uint64_t height, uint8_t version) {
    if (!tile_map_create(tile_map, width, height, version))
        return false;

    for (uint64_t y = 0; y < height; y++)
        for (uint64_t x = 0; x < width; x++)
            if (y == 0 || x == 0 || x == width - 1)
                tile_map_update_tile(tile_map, x, y, 1, true);
            else if (y == height - 1)
                tile_map_update_tile(tile_map, x, y, 4, true);
            else
                tile_map_update_tile(tile_map, x, y, 0, true);

    tile_map_update_tile(tile_map, 1, 1, 6, true);

    return true;
}