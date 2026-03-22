#include "npc.h"
#include "../core/math_util.h"
#include "../ui/font.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void npc_manager_init(NPCManager *nm) {
    memset(nm, 0, sizeof(*nm));
    nm->dialog_active = false;
    nm->dialog_npc    = -1;
}

i32 npc_create(NPCManager *nm, const char *name, f32 x, f32 y,
               Color shirt, Color hair, i32 home_tx, i32 home_ty) {
    if (nm->count >= MAX_NPCS) return -1;
    i32 id = nm->count++;
    NPC *n = &nm->npcs[id];

    memset(n, 0, sizeof(*n));
    snprintf(n->name, sizeof(n->name), "%s", name);
    n->pos           = (Vec2f){ x, y };
    n->shirt_color   = shirt;
    n->hair_color    = hair;
    n->facing        = 0;  /* DIR_DOWN */
    n->active        = true;
    n->state         = NPC_STATE_PAUSED;
    n->home_tile     = (Vec2i){ home_tx, home_ty };
    n->target_tile   = (Vec2i){ home_tx, home_ty };
    n->pause_timer   = 2.0f;
    n->walk_speed    = 40.0f;
    n->anim_frame    = 0;
    n->anim_timer    = 0;

    return id;
}

void npc_set_dialog(NPCManager *nm, i32 id, const char **lines, i32 count) {
    if (id < 0 || id >= nm->count) return;
    NPC *n = &nm->npcs[id];
    n->dialog.line_count = min_i(count, MAX_DIALOG_LINES);
    for (i32 i = 0; i < n->dialog.line_count; i++) {
        snprintf(n->dialog.lines[i], MAX_LINE_LEN, "%s", lines[i]);
    }
}

/* Simple random patrol AI */
static void npc_pick_target(NPC *n) {
    /* Pick a random tile within 4 tiles of home */
    i32 dx = (rand() % 9) - 4;
    i32 dy = (rand() % 9) - 4;
    n->target_tile.x = n->home_tile.x + dx;
    n->target_tile.y = n->home_tile.y + dy;
    /* Clamp to map */
    n->target_tile.x = clamp_i(n->target_tile.x, 1, MAP_WIDTH - 2);
    n->target_tile.y = clamp_i(n->target_tile.y, 1, MAP_HEIGHT - 2);
}

static void npc_update_one(NPC *n, const Tilemap *map, f32 dt) {
    if (!n->active) return;

    switch (n->state) {
        case NPC_STATE_PAUSED: {
            n->pause_timer -= dt;
            if (n->pause_timer <= 0) {
                npc_pick_target(n);
                n->state = NPC_STATE_WALKING;
            }
            n->anim_frame = 0;
            break;
        }

        case NPC_STATE_WALKING: {
            f32 target_x = (f32)(n->target_tile.x * TILE_SIZE);
            f32 target_y = (f32)(n->target_tile.y * TILE_SIZE);
            f32 dx = target_x - n->pos.x;
            f32 dy = target_y - n->pos.y;
            f32 dist = (dx * dx + dy * dy);

            if (dist < 4.0f) {
                /* Arrived */
                n->pos.x = target_x;
                n->pos.y = target_y;
                n->state = NPC_STATE_PAUSED;
                n->pause_timer = 2.0f + (f32)(rand() % 30) / 10.0f;
                break;
            }

            /* Normalize and move */
            f32 len = 1.0f;
            if (dist > 0) {
                /* Simple sqrt approximation: just move on dominant axis */
                f32 abs_dx = dx < 0 ? -dx : dx;
                f32 abs_dy = dy < 0 ? -dy : dy;
                len = abs_dx + abs_dy;  /* Manhattan approx for simplicity */
            }
            if (len > 0) {
                f32 move_x = (dx / len) * n->walk_speed * dt;
                f32 move_y = (dy / len) * n->walk_speed * dt;

                /* Update facing */
                f32 abs_dx = dx < 0 ? -dx : dx;
                f32 abs_dy = dy < 0 ? -dy : dy;
                if (abs_dx > abs_dy) {
                    n->facing = dx > 0 ? 3 : 2;  /* RIGHT : LEFT */
                } else {
                    n->facing = dy > 0 ? 0 : 1;  /* DOWN : UP */
                }

                /* Check walkability before moving */
                f32 new_x = n->pos.x + move_x;
                f32 new_y = n->pos.y + move_y;
                i32 check_tx = (i32)(new_x + 8) / TILE_SIZE;
                i32 check_ty = (i32)(new_y + 8) / TILE_SIZE;

                if (tilemap_is_walkable(map, check_tx, check_ty)) {
                    n->pos.x = new_x;
                    n->pos.y = new_y;
                } else {
                    /* Blocked, pick new target */
                    n->state = NPC_STATE_PAUSED;
                    n->pause_timer = 1.0f;
                }
            }

            /* Animation */
            n->anim_timer += dt;
            if (n->anim_timer >= 0.2f) {
                n->anim_timer -= 0.2f;
                n->anim_frame = (n->anim_frame + 1) % 2;
            }
            break;
        }

        case NPC_STATE_IDLE:
            break;
    }
}

