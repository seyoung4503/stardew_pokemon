#include "camera.h"
#include "../core/math_util.h"

void camera_init(Camera *cam) {
    cam->target = (Vec2f){0, 0};
    cam->offset = (Vec2i){0, 0};
}

void camera_follow(Camera *cam, Vec2f target, i32 map_w_px, i32 map_h_px) {
    cam->target = target;

    f32 cx = target.x - (f32)(INTERNAL_WIDTH / 2);
    f32 cy = target.y - (f32)(INTERNAL_HEIGHT / 2);

    i32 max_x = map_w_px - INTERNAL_WIDTH;
    i32 max_y = map_h_px - INTERNAL_HEIGHT;

    cam->offset.x = clamp_i((i32)cx, 0, max_x > 0 ? max_x : 0);
    cam->offset.y = clamp_i((i32)cy, 0, max_y > 0 ? max_y : 0);
}
