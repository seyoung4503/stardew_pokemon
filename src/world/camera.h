#ifndef CAMERA_H
#define CAMERA_H

#include "../core/types.h"
#include "../core/constants.h"

typedef struct {
    Vec2f target;
    Vec2i offset;    /* top-left world pixel visible on screen */
} Camera;

void camera_init(Camera *cam);
void camera_follow(Camera *cam, Vec2f target, i32 map_w_px, i32 map_h_px);

static inline Vec2i world_to_screen(Vec2i world, Vec2i cam_offset) {
    return (Vec2i){ world.x - cam_offset.x, world.y - cam_offset.y };
}

#endif