void npc_update_all(NPCManager *nm, const Tilemap *map, f32 dt) {
    if (nm->dialog_active) return;  /* freeze NPCs during dialog */
    for (i32 i = 0; i < nm->count; i++) {
        npc_update_one(&nm->npcs[i], map, dt);
    }
}

/* Simple NPC rendering: colored rectangle character */
static void npc_render_one(const NPC *n, RenderTarget *rt, Vec2i cam) {
    if (!n->active) return;

    i32 sx = (i32)n->pos.x - cam.x;
    i32 sy = (i32)n->pos.y - cam.y;

    /* Skip if off screen */
    if (sx < -16 || sx > rt->width || sy < -16 || sy > rt->height) return;

    /* Hair */
    Rect hair = { sx + 4, sy, 8, 4 };
    render_rect(rt, hair, n->hair_color);

    /* Head (skin) */
    Color skin = COLOR_RGB(240, 200, 160);
    Rect head = { sx + 4, sy + 4, 8, 4 };
    render_rect(rt, head, skin);

    /* Eyes */
    if (n->facing == 0) { /* down */
        render_pixel(rt, sx + 5, sy + 5, COLOR_BLACK);
        render_pixel(rt, sx + 10, sy + 5, COLOR_BLACK);
    }

    /* Body */
    Rect body = { sx + 3, sy + 8, 10, 5 };
    render_rect(rt, body, n->shirt_color);

    /* Legs */
    i32 leg_offset = (n->anim_frame == 1) ? 1 : 0;
    Rect leg_l = { sx + 4 - leg_offset, sy + 13, 3, 3 };
    Rect leg_r = { sx + 9 + leg_offset, sy + 13, 3, 3 };
    render_rect(rt, leg_l, COLOR_RGB(80, 60, 40));
    render_rect(rt, leg_r, COLOR_RGB(80, 60, 40));

    /* Name tag above head */
    i32 name_w = 0;
    for (const char *c = n->name; *c; c++) name_w += 6;
    name_w -= 1;
    font_render_text(rt, n->name, sx + 8 - name_w / 2, sy - 8, COLOR_WHITE);
}

/* font.h already included at top */

void npc_render_all(const NPCManager *nm, RenderTarget *rt, Vec2i cam_offset) {
    for (i32 i = 0; i < nm->count; i++) {
        npc_render_one(&nm->npcs[i], rt, cam_offset);
    }
}

i32 npc_find_at(const NPCManager *nm, i32 tx, i32 ty) {
    for (i32 i = 0; i < nm->count; i++) {
        if (!nm->npcs[i].active) continue;
        i32 ntx = (i32)(nm->npcs[i].pos.x + 8) / TILE_SIZE;
        i32 nty = (i32)(nm->npcs[i].pos.y + 8) / TILE_SIZE;
        /* Check adjacent tiles too (within 1 tile) */
        if (abs_i(ntx - tx) <= 1 && abs_i(nty - ty) <= 1) {
            return i;
        }
    }
    return -1;
}

void npc_start_dialog(NPCManager *nm, i32 npc_id) {
    if (npc_id < 0 || npc_id >= nm->count) return;
    NPC *n = &nm->npcs[npc_id];
    if (n->dialog.line_count == 0) return;

    nm->dialog_active = true;
    nm->dialog_npc    = npc_id;
    nm->dialog_line   = 0;

    /* Face NPC toward player */
    /* (simplified: just face down) */
}

bool npc_advance_dialog(NPCManager *nm) {
    if (!nm->dialog_active) return false;
    nm->dialog_line++;
    NPC *n = &nm->npcs[nm->dialog_npc];
    if (nm->dialog_line >= n->dialog.line_count) {
        nm->dialog_active = false;
        nm->dialog_npc    = -1;
        nm->dialog_line   = 0;
        return false;
    }
    return true;
}

const char *npc_get_current_line(const NPCManager *nm) {
    if (!nm->dialog_active || nm->dialog_npc < 0) return "";
    const NPC *n = &nm->npcs[nm->dialog_npc];
    if (nm->dialog_line >= n->dialog.line_count) return "";
    return n->dialog.lines[nm->dialog_line];
}

const char *npc_get_speaker_name(const NPCManager *nm) {
    if (!nm->dialog_active || nm->dialog_npc < 0) return "";
    return nm->npcs[nm->dialog_npc].name;
}
