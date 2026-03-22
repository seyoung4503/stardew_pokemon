#include "player.h"
#include "../systems/input.h"
#include "../rendering/sprites.h"
#include "../core/math_util.h"

void player_init(Player *p, f32 start_x, f32 start_y) {
    p->pos.x      = start_x;
    p->pos.y      = start_y;
    p->facing      = DIR_DOWN;
    p->energy      = MAX_ENERGY;
    p->max_energy  = MAX_ENERGY;
    p->anim_frame  = 0;
    p->anim_timer  = 0;
    p->is_moving   = false;
}

Rect player_get_collision_box(const Player *p) {
    return (Rect){
        (i32)p->pos.x + PLAYER_OFFSET_X,
        (i32)p->pos.y + PLAYER_OFFSET_Y + 4,  /* offset down: head doesn't collide */
        PLAYER_WIDTH,
        PLAYER_HEIGHT - 4
    };
}

Vec2i player_get_center(const Player *p) {
    return (Vec2i){
        (i32)p->pos.x + TILE_SIZE / 2,
        (i32)p->pos.y + TILE_SIZE / 2
    };
}

Vec2i player_get_facing_tile(const Player *p) {
    Vec2i center = player_get_center(p);
    i32 tx = center.x / TILE_SIZE;
    i32 ty = center.y / TILE_SIZE;

    switch (p->facing) {
        case DIR_UP:    ty--; break;
        case DIR_DOWN:  ty++; break;
        case DIR_LEFT:  tx--; break;
        case DIR_RIGHT: tx++; break;
        default: break;
    }
    return (Vec2i){ tx, ty };
}

/* Resolve collision on X axis */
static void resolve_x(Player *p, const Tilemap *map) {
    Rect box = player_get_collision_box(p);

    /* Check tiles at left edge */
    i32 left_tx  = box.x / TILE_SIZE;
    i32 right_tx = (box.x + box.w - 1) / TILE_SIZE;
    i32 top_ty   = box.y / TILE_SIZE;
    i32 bot_ty   = (box.y + box.h - 1) / TILE_SIZE;

    for (i32 ty = top_ty; ty <= bot_ty; ty++) {
        /* Left collision */
        if (!tilemap_is_walkable(map, left_tx, ty)) {
            p->pos.x = (f32)((left_tx + 1) * TILE_SIZE - PLAYER_OFFSET_X);
            break;
        }
        /* Right collision */
        if (!tilemap_is_walkable(map, right_tx, ty)) {
            p->pos.x = (f32)(right_tx * TILE_SIZE - PLAYER_WIDTH - PLAYER_OFFSET_X);
            break;
        }
    }
}

/* Resolve collision on Y axis */
static void resolve_y(Player *p, const Tilemap *map) {
    Rect box = player_get_collision_box(p);

    i32 left_tx  = box.x / TILE_SIZE;
    i32 right_tx = (box.x + box.w - 1) / TILE_SIZE;
    i32 top_ty   = box.y / TILE_SIZE;
    i32 bot_ty   = (box.y + box.h - 1) / TILE_SIZE;

    for (i32 tx = left_tx; tx <= right_tx; tx++) {
        /* Top collision */
        if (!tilemap_is_walkable(map, tx, top_ty)) {
            p->pos.y = (f32)((top_ty + 1) * TILE_SIZE - PLAYER_OFFSET_Y - 4);
            break;
        }
        /* Bottom collision */
        if (!tilemap_is_walkable(map, tx, bot_ty)) {
            p->pos.y = (f32)(bot_ty * TILE_SIZE - (PLAYER_HEIGHT - 4) - PLAYER_OFFSET_Y - 4);
            break;
        }
    }
}

void player_update(Player *p, const PlatformInput *input, const Tilemap *map, f32 dt) {
    f32 dx = 0, dy = 0;

    if (input_key_down(input, KEY_W)) { dy -= PLAYER_SPEED; p->facing = DIR_UP;    }
    if (input_key_down(input, KEY_S)) { dy += PLAYER_SPEED; p->facing = DIR_DOWN;  }
    if (input_key_down(input, KEY_A)) { dx -= PLAYER_SPEED; p->facing = DIR_LEFT;  }
    if (input_key_down(input, KEY_D)) { dx += PLAYER_SPEED; p->facing = DIR_RIGHT; }

    /* Diagonal normalization */
    if (dx != 0 && dy != 0) {
        dx *= 0.707f;
        dy *= 0.707f;
    }

    p->is_moving = (dx != 0 || dy != 0);

    /* Move X then resolve */
    p->pos.x += dx * dt;
    resolve_x(p, map);

    /* Move Y then resolve */
    p->pos.y += dy * dt;
    resolve_y(p, map);

    /* Clamp to map bounds */
    f32 max_x = (f32)(map->width  * TILE_SIZE - TILE_SIZE);
    f32 max_y = (f32)(map->height * TILE_SIZE - TILE_SIZE);
    p->pos.x = clamp_f(p->pos.x, 0, max_x);
    p->pos.y = clamp_f(p->pos.y, 0, max_y);

    /* Animation */
    if (p->is_moving) {
        p->anim_timer += dt;
        if (p->anim_timer >= WALK_ANIM_SPEED) {
            p->anim_timer -= WALK_ANIM_SPEED;
            p->anim_frame = (p->anim_frame + 1) % 2;
        }
    } else {
        p->anim_frame = 0;
        p->anim_timer = 0;
    }
}

/* Sprite lookup table: [direction][frame] */
static const Sprite *player_sprites[DIR_COUNT][2] = {
    [DIR_DOWN]  = { &sprite_player_down_0,  &sprite_player_down_1  },
    [DIR_UP]    = { &sprite_player_up_0,    &sprite_player_up_1    },
    [DIR_LEFT]  = { &sprite_player_left_0,  &sprite_player_left_1  },
    [DIR_RIGHT] = { &sprite_player_right_0, &sprite_player_right_1 },
};

void player_render(const Player *p, RenderTarget *rt, Vec2i cam_offset) {
    const Sprite *spr = player_sprites[p->facing][p->anim_frame];
    i32 sx = (i32)p->pos.x - cam_offset.x;
    i32 sy = (i32)p->pos.y - cam_offset.y;
    render_sprite(rt, spr, sx, sy);
}
