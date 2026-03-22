#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>
#include <stdbool.h>

/* --- Key codes (macOS virtual key codes) --- */
#define KEY_A         0
#define KEY_S         1
#define KEY_D         2
#define KEY_W        13
#define KEY_E        14
#define KEY_Q        12
#define KEY_N        45
#define KEY_SPACE    49
#define KEY_ESCAPE   53
#define KEY_1        18
#define KEY_2        19
#define KEY_3        20
#define KEY_4        21
#define KEY_5        23
#define KEY_6        22
#define KEY_7        26
#define KEY_8        28
#define KEY_9        25
#define KEY_0        29
#define KEY_TAB      48
#define KEY_RETURN   36
#define KEY_F5       96
#define KEY_F9      101
#define KEY_MAX     128

/* --- Input state provided by platform --- */
typedef struct {
    bool keys_down[KEY_MAX];
    bool keys_down_prev[KEY_MAX];
} PlatformInput;

/* --- Pixel buffer --- */
typedef struct {
    uint32_t *pixels;   /* ARGB 0xAARRGGBB, row-major, top-left origin */
    int       width;
    int       height;
} PlatformFramebuffer;

/* --- Functions the GAME exports (called by platform) --- */
void game_init(PlatformFramebuffer *fb);
void game_update(PlatformInput *input, float dt);
void game_render(PlatformFramebuffer *fb);
void game_shutdown(void);

/* --- Functions the PLATFORM exports (called by game) --- */
void     platform_quit(void);
uint64_t platform_get_ticks_us(void);

#endif
