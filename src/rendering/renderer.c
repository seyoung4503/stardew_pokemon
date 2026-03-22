#include "renderer.h"
#include "../core/math_util.h"
#include <string.h>

void render_clear(RenderTarget *rt, Color color) {
    i32 total = rt->width * rt->height;
    for (i32 i = 0; i < total; i++) {
        rt->pixels[i] = color;
    }
}

void render_pixel(RenderTarget *rt, i32 x, i32 y, Color color) {
    if (x >= 0 && x < rt->width && y >= 0 && y < rt->height) {
        rt->pixels[y * rt->width + x] = color;
    }
}

void render_rect(RenderTarget *rt, Rect rect, Color color) {
    i32 x0 = max_i(rect.x, 0);
    i32 y0 = max_i(rect.y, 0);
    i32 x1 = min_i(rect.x + rect.w, rt->width);
    i32 y1 = min_i(rect.y + rect.h, rt->height);

    for (i32 y = y0; y < y1; y++) {
        for (i32 x = x0; x < x1; x++) {
            rt->pixels[y * rt->width + x] = color;
        }
    }
}

void render_rect_outline(RenderTarget *rt, Rect rect, Color color, i32 thickness) {
    for (i32 t = 0; t < thickness; t++) {
        /* Top */
        render_line_h(rt, rect.x - t, rect.y - t, rect.w + t * 2, color);
        /* Bottom */
        render_line_h(rt, rect.x - t, rect.y + rect.h - 1 + t, rect.w + t * 2, color);
        /* Left */
        render_line_v(rt, rect.x - t, rect.y - t, rect.h + t * 2, color);
        /* Right */
        render_line_v(rt, rect.x + rect.w - 1 + t, rect.y - t, rect.h + t * 2, color);
    }
}

void render_sprite(RenderTarget *rt, const Sprite *sprite, i32 dx, i32 dy) {
    for (i32 sy = 0; sy < sprite->height; sy++) {
        i32 py = dy + sy;
        if (py < 0 || py >= rt->height) continue;
        for (i32 sx = 0; sx < sprite->width; sx++) {
            i32 px = dx + sx;
            if (px < 0 || px >= rt->width) continue;
            u32 src_pixel = sprite->pixels[sy * sprite->width + sx];
            /* Alpha test: draw if not fully transparent */
            if ((src_pixel >> 24) > 0) {
                rt->pixels[py * rt->width + px] = src_pixel;
            }
        }
    }
}

void render_sprite_region(RenderTarget *rt, const u32 *sheet_pixels,
                          i32 sheet_width, i32 src_x, i32 src_y,
                          i32 src_w, i32 src_h, i32 dst_x, i32 dst_y) {
    for (i32 y = 0; y < src_h; y++) {
        i32 py = dst_y + y;
        if (py < 0 || py >= rt->height) continue;
        for (i32 x = 0; x < src_w; x++) {
            i32 px = dst_x + x;
            if (px < 0 || px >= rt->width) continue;
            u32 src_pixel = sheet_pixels[(src_y + y) * sheet_width + (src_x + x)];
            if ((src_pixel >> 24) > 0) {
                rt->pixels[py * rt->width + px] = src_pixel;
            }
        }
    }
}

void render_line_h(RenderTarget *rt, i32 x, i32 y, i32 len, Color color) {
    if (y < 0 || y >= rt->height) return;
    i32 x0 = max_i(x, 0);
    i32 x1 = min_i(x + len, rt->width);
    for (i32 i = x0; i < x1; i++) {
        rt->pixels[y * rt->width + i] = color;
    }
}

void render_line_v(RenderTarget *rt, i32 x, i32 y, i32 len, Color color) {
    if (x < 0 || x >= rt->width) return;
    i32 y0 = max_i(y, 0);
    i32 y1 = min_i(y + len, rt->height);
    for (i32 i = y0; i < y1; i++) {
        rt->pixels[i * rt->width + x] = color;
    }
}

void render_tint_screen(RenderTarget *rt, Color tint) {
    u8 ta = (tint >> 24) & 0xFF;
    if (ta == 0) return;  /* fully transparent tint = no-op */

    u8 tr = (tint >> 16) & 0xFF;
    u8 tg = (tint >> 8)  & 0xFF;
    u8 tb = tint & 0xFF;

    i32 total = rt->width * rt->height;
    for (i32 i = 0; i < total; i++) {
        u32 px = rt->pixels[i];
        u8 pr = (px >> 16) & 0xFF;
        u8 pg = (px >> 8)  & 0xFF;
        u8 pb = px & 0xFF;

        u8 rr = (u8)((pr * (255 - ta) + tr * ta) / 255);
        u8 rg = (u8)((pg * (255 - ta) + tg * ta) / 255);
        u8 rb = (u8)((pb * (255 - ta) + tb * ta) / 255);

        rt->pixels[i] = (0xFFu << 24) | ((u32)rr << 16) | ((u32)rg << 8) | (u32)rb;
    }
}
