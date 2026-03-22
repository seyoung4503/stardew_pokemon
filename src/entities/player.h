#ifndef PLAYER_H
#define PLAYER_H

#include "../core/types.h"
#include "../core/constants.h"
#include "../platform/platform.h"
#include "../rendering/renderer.h"
#include "../world/tilemap.h"

typedef enum {
    DIR_DOWN = 0,
    DIR_UP,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_COUNT
} Direction;

typedef struct {
    Vec2f     pos;           /* world position (top-left of sprite) */
    Direction facing;
    i32       energy;
    i32       max_energy;

    /* Animation */
    i32       anim_frame;
    f32       anim_timer;
    bool      is_moving;
} Player;

void  player_init(Player *p, f32 start_x, f32 start_y);
void  player_update(Player *p, const PlatformInput *input, const Tilemap *map, f32 dt);
void  player_render(const Player *p, RenderTarget *rt, Vec2i cam_offset);
Vec2i player_get_center(const Player *p);
Vec2i player_get_facing_tile(const Player *p);
Rect  player_get_collision_box(const Player *p);

#endif
