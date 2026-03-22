#ifndef TILEMAP_H
#define TILEMAP_H

#include "../core/types.h"
#include "../core/constants.h"
#include "../rendering/renderer.h"

typedef enum {
    TILE_GRASS = 0,
    TILE_DIRT,
    TILE_TILLED_DRY,
    TILE_TILLED_WET,
    TILE_PLANTED,
    TILE_WATER,
    TILE_FENCE,
    TILE_PATH,
    TILE_WOOD_FLOOR,
    TILE_HOUSE_WALL,
    TILE_SHOP,
    TILE_CAVE_FLOOR,
    TILE_CAVE_WALL,
    TILE_CAVE_ENTRANCE,
    TILE_COUNT
} TileType;

typedef enum {
    TILE_FLAG_WALKABLE  = (1 << 0),
    TILE_FLAG_FARMABLE  = (1 << 1),
    TILE_FLAG_WATERED   = (1 << 2),
} TileFlags;

typedef struct {
    u8  type;
    u8  flags;
    i16 crop_id;   /* -1 if none */
} Tile;

typedef struct {
    Tile tiles[MAP_HEIGHT][MAP_WIDTH];
    i32  width;
    i32  height;
} Tilemap;

void     tilemap_init(Tilemap *map);
Tile    *tilemap_get(Tilemap *map, i32 tx, i32 ty);
bool     tilemap_is_walkable(const Tilemap *map, i32 tx, i32 ty);
bool     tilemap_is_farmable(const Tilemap *map, i32 tx, i32 ty);
void     tilemap_set_type(Tilemap *map, i32 tx, i32 ty, TileType type);
void     tilemap_render(const Tilemap *map, RenderTarget *rt, Vec2i cam_offset);

static inline Vec2i pixel_to_tile(i32 px, i32 py) {
    return (Vec2i){ px / TILE_SIZE, py / TILE_SIZE };
}
static inline Vec2i tile_to_pixel(i32 tx, i32 ty) {
    return (Vec2i){ tx * TILE_SIZE, ty * TILE_SIZE };
}

#endif
