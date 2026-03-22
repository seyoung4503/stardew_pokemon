#ifndef RENDERER_H
#define RENDERER_H

#include "../core/types.h"

/* Sprite: rectangular block of ARGB pixels */
typedef struct {
    const u32 *pixels;
    i32 width;
    i32 height;
} Sprite;

/* Render target wraps the pixel buffer */
typedef struct {
    u32 *pixels;
    i32  width;
    i32  height;
} RenderTarget;

/* Core rendering functions */
void render_clear(RenderTarget *rt, Color color);
void render_pixel(RenderTarget *rt, i32 x, i32 y, Color color);
void render_rect(RenderTarget *rt, Rect rect, Color color);
void render_rect_outline(RenderTarget *rt, Rect rect, Color color, i32 thickness);
void render_sprite(RenderTarget *rt, const Sprite *sprite, i32 x, i32 y);
void render_sprite_region(RenderTarget *rt, const u32 *sheet_pixels,
                          i32 sheet_width, i32 src_x, i32 src_y,
                          i32 src_w, i32 src_h, i32 dst_x, i32 dst_y);
void render_line_h(RenderTarget *rt, i32 x, i32 y, i32 len, Color color);
void render_line_v(RenderTarget *rt, i32 x, i32 y, i32 len, Color color);
void render_tint_screen(RenderTarget *rt, Color tint);

#endif
