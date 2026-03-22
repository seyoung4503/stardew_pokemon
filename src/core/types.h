#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;
typedef int8_t    i8;
typedef int16_t   i16;
typedef int32_t   i32;
typedef int64_t   i64;
typedef float     f32;
typedef double    f64;

typedef struct { i32 x, y; }       Vec2i;
typedef struct { f32 x, y; }       Vec2f;
typedef struct { i32 x, y, w, h; } Rect;
typedef u32 Color;

#define COLOR_RGBA(r,g,b,a) (((u32)(a)<<24)|((u32)(r)<<16)|((u32)(g)<<8)|(u32)(b))
#define COLOR_RGB(r,g,b)    COLOR_RGBA(r,g,b,255)

#define COLOR_BLACK       COLOR_RGB(0, 0, 0)
#define COLOR_WHITE       COLOR_RGB(255, 255, 255)
#define COLOR_RED         COLOR_RGB(255, 0, 0)
#define COLOR_GREEN       COLOR_RGB(0, 200, 0)
#define COLOR_BLUE        COLOR_RGB(0, 0, 255)
#define COLOR_DARK_GREEN  COLOR_RGB(34, 120, 50)
#define COLOR_BROWN       COLOR_RGB(139, 90, 43)
#define COLOR_DARK_BROWN  COLOR_RGB(100, 60, 20)
#define COLOR_YELLOW      COLOR_RGB(255, 220, 50)
#define COLOR_WATER_BLUE  COLOR_RGB(60, 120, 200)
#define COLOR_GRAY        COLOR_RGB(128, 128, 128)
#define COLOR_DARK_GRAY   COLOR_RGB(64, 64, 64)
#define COLOR_TRANSPARENT 0x00000000

#endif
