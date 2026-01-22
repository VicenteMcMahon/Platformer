#pragma once
#include "entity.h"
#include "tile_map.h"

entity_t *player_create(tile_map_t *tile_map, float x, float y,
                        float velocity_x, float velocity_y);