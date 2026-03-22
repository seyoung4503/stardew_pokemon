#include "crop.h"
#include "../rendering/sprites.h"
#include "../core/constants.h"
#include <string.h>

i32 crop_days_for_type(CropType type) {
    switch (type) {
        case CROP_PARSNIP:      return PARSNIP_GROW_DAYS;
        case CROP_POTATO:       return POTATO_GROW_DAYS;
        case CROP_MELON:        return 8;
        case CROP_CORN:         return 6;
        case CROP_PUMPKIN:      return 10;
        case CROP_CAULIFLOWER:  return CAULIFLOWER_GROW_DAYS;
        default:                return 4;
    }
}

void crop_manager_init(CropManager *cm) {
    memset(cm, 0, sizeof(*cm));
    cm->count = 0;
}

i32 crop_create(CropManager *cm, CropType type, i32 tx, i32 ty) {
    /* Find free slot */
    for (i32 i = 0; i < MAX_CROPS; i++) {
        if (!cm->crops[i].active) {
            Crop *c = &cm->crops[i];
            c->type          = type;
            c->stage         = CROP_STAGE_SEED;
            c->tile_x        = tx;
            c->tile_y        = ty;
            c->days_to_mature = crop_days_for_type(type);
            c->current_growth = 0;
            c->watered_today  = false;
            c->active         = true;
            if (i >= cm->count) cm->count = i + 1;
            return i;
        }
    }
    return -1;  /* no free slots */
}

void crop_water(CropManager *cm, i32 crop_id) {
    if (crop_id < 0 || crop_id >= MAX_CROPS) return;
    Crop *c = &cm->crops[crop_id];
    if (c->active) {
        c->watered_today = true;
    }
}

bool crop_is_harvestable(const Crop *c) {
    return c->active && c->stage == CROP_STAGE_MATURE;
}

void crop_harvest(CropManager *cm, i32 crop_id) {
    if (crop_id < 0 || crop_id >= MAX_CROPS) return;
    cm->crops[crop_id].active = false;
}

void crop_advance_day(CropManager *cm) {
    for (i32 i = 0; i < cm->count; i++) {
        Crop *c = &cm->crops[i];
        if (!c->active) continue;

        if (c->watered_today) {
            c->current_growth++;
        }
        c->watered_today = false;

        /* Update growth stage */
        if (c->days_to_mature <= 0) continue;
        f32 progress = (f32)c->current_growth / (f32)c->days_to_mature;
        if (progress >= 1.0f)       c->stage = CROP_STAGE_MATURE;
        else if (progress >= 0.5f)  c->stage = CROP_STAGE_GROWING;
        else if (progress > 0.0f)   c->stage = CROP_STAGE_SPROUT;
        else                        c->stage = CROP_STAGE_SEED;
    }
}

i32 crop_find_at(const CropManager *cm, i32 tx, i32 ty) {
    for (i32 i = 0; i < cm->count; i++) {
        if (cm->crops[i].active &&
            cm->crops[i].tile_x == tx &&
            cm->crops[i].tile_y == ty) {
            return i;
        }
    }
    return -1;
}

/* Sprite per crop stage */
static const Sprite *crop_stage_sprite(CropStage stage) {
    switch (stage) {
        case CROP_STAGE_SEED:    return &sprite_crop_seed;
        case CROP_STAGE_SPROUT:  return &sprite_crop_sprout;
        case CROP_STAGE_GROWING: return &sprite_crop_growing;
        case CROP_STAGE_MATURE:  return &sprite_crop_mature;
        default:                 return &sprite_crop_seed;
    }
}

void crop_render_all(const CropManager *cm, RenderTarget *rt, Vec2i cam_offset) {
    for (i32 i = 0; i < cm->count; i++) {
        const Crop *c = &cm->crops[i];
        if (!c->active) continue;

        const Sprite *spr = crop_stage_sprite(c->stage);
        i32 sx = c->tile_x * TILE_SIZE - cam_offset.x;
        i32 sy = c->tile_y * TILE_SIZE - cam_offset.y;
        render_sprite(rt, spr, sx, sy);
    }
}
