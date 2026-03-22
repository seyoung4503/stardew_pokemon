#ifndef FONT_H
#define FONT_H

#include "../core/types.h"
#include "../rendering/renderer.h"

#define FONT_CHAR_W  5
#define FONT_CHAR_H  7
#define FONT_SPACING 1

/* Render a string at (x, y) with the given color */
void font_render_text(RenderTarget *rt, const char *text, i32 x, i32 y, Color color);

/* Render a single character */
void font_render_char(RenderTarget *rt, char c, i32 x, i32 y, Color color);

/* Get the pixel width of a string */
i32 font_text_width(const char *text);

#endif
