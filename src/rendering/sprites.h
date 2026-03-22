#ifndef SPRITES_H
#define SPRITES_H

#include "renderer.h"

/* Player sprites (16x16) - 4 directions, 2 frames each */
extern const Sprite sprite_player_down_0;
extern const Sprite sprite_player_down_1;
extern const Sprite sprite_player_up_0;
extern const Sprite sprite_player_up_1;
extern const Sprite sprite_player_left_0;
extern const Sprite sprite_player_left_1;
extern const Sprite sprite_player_right_0;
extern const Sprite sprite_player_right_1;

/* Tile sprites (16x16) */
extern const Sprite sprite_tile_grass;
extern const Sprite sprite_tile_dirt;
extern const Sprite sprite_tile_tilled_dry;
extern const Sprite sprite_tile_tilled_wet;
extern const Sprite sprite_tile_water;
extern const Sprite sprite_tile_fence;
extern const Sprite sprite_tile_path;
extern const Sprite sprite_tile_shop;
extern const Sprite sprite_tile_cave_floor;
extern const Sprite sprite_tile_cave_wall;
extern const Sprite sprite_tile_cave_entrance;

/* Item icons (16x16) */
extern const Sprite sprite_item_hoe;
extern const Sprite sprite_item_watering_can;
extern const Sprite sprite_item_parsnip_seeds;
extern const Sprite sprite_item_parsnip;

/* Crop growth stages (16x16) */
extern const Sprite sprite_crop_seed;
extern const Sprite sprite_crop_sprout;
extern const Sprite sprite_crop_growing;
extern const Sprite sprite_crop_mature;

#endif
