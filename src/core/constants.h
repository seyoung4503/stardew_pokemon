#ifndef CONSTANTS_H
#define CONSTANTS_H

/* Tile dimensions */
#define TILE_SIZE        16
#define TILES_X          24   /* viewport width in tiles */
#define TILES_Y          16   /* viewport height in tiles */

/* Internal resolution */
#define INTERNAL_WIDTH   (TILES_X * TILE_SIZE)   /* 384 */
#define INTERNAL_HEIGHT  (TILES_Y * TILE_SIZE)   /* 256 */
#define WINDOW_SCALE     3
#define WINDOW_WIDTH     (INTERNAL_WIDTH  * WINDOW_SCALE)  /* 1152 */
#define WINDOW_HEIGHT    (INTERNAL_HEIGHT * WINDOW_SCALE)   /* 768 */

/* Map dimensions (farm map) */
#define MAP_WIDTH        64
#define MAP_HEIGHT       64

/* Player */
#define PLAYER_SPEED     80.0f  /* pixels per second */
#define PLAYER_WIDTH     14
#define PLAYER_HEIGHT    14
#define PLAYER_OFFSET_X  1      /* collision box offset from sprite top-left */
#define PLAYER_OFFSET_Y  1

/* Time */
#define SECONDS_PER_GAME_MINUTE  0.7f
#define DAY_START_HOUR   6
#define DAY_END_HOUR     2
#define DAYS_PER_SEASON  28
#define NUM_SEASONS      4

/* Energy */
#define MAX_ENERGY       100
#define HOE_ENERGY_COST  5
#define WATER_ENERGY_COST 3

/* Inventory */
#define INVENTORY_SLOTS  12
#define MAX_STACK        99

/* Crops */
#define MAX_CROPS        256
#define PARSNIP_GROW_DAYS    4
#define POTATO_GROW_DAYS     6
#define CAULIFLOWER_GROW_DAYS 12

/* Animation */
#define WALK_ANIM_SPEED  0.15f  /* seconds per frame */

#endif
