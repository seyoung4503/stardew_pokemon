#include "tilemap.h"
#include "../core/math_util.h"
#include "../rendering/sprites.h"
#include <string.h>

/* Default flags per tile type */
static const u8 tile_default_flags[TILE_COUNT] = {
    [TILE_GRASS]       = TILE_FLAG_WALKABLE | TILE_FLAG_FARMABLE,
    [TILE_DIRT]        = TILE_FLAG_WALKABLE | TILE_FLAG_FARMABLE,
    [TILE_TILLED_DRY]  = TILE_FLAG_WALKABLE,
    [TILE_TILLED_WET]  = TILE_FLAG_WALKABLE,
    [TILE_PLANTED]     = TILE_FLAG_WALKABLE,
    [TILE_WATER]       = 0,
    [TILE_FENCE]       = 0,
    [TILE_PATH]        = TILE_FLAG_WALKABLE,
    [TILE_WOOD_FLOOR]  = TILE_FLAG_WALKABLE,
    [TILE_HOUSE_WALL]  = 0,
    [TILE_SHOP]        = 0,
    [TILE_CAVE_FLOOR]  = TILE_FLAG_WALKABLE,
    [TILE_CAVE_WALL]   = 0,
    [TILE_CAVE_ENTRANCE] = TILE_FLAG_WALKABLE,
};

void tilemap_init(Tilemap *map) {
    map->width  = MAP_WIDTH;
    map->height = MAP_HEIGHT;
    memset(map->tiles, 0, sizeof(map->tiles));

    for (i32 y = 0; y < MAP_HEIGHT; y++) {
        for (i32 x = 0; x < MAP_WIDTH; x++) {
            map->tiles[y][x].type    = TILE_GRASS;
            map->tiles[y][x].flags   = tile_default_flags[TILE_GRASS];
            map->tiles[y][x].crop_id = -1;
        }
    }
}

Tile *tilemap_get(Tilemap *map, i32 tx, i32 ty) {
    if (tx < 0 || tx >= map->width || ty < 0 || ty >= map->height) return NULL;
    return &map->tiles[ty][tx];
}

bool tilemap_is_walkable(const Tilemap *map, i32 tx, i32 ty) {
    if (tx < 0 || tx >= map->width || ty < 0 || ty >= map->height) return false;
    return (map->tiles[ty][tx].flags & TILE_FLAG_WALKABLE) != 0;
}

bool tilemap_is_farmable(const Tilemap *map, i32 tx, i32 ty) {
    if (tx < 0 || tx >= map->width || ty < 0 || ty >= map->height) return false;
    return (map->tiles[ty][tx].flags & TILE_FLAG_FARMABLE) != 0;
}

void tilemap_set_type(Tilemap *map, i32 tx, i32 ty, TileType type) {
    if (tx < 0 || tx >= map->width || ty < 0 || ty >= map->height) return;
    map->tiles[ty][tx].type  = (u8)type;
    map->tiles[ty][tx].flags = tile_default_flags[type];
}

/* Get the sprite for a tile type */
static const Sprite *tile_get_sprite(u8 type) {
    switch (type) {
        case TILE_GRASS:       return &sprite_tile_grass;
        case TILE_DIRT:        return &sprite_tile_dirt;
        case TILE_TILLED_DRY:  return &sprite_tile_tilled_dry;
        case TILE_TILLED_WET:  return &sprite_tile_tilled_wet;
        case TILE_PLANTED:     return &sprite_tile_tilled_wet;
        case TILE_WATER:       return &sprite_tile_water;
        case TILE_FENCE:       return &sprite_tile_fence;
        case TILE_PATH:        return &sprite_tile_path;
        case TILE_WOOD_FLOOR:  return &sprite_tile_path;
        case TILE_HOUSE_WALL:  return &sprite_tile_fence;
        case TILE_SHOP:        return &sprite_tile_shop;
        case TILE_CAVE_FLOOR:  return &sprite_tile_cave_floor;
        case TILE_CAVE_WALL:   return &sprite_tile_cave_wall;
        case TILE_CAVE_ENTRANCE: return &sprite_tile_cave_entrance;
        default:               return &sprite_tile_grass;
    }
}

void tilemap_render(const Tilemap *map, RenderTarget *rt, Vec2i cam_offset) {
    /* Only draw visible tiles */
    i32 start_tx = cam_offset.x / TILE_SIZE;
    i32 start_ty = cam_offset.y / TILE_SIZE;
    i32 end_tx   = start_tx + TILES_X + 1;
    i32 end_ty   = start_ty + TILES_Y + 1;

    start_tx = max_i(start_tx, 0);
    start_ty = max_i(start_ty, 0);
    end_tx   = min_i(end_tx, map->width);
    end_ty   = min_i(end_ty, map->height);

    for (i32 ty = start_ty; ty < end_ty; ty++) {
        for (i32 tx = start_tx; tx < end_tx; tx++) {
            const Sprite *spr = tile_get_sprite(map->tiles[ty][tx].type);
            i32 sx = tx * TILE_SIZE - cam_offset.x;
            i32 sy = ty * TILE_SIZE - cam_offset.y;
            render_sprite(rt, spr, sx, sy);
        }
    }
}
