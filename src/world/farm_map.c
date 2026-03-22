#include "farm_map.h"

void farm_map_init(Tilemap *map) {
    tilemap_init(map);

    /* --- Border: fence around entire map --- */
    for (i32 x = 0; x < MAP_WIDTH; x++) {
        tilemap_set_type(map, x, 0, TILE_FENCE);
        tilemap_set_type(map, x, MAP_HEIGHT - 1, TILE_FENCE);
    }
    for (i32 y = 0; y < MAP_HEIGHT; y++) {
        tilemap_set_type(map, 0, y, TILE_FENCE);
        tilemap_set_type(map, MAP_WIDTH - 1, y, TILE_FENCE);
    }

    /* --- Farmable dirt area (center of map, 20x16) --- */
    for (i32 y = 20; y < 36; y++) {
        for (i32 x = 10; x < 30; x++) {
            tilemap_set_type(map, x, y, TILE_DIRT);
        }
    }

    /* --- Paths --- */
    /* Horizontal path from left to farm area */
    for (i32 x = 1; x < 10; x++) {
        tilemap_set_type(map, x, 28, TILE_PATH);
        tilemap_set_type(map, x, 29, TILE_PATH);
    }
    /* Path through farm */
    for (i32 x = 10; x < 30; x++) {
        tilemap_set_type(map, x, 28, TILE_PATH);
    }
    /* Path continuing right */
    for (i32 x = 30; x < MAP_WIDTH - 1; x++) {
        tilemap_set_type(map, x, 28, TILE_PATH);
        tilemap_set_type(map, x, 29, TILE_PATH);
    }
    /* Vertical path to house area */
    for (i32 y = 8; y < 20; y++) {
        tilemap_set_type(map, 20, y, TILE_PATH);
        tilemap_set_type(map, 21, y, TILE_PATH);
    }

    /* --- House (simple 6x4 block) --- */
    for (i32 y = 8; y < 12; y++) {
        for (i32 x = 17; x < 25; x++) {
            tilemap_set_type(map, x, y, TILE_HOUSE_WALL);
        }
    }
    /* House floor (doorway) */
    tilemap_set_type(map, 20, 12, TILE_WOOD_FLOOR);
    tilemap_set_type(map, 21, 12, TILE_WOOD_FLOOR);

    /* --- Shop (4x3 block) east of house --- */
    for (i32 y = 8; y < 11; y++) {
        for (i32 x = 33; x < 37; x++) {
            tilemap_set_type(map, x, y, TILE_SHOP);
        }
    }
    /* Shop entrance path */
    for (i32 y = 11; y < 14; y++) {
        tilemap_set_type(map, 34, y, TILE_PATH);
        tilemap_set_type(map, 35, y, TILE_PATH);
    }
    /* Connect to main path */
    for (i32 x = 22; x < 34; x++) {
        tilemap_set_type(map, x, 13, TILE_PATH);
    }

    /* --- Pond (water, 6x5) at bottom-right --- */
    for (i32 y = 45; y < 50; y++) {
        for (i32 x = 45; x < 51; x++) {
            tilemap_set_type(map, x, y, TILE_WATER);
        }
    }
    /* Rounded pond edges */
    tilemap_set_type(map, 45, 45, TILE_GRASS);
    tilemap_set_type(map, 50, 45, TILE_GRASS);
    tilemap_set_type(map, 45, 49, TILE_GRASS);
    tilemap_set_type(map, 50, 49, TILE_GRASS);

    /* --- Second pond (smaller, top-left) --- */
    for (i32 y = 5; y < 8; y++) {
        for (i32 x = 40; x < 44; x++) {
            tilemap_set_type(map, x, y, TILE_WATER);
        }
    }

    /* --- Scattered fences (decorative) --- */
    for (i32 x = 10; x < 30; x++) {
        tilemap_set_type(map, x, 19, TILE_FENCE);
        tilemap_set_type(map, x, 36, TILE_FENCE);
    }
    for (i32 y = 19; y < 37; y++) {
        tilemap_set_type(map, 9,  y, TILE_FENCE);
        tilemap_set_type(map, 30, y, TILE_FENCE);
    }

    /* --- Some trees/bushes (using fence as obstacle for now) --- */
    i32 tree_positions[][2] = {
        {5, 5}, {7, 10}, {3, 15}, {6, 22}, {4, 35},
        {35, 5}, {38, 12}, {42, 20}, {50, 10}, {55, 15},
        {45, 35}, {50, 40}, {55, 45}, {35, 55}, {40, 58},
        {10, 50}, {15, 55}, {20, 58}, {5, 45}, {8, 52},
    };
    i32 num_trees = (i32)(sizeof(tree_positions) / sizeof(tree_positions[0]));
    for (i32 i = 0; i < num_trees; i++) {
        i32 tx = tree_positions[i][0];
        i32 ty = tree_positions[i][1];
        if (tx > 0 && tx < MAP_WIDTH - 1 && ty > 0 && ty < MAP_HEIGHT - 1) {
            tilemap_set_type(map, tx, ty, TILE_FENCE);
        }
    }

    /* --- Mine / Cave area (top-right corner) --- */
    /* Cave walls (border) */
    for (i32 x = 50; x < 62; x++) {
        tilemap_set_type(map, x, 2, TILE_CAVE_WALL);
        tilemap_set_type(map, x, 15, TILE_CAVE_WALL);
    }
    for (i32 y = 2; y < 16; y++) {
        tilemap_set_type(map, 50, y, TILE_CAVE_WALL);
        tilemap_set_type(map, 61, y, TILE_CAVE_WALL);
    }
    /* Cave floor (interior) */
    for (i32 y = 3; y < 15; y++) {
        for (i32 x = 51; x < 61; x++) {
            tilemap_set_type(map, x, y, TILE_CAVE_FLOOR);
        }
    }
    /* Cave entrance */
    tilemap_set_type(map, 55, 15, TILE_CAVE_ENTRANCE);
    tilemap_set_type(map, 56, 15, TILE_CAVE_ENTRANCE);
    /* Path to cave */
    for (i32 y = 15; y < 28; y++) {
        tilemap_set_type(map, 55, y, TILE_PATH);
        tilemap_set_type(map, 56, y, TILE_PATH);
    }
    /* Some interior walls for variety */
    tilemap_set_type(map, 53, 5, TILE_CAVE_WALL);
    tilemap_set_type(map, 54, 5, TILE_CAVE_WALL);
    tilemap_set_type(map, 58, 8, TILE_CAVE_WALL);
    tilemap_set_type(map, 59, 8, TILE_CAVE_WALL);
    tilemap_set_type(map, 53, 11, TILE_CAVE_WALL);
    tilemap_set_type(map, 57, 12, TILE_CAVE_WALL);
}
