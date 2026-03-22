#include "sprites.h"
#include "../core/types.h"

/*
 * Improved 16x16 pixel art sprites.
 * ARGB 0xAARRGGBB, row-major, top-left origin.
 * 0x00000000 = fully transparent
 */

#define __ 0x00000000

/* ========== PLAYER COLOR PALETTE ========== */
#define H1 0xFF6B3A1F  /* hair dark auburn */
#define H2 0xFF8B4E2B  /* hair mid */
#define H3 0xFFA06035  /* hair highlight */
#define S1 0xFFE8C49A  /* skin base */
#define S2 0xFFD4A878  /* skin shadow */
#define S3 0xFFF0D4B0  /* skin highlight */
#define EE 0xFF2C1810  /* eyes dark */
#define EM 0xFF483020  /* eye mid */
#define MB 0xFFCC8870  /* mouth/nose */
#define C1 0xFF2255AA  /* shirt/coat base */
#define C2 0xFF1A4488  /* shirt shadow */
#define C3 0xFF3366BB  /* shirt highlight */
#define C4 0xFF4477CC  /* shirt bright */
#define P1 0xFF554433  /* pants base */
#define P2 0xFF443322  /* pants shadow */
#define P3 0xFF665544  /* pants highlight */
#define B1 0xFF443322  /* boots base */
#define B2 0xFF332211  /* boots dark */
#define B3 0xFF554433  /* boots highlight */
#define BL 0xFF1A1A2E  /* belt/outline */

/* --- PLAYER DOWN FRAME 0 --- */
static const u32 player_down_0_data[16 * 16] = {
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, S2, S1, S1, S1, S1, S1, S1, S2, __, __, __, __,
    __, __, __, __, S1, EE, S3, S1, S1, S3, EE, S1, __, __, __, __,
    __, __, __, __, S2, S1, S1, MB, MB, S1, S1, S2, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C3, C1, C2, BL, __, __, __, __,
    __, __, __, S2, C2, C1, C1, C3, C3, C1, C1, C2, S2, __, __, __,
    __, __, __, S1, C2, C1, C3, C4, C4, C3, C1, C2, S1, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C1, C2, BL, __, __, __, __,
    __, __, __, __, __, P2, P1, P1, P1, P1, P2, __, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P3, P1, P2, __, __, __, __, __,
    __, __, __, __, __, B2, B1, __, __, B1, B2, __, __, __, __, __,
    __, __, __, __, __, B2, B3, __, __, B3, B2, __, __, __, __, __,
};

/* --- PLAYER DOWN FRAME 1 (walk) --- */
static const u32 player_down_1_data[16 * 16] = {
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, S2, S1, S1, S1, S1, S1, S1, S2, __, __, __, __,
    __, __, __, __, S1, EE, S3, S1, S1, S3, EE, S1, __, __, __, __,
    __, __, __, __, S2, S1, S1, MB, MB, S1, S1, S2, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C3, C1, C2, BL, __, __, __, __,
    __, __, __, S2, C2, C1, C1, C3, C3, C1, C1, C2, S2, __, __, __,
    __, __, __, S1, C2, C1, C3, C4, C4, C3, C1, C2, S1, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C1, C2, BL, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P3, P1, P2, __, __, __, __, __,
    __, __, __, __, P2, P1, __, __, __, __, P1, P2, __, __, __, __,
    __, __, __, __, B2, B1, __, __, __, __, B1, B2, __, __, __, __,
    __, __, __, B2, B3, __, __, __, __, __, __, B3, B2, __, __, __,
};

/* --- PLAYER UP FRAME 0 --- */
static const u32 player_up_0_data[16 * 16] = {
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H3, H3, H3, H3, H3, H3, H1, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C3, C1, C2, BL, __, __, __, __,
    __, __, __, S2, C2, C1, C1, C1, C1, C1, C1, C2, S2, __, __, __,
    __, __, __, S1, C2, C1, C1, C1, C1, C1, C1, C2, S1, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C1, C2, BL, __, __, __, __,
    __, __, __, __, __, P2, P1, P1, P1, P1, P2, __, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P3, P1, P2, __, __, __, __, __,
    __, __, __, __, __, B2, B1, __, __, B1, B2, __, __, __, __, __,
    __, __, __, __, __, B2, B3, __, __, B3, B2, __, __, __, __, __,
};

/* --- PLAYER UP FRAME 1 --- */
static const u32 player_up_1_data[16 * 16] = {
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H3, H3, H3, H3, H3, H3, H1, __, __, __, __,
    __, __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, H1, H2, H2, H2, H2, H2, H2, H1, __, __, __, __,
    __, __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C3, C1, C2, BL, __, __, __, __,
    __, __, __, S2, C2, C1, C1, C1, C1, C1, C1, C2, S2, __, __, __,
    __, __, __, S1, C2, C1, C1, C1, C1, C1, C1, C2, S1, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C1, C2, BL, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P3, P1, P2, __, __, __, __, __,
    __, __, __, __, P2, P1, __, __, __, __, P1, P2, __, __, __, __,
    __, __, __, __, B2, B1, __, __, __, __, B1, B2, __, __, __, __,
    __, __, __, B2, B3, __, __, __, __, __, __, B3, B2, __, __, __,
};

/* --- PLAYER LEFT FRAME 0 --- */
static const u32 player_left_0_data[16 * 16] = {
    __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __, __,
    __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __, __,
    __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __, __,
    __, __, __, H1, H2, H2, H2, H2, H2, H2, __, __, __, __, __, __,
    __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __, __,
    __, __, __, __, EE, S1, S3, S1, S1, S2, __, __, __, __, __, __,
    __, __, __, __, S2, S1, MB, S1, S2, __, __, __, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S2, __, __, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C1, C2, BL, __, __, __, __, __,
    __, __, __, S1, C2, C1, C3, C3, C1, C1, C2, __, __, __, __, __,
    __, __, __, __, C2, C1, C3, C4, C3, C1, C2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C2, BL, __, __, __, __, __,
    __, __, __, __, __, P2, P1, P1, P1, P2, __, __, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P1, P2, __, __, __, __, __, __,
    __, __, __, __, __, B2, B1, __, B1, B2, __, __, __, __, __, __,
    __, __, __, __, __, B2, B3, __, B3, B2, __, __, __, __, __, __,
};

/* --- PLAYER LEFT FRAME 1 --- */
static const u32 player_left_1_data[16 * 16] = {
    __, __, __, __, H1, H2, H2, H2, H2, H1, __, __, __, __, __, __,
    __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __, __,
    __, __, __, H1, H2, H3, H3, H3, H3, H2, H1, __, __, __, __, __,
    __, __, __, H1, H2, H2, H2, H2, H2, H2, __, __, __, __, __, __,
    __, __, __, __, S2, S1, S1, S1, S1, S2, __, __, __, __, __, __,
    __, __, __, __, EE, S1, S3, S1, S1, S2, __, __, __, __, __, __,
    __, __, __, __, S2, S1, MB, S1, S2, __, __, __, __, __, __, __,
    __, __, __, __, __, S2, S1, S1, S2, __, __, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C3, C1, C2, BL, __, __, __, __, __,
    __, __, __, S1, C2, C1, C3, C3, C1, C1, C2, __, __, __, __, __,
    __, __, __, __, C2, C1, C3, C4, C3, C1, C2, __, __, __, __, __,
    __, __, __, __, BL, C2, C1, C1, C1, C2, BL, __, __, __, __, __,
    __, __, __, __, __, P2, P1, P3, P1, P2, __, __, __, __, __, __,
    __, __, __, __, P2, P1, __, __, __, P1, P2, __, __, __, __, __,
    __, __, __, __, B2, B1, __, __, __, B1, B2, __, __, __, __, __,
    __, __, __, B2, B3, __, __, __, __, __, B3, __, __, __, __, __,
};

/* Right = mirror of left (reuse data) */
#define player_right_0_data player_left_0_data
#define player_right_1_data player_left_1_data

const Sprite sprite_player_down_0  = { player_down_0_data,  16, 16 };
const Sprite sprite_player_down_1  = { player_down_1_data,  16, 16 };
const Sprite sprite_player_up_0    = { player_up_0_data,    16, 16 };
const Sprite sprite_player_up_1    = { player_up_1_data,    16, 16 };
const Sprite sprite_player_left_0  = { player_left_0_data,  16, 16 };
const Sprite sprite_player_left_1  = { player_left_1_data,  16, 16 };
const Sprite sprite_player_right_0 = { player_right_0_data, 16, 16 };
const Sprite sprite_player_right_1 = { player_right_1_data, 16, 16 };

/* ========== TILE PALETTE ========== */

/* Grass - lush with flowers and varied tones */
#define GA 0xFF3DA54E  /* grass base */
#define GB 0xFF4DB85A  /* grass light */
#define GC 0xFF2E8B3A  /* grass dark */
#define GD 0xFF5CC86A  /* grass bright highlight */
#define GF 0xFFE8D848  /* flower yellow */
#define GR 0xFFE05050  /* flower red */

static const u32 tile_grass_data[16 * 16] = {
    GA, GA, GB, GA, GA, GC, GA, GA, GA, GB, GA, GA, GC, GA, GA, GA,
    GA, GC, GA, GA, GB, GA, GA, GA, GC, GA, GA, GB, GA, GA, GA, GC,
    GA, GA, GA, GD, GA, GA, GA, GB, GA, GA, GA, GA, GA, GD, GA, GA,
    GB, GA, GA, GA, GA, GA, GC, GA, GA, GA, GF, GA, GA, GA, GA, GB,
    GA, GA, GC, GA, GA, GA, GA, GA, GA, GA, GA, GA, GA, GA, GC, GA,
    GA, GA, GA, GA, GB, GA, GA, GD, GA, GA, GA, GC, GA, GA, GA, GA,
    GC, GA, GA, GA, GA, GA, GA, GA, GA, GB, GA, GA, GA, GA, GA, GA,
    GA, GB, GA, GR, GA, GA, GC, GA, GA, GA, GA, GA, GD, GA, GB, GA,
    GA, GA, GA, GA, GA, GA, GA, GA, GC, GA, GA, GA, GA, GA, GA, GA,
    GA, GA, GA, GA, GA, GD, GA, GA, GA, GA, GA, GA, GA, GA, GA, GC,
    GA, GC, GA, GA, GA, GA, GA, GA, GA, GB, GA, GA, GA, GC, GA, GA,
    GA, GA, GA, GB, GA, GA, GA, GA, GA, GA, GA, GF, GA, GA, GA, GA,
    GD, GA, GA, GA, GA, GC, GA, GB, GA, GA, GA, GA, GA, GA, GA, GA,
    GA, GA, GA, GA, GA, GA, GA, GA, GA, GA, GC, GA, GA, GA, GD, GA,
    GA, GA, GC, GA, GA, GA, GA, GA, GD, GA, GA, GA, GA, GC, GA, GA,
    GA, GB, GA, GA, GC, GA, GA, GA, GA, GA, GA, GA, GB, GA, GA, GA,
};

/* Dirt - warm brown with pebbles */
#define DA 0xFF9B7850  /* dirt base */
#define DB 0xFFAB8860  /* dirt light */
#define DC 0xFF8B6840  /* dirt dark */
#define DD 0xFF7B5830  /* dirt shadow */
#define DP 0xFFA89878  /* pebble */

static const u32 tile_dirt_data[16 * 16] = {
    DA, DA, DB, DA, DA, DC, DA, DA, DA, DA, DB, DA, DA, DC, DA, DA,
    DA, DC, DA, DA, DA, DA, DA, DB, DA, DA, DA, DA, DA, DA, DA, DC,
    DA, DA, DA, DP, DA, DA, DA, DA, DA, DC, DA, DA, DA, DA, DB, DA,
    DB, DA, DA, DA, DA, DA, DC, DA, DA, DA, DA, DA, DP, DA, DA, DA,
    DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DC, DA,
    DA, DC, DA, DA, DB, DA, DA, DA, DP, DA, DA, DA, DA, DA, DA, DA,
    DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DB, DA, DA, DA, DA, DA,
    DA, DA, DP, DA, DA, DC, DA, DA, DA, DA, DA, DA, DA, DC, DA, DA,
    DC, DA, DA, DA, DA, DA, DA, DB, DA, DA, DA, DA, DA, DA, DA, DA,
    DA, DA, DA, DA, DA, DA, DA, DA, DA, DA, DP, DA, DA, DA, DA, DC,
    DA, DB, DA, DA, DA, DA, DC, DA, DA, DA, DA, DA, DA, DB, DA, DA,
    DA, DA, DA, DA, DP, DA, DA, DA, DA, DC, DA, DA, DA, DA, DA, DA,
    DA, DA, DC, DA, DA, DA, DA, DA, DA, DA, DA, DA, DC, DA, DA, DA,
    DA, DA, DA, DA, DA, DA, DA, DA, DP, DA, DA, DA, DA, DA, DA, DB,
    DB, DA, DA, DA, DA, DC, DA, DA, DA, DA, DA, DA, DA, DA, DC, DA,
    DA, DA, DA, DC, DA, DA, DA, DA, DA, DA, DB, DA, DA, DA, DA, DA,
};

/* Tilled dry - row furrows with detail */
#define TA 0xFF7B5B30  /* tilled base */
#define TB 0xFF6B4B20  /* tilled dark furrow */
#define TC 0xFF8B6B40  /* tilled ridge */
#define TD 0xFF5B3B10  /* deep shadow */

static const u32 tile_tilled_dry_data[16 * 16] = {
    TC, TC, TC, TA, TA, TC, TC, TA, TA, TC, TC, TA, TA, TC, TC, TC,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TC, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TA, TC, TC, TC,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
    TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB, TB, TD, TB,
    TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA, TA,
};

/* Tilled wet - darker, moist */
#define WA 0xFF5B4020  /* wet base */
#define WB 0xFF4B3018  /* wet furrow */
#define WC 0xFF6B5030  /* wet ridge */
#define WD 0xFF3B2010  /* wet deep */

static const u32 tile_tilled_wet_data[16 * 16] = {
    WC, WC, WC, WA, WA, WC, WC, WA, WA, WC, WC, WA, WA, WC, WC, WC,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WC, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WA, WC, WC, WC,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
    WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB, WB, WD, WB,
    WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA, WA,
};

/* Water - animated-looking with depth */
#define WR 0xFF2868B8  /* water deep */
#define WS 0xFF3878C8  /* water mid */
#define WT 0xFF4888D8  /* water surface */
#define WU 0xFF5898E8  /* water highlight */
#define WV 0xFF68A8F0  /* water bright */

static const u32 tile_water_data[16 * 16] = {
    WS, WS, WS, WT, WS, WS, WS, WS, WS, WS, WT, WS, WS, WS, WS, WS,
    WS, WS, WT, WU, WT, WS, WS, WS, WS, WT, WU, WT, WS, WS, WS, WS,
    WS, WS, WS, WT, WS, WS, WS, WS, WS, WS, WT, WS, WS, WS, WS, WS,
    WS, WS, WS, WS, WS, WS, WR, WS, WS, WS, WS, WS, WS, WR, WS, WS,
    WR, WS, WS, WS, WS, WR, WR, WR, WS, WS, WS, WS, WS, WS, WS, WR,
    WS, WS, WS, WS, WS, WS, WR, WS, WS, WS, WS, WS, WS, WS, WS, WS,
    WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS,
    WS, WT, WU, WT, WS, WS, WS, WS, WS, WS, WS, WT, WU, WT, WS, WS,
    WS, WS, WT, WS, WS, WS, WS, WS, WS, WS, WS, WS, WT, WS, WS, WS,
    WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS,
    WS, WS, WS, WS, WS, WS, WT, WU, WV, WT, WS, WS, WS, WS, WS, WS,
    WR, WS, WS, WS, WS, WS, WS, WT, WU, WS, WS, WS, WS, WS, WS, WR,
    WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS,
    WS, WS, WS, WR, WS, WS, WS, WS, WS, WS, WR, WS, WS, WS, WS, WS,
    WS, WT, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WS, WT, WS, WS,
    WS, WU, WT, WS, WS, WS, WS, WR, WS, WS, WS, WS, WT, WU, WS, WS,
};

/* Fence - wooden fence post with crossbar */
#define FA 0xFFA08050  /* wood base */
#define FB 0xFF887040  /* wood shadow */
#define FC 0xFFB89060  /* wood highlight */
#define FD 0xFF705830  /* wood dark */
#define FE 0xFFC0A070  /* wood top */

static const u32 tile_fence_data[16 * 16] = {
    __, __, __, __, FE, FC, FC, FC, FC, FC, FC, FE, __, __, __, __,
    __, __, __, __, FD, FA, FA, FC, FC, FA, FA, FD, __, __, __, __,
    __, __, __, __, FD, FA, FB, FA, FA, FB, FA, FD, __, __, __, __,
    __, __, __, __, FD, FA, FA, FA, FA, FA, FA, FD, __, __, __, __,
    __, __, __, __, FD, FD, FD, FD, FD, FD, FD, FD, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FD, FB, FB, FD, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FD, FB, FB, FD, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    __, __, __, __, __, __, FA, FB, FB, FA, __, __, __, __, __, __,
    GA, GA, GC, GA, GA, GA, FD, GA, GA, FD, GA, GA, GC, GA, GA, GA,
};

/* Path - cobblestone */
#define PA 0xFFCBB898  /* path base */
#define PB 0xFFBBA888  /* path mortar */
#define PC 0xFFD8C8A8  /* path light stone */
#define PD 0xFFAA9878  /* path dark stone */

static const u32 tile_path_data[16 * 16] = {
    PA, PA, PA, PB, PA, PA, PC, PB, PA, PA, PA, PB, PC, PA, PA, PA,
    PA, PC, PA, PB, PA, PA, PA, PB, PA, PC, PA, PB, PA, PA, PA, PA,
    PA, PA, PA, PB, PA, PD, PA, PB, PA, PA, PA, PB, PA, PD, PA, PA,
    PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB,
    PA, PA, PD, PB, PA, PA, PA, PB, PA, PA, PD, PB, PA, PA, PA, PA,
    PA, PA, PA, PB, PC, PA, PA, PB, PA, PA, PA, PB, PC, PA, PA, PA,
    PA, PD, PA, PB, PA, PA, PA, PB, PA, PD, PA, PB, PA, PA, PA, PD,
    PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB,
    PA, PA, PA, PB, PA, PD, PA, PB, PA, PA, PA, PB, PA, PD, PA, PA,
    PC, PA, PA, PB, PA, PA, PA, PB, PC, PA, PA, PB, PA, PA, PA, PC,
    PA, PA, PA, PB, PA, PA, PD, PB, PA, PA, PA, PB, PA, PA, PD, PA,
    PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB,
    PA, PD, PA, PB, PA, PA, PA, PB, PA, PD, PA, PB, PA, PA, PA, PA,
    PA, PA, PA, PB, PA, PA, PC, PB, PA, PA, PA, PB, PA, PA, PC, PA,
    PA, PA, PA, PB, PD, PA, PA, PB, PA, PA, PA, PB, PD, PA, PA, PA,
    PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB, PB,
};

const Sprite sprite_tile_grass      = { tile_grass_data,       16, 16 };
const Sprite sprite_tile_dirt        = { tile_dirt_data,         16, 16 };
const Sprite sprite_tile_tilled_dry  = { tile_tilled_dry_data,   16, 16 };
const Sprite sprite_tile_tilled_wet  = { tile_tilled_wet_data,   16, 16 };
const Sprite sprite_tile_water       = { tile_water_data,        16, 16 };
const Sprite sprite_tile_fence       = { tile_fence_data,        16, 16 };
const Sprite sprite_tile_path        = { tile_path_data,         16, 16 };

/* Shop tile - purple/red awning */
#define XA 0xFFAA3355  /* awning red */
#define XB 0xFF882244  /* awning dark */
#define XC 0xFFCC5577  /* awning light */
#define XD 0xFFDDBB88  /* shop wall */
#define XE 0xFFCCAA77  /* shop wall dark */
#define XF 0xFF4488CC  /* window */

static const u32 tile_shop_data[16 * 16] = {
    XB, XA, XC, XA, XB, XA, XC, XA, XB, XA, XC, XA, XB, XA, XC, XA,
    XA, XC, XA, XB, XA, XC, XA, XB, XA, XC, XA, XB, XA, XC, XA, XB,
    XB, XA, XB, XA, XB, XA, XB, XA, XB, XA, XB, XA, XB, XA, XB, XA,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
    XD, XD, XE, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XE, XD, XD,
    XD, XD, XD, XD, XF, XF, XF, XD, XD, XF, XF, XF, XD, XD, XD, XD,
    XD, XD, XD, XD, XF, XF, XF, XD, XD, XF, XF, XF, XD, XD, XD, XD,
    XD, XD, XD, XD, XF, XF, XF, XD, XD, XF, XF, XF, XD, XD, XD, XD,
    XD, XD, XE, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XE, XD, XD,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
    XE, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XE,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
    XD, XE, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XE, XD,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
    XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD, XD,
};

const Sprite sprite_tile_shop       = { tile_shop_data,         16, 16 };

/* Cave floor - dark stone */
#define VA 0xFF4A4450  /* cave floor base */
#define VB 0xFF3A3440  /* cave floor dark */
#define VC 0xFF5A5460  /* cave floor light */
#define VD 0xFF2A2430  /* cave shadow */

static const u32 tile_cave_floor_data[16 * 16] = {
    VA, VA, VB, VA, VA, VA, VC, VA, VA, VA, VB, VA, VA, VA, VA, VA,
    VA, VA, VA, VA, VC, VA, VA, VA, VA, VA, VA, VA, VC, VA, VA, VB,
    VA, VB, VA, VA, VA, VA, VA, VB, VA, VA, VA, VA, VA, VA, VA, VA,
    VA, VA, VA, VA, VA, VA, VA, VA, VA, VB, VA, VA, VA, VA, VB, VA,
    VA, VA, VA, VD, VA, VA, VA, VA, VA, VA, VA, VA, VD, VA, VA, VA,
    VA, VA, VA, VA, VA, VA, VB, VA, VA, VA, VA, VA, VA, VA, VA, VA,
    VC, VA, VA, VA, VA, VA, VA, VA, VA, VC, VA, VA, VA, VA, VA, VC,
    VA, VA, VA, VA, VB, VA, VA, VA, VA, VA, VA, VB, VA, VA, VA, VA,
    VA, VA, VB, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VB, VA, VA,
    VA, VA, VA, VA, VA, VA, VA, VD, VA, VA, VA, VA, VA, VA, VA, VA,
    VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VB,
    VB, VA, VA, VC, VA, VA, VA, VA, VA, VC, VA, VA, VA, VA, VA, VA,
    VA, VA, VA, VA, VA, VB, VA, VA, VA, VA, VA, VA, VB, VA, VA, VA,
    VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA,
    VA, VD, VA, VA, VA, VA, VA, VA, VB, VA, VA, VA, VA, VD, VA, VA,
    VA, VA, VA, VA, VB, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA,
};

/* Cave wall - dark rock */
#define VW 0xFF2A2030  /* wall base */
#define VX 0xFF3A3040  /* wall mid */
#define VY 0xFF1A1020  /* wall dark */

static const u32 tile_cave_wall_data[16 * 16] = {
    VY, VW, VW, VX, VW, VY, VW, VW, VX, VW, VY, VW, VW, VX, VW, VY,
    VW, VX, VW, VW, VY, VW, VX, VW, VW, VY, VW, VX, VW, VW, VY, VW,
    VW, VW, VY, VW, VW, VW, VW, VY, VW, VW, VW, VW, VY, VW, VW, VW,
    VX, VW, VW, VW, VW, VX, VW, VW, VW, VW, VX, VW, VW, VW, VW, VX,
    VW, VW, VW, VY, VW, VW, VW, VW, VY, VW, VW, VW, VW, VY, VW, VW,
    VY, VW, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VW, VW, VY, VW,
    VW, VW, VX, VW, VW, VW, VW, VW, VW, VX, VW, VW, VW, VW, VW, VW,
    VW, VW, VW, VW, VY, VW, VW, VX, VW, VW, VW, VY, VW, VW, VW, VW,
    VX, VW, VW, VW, VW, VW, VW, VW, VW, VW, VW, VW, VW, VX, VW, VW,
    VW, VW, VY, VW, VW, VW, VX, VW, VW, VW, VW, VW, VY, VW, VW, VW,
    VW, VW, VW, VW, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VW, VX,
    VY, VW, VW, VX, VW, VW, VW, VW, VW, VW, VX, VW, VW, VW, VW, VW,
    VW, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VW, VW, VY, VW, VW,
    VW, VX, VW, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VW, VX, VW,
    VW, VW, VW, VW, VX, VW, VW, VW, VW, VW, VX, VW, VW, VW, VW, VW,
    VW, VW, VY, VW, VW, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VY,
};

/* Cave entrance */
static const u32 tile_cave_entrance_data[16 * 16] = {
    VW, VW, VW, VX, VW, VW, VW, VW, VW, VW, VX, VW, VW, VW, VW, VW,
    VW, VX, VW, VW, VW, VW, VX, VW, VW, VW, VW, VW, VX, VW, VW, VW,
    VW, VW, VW, VW, VY, VW, VW, VW, VW, VY, VW, VW, VW, VW, VW, VW,
    VW, VW, VW, VY, VY, VY, VW, VW, VY, VY, VY, VW, VW, VW, VW, VW,
    VW, VW, VY, VY, VD, VD, VY, VY, VD, VD, VY, VY, VW, VW, VW, VW,
    VW, VY, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VY, VW, VW, VW,
    VY, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VY, VW, VW,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VW, VW,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VW, VW,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VW, VW,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VW, VW,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VA, VA,
    VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VA, VA, VA,
    VA, VA, VD, VD, VD, VD, VD, VD, VD, VD, VD, VD, VA, VA, VA, VA,
    VA, VA, VA, VD, VD, VD, VD, VD, VD, VD, VD, VA, VA, VA, VA, VA,
    VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA, VA,
};

const Sprite sprite_tile_cave_floor    = { tile_cave_floor_data,    16, 16 };
const Sprite sprite_tile_cave_wall     = { tile_cave_wall_data,     16, 16 };
const Sprite sprite_tile_cave_entrance = { tile_cave_entrance_data, 16, 16 };

/* ========== ITEM SPRITES ========== */

/* Hoe icon */
#define IA 0xFF8B7355  /* handle wood */
#define IB 0xFF705830  /* handle dark */
#define IC 0xFFA0A0A0  /* metal */
#define ID 0xFF808080  /* metal dark */

static const u32 item_hoe_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, IC, ID, __, __, __,
    __, __, __, __, __, __, __, __, __, __, IC, IC, ID, __, __, __,
    __, __, __, __, __, __, __, __, __, IC, IC, ID, __, __, __, __,
    __, __, __, __, __, __, __, __, IC, IC, ID, __, __, __, __, __,
    __, __, __, __, __, __, __, IA, IC, ID, __, __, __, __, __, __,
    __, __, __, __, __, __, IA, IB, IA, __, __, __, __, __, __, __,
    __, __, __, __, __, IA, IB, IA, __, __, __, __, __, __, __, __,
    __, __, __, __, IA, IB, IA, __, __, __, __, __, __, __, __, __,
    __, __, __, IA, IB, IA, __, __, __, __, __, __, __, __, __, __,
    __, __, IA, IB, IA, __, __, __, __, __, __, __, __, __, __, __,
    __, IA, IB, IA, __, __, __, __, __, __, __, __, __, __, __, __,
    __, IB, IA, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Watering can icon */
#define WI 0xFF4488CC  /* can body */
#define WJ 0xFF3070B0  /* can dark */
#define WK 0xFF60A0E0  /* can highlight */
#define WL 0xFF888888  /* spout metal */

static const u32 item_watering_can_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, IA, IA, __, __, __, __, __, __, __,
    __, __, __, __, __, __, IA, IB, IB, IA, __, __, __, __, __, __,
    __, __, __, __, __, __, __, IA, IA, __, __, __, WL, __, __, __,
    __, __, __, __, WJ, WI, WI, WI, WI, WI, WI, WL, WL, __, __, __,
    __, __, __, __, WJ, WI, WK, WK, WI, WI, WL, WL, __, __, __, __,
    __, __, __, __, WJ, WI, WK, WI, WI, WI, WI, __, __, __, __, __,
    __, __, __, __, WJ, WI, WI, WI, WI, WI, WI, __, __, __, __, __,
    __, __, __, __, WJ, WI, WI, WI, WI, WI, WI, __, __, __, __, __,
    __, __, __, __, WJ, WJ, WJ, WJ, WJ, WJ, WJ, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Parsnip seeds icon */
#define SA 0xFFDDCC44  /* seed yellow */
#define SB 0xFFBBAA30  /* seed dark */
#define SC 0xFF885522  /* packet brown */
#define SD 0xFF6B4020  /* packet dark */

static const u32 item_parsnip_seeds_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, SC, SC, SC, SC, SC, SC, SC, SC, __, __, __, __,
    __, __, __, SC, SC, SA, SB, SC, SC, SA, SB, SC, SC, __, __, __,
    __, __, __, SC, SA, SA, SB, SC, SC, SA, SA, SC, SC, __, __, __,
    __, __, __, SC, SC, SC, SC, SC, SC, SC, SC, SC, SC, __, __, __,
    __, __, __, SD, SC, SC, SC, SC, SC, SC, SC, SC, SD, __, __, __,
    __, __, __, SD, SC, SA, SC, SC, SC, SC, SA, SC, SD, __, __, __,
    __, __, __, SD, SC, SC, SC, SA, SA, SC, SC, SC, SD, __, __, __,
    __, __, __, SD, SC, SC, SC, SC, SC, SC, SC, SC, SD, __, __, __,
    __, __, __, SD, SD, SC, SC, SC, SC, SC, SC, SD, SD, __, __, __,
    __, __, __, __, SD, SD, SD, SD, SD, SD, SD, SD, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Parsnip harvest icon */
#define HA 0xFFFFEEBB  /* parsnip body light */
#define HB 0xFFEEDD99  /* parsnip body */
#define HC 0xFFDDCC88  /* parsnip shadow */
#define HD 0xFF44AA44  /* leaf green */
#define HE 0xFF339933  /* leaf dark */

static const u32 item_parsnip_data[16 * 16] = {
    __, __, __, __, __, __, __, HD, HE, __, __, __, __, __, __, __,
    __, __, __, __, __, __, HD, HD, HE, HD, __, __, __, __, __, __,
    __, __, __, __, __, HD, HE, HD, HD, HE, HD, __, __, __, __, __,
    __, __, __, __, __, __, HD, HD, HD, HD, __, __, __, __, __, __,
    __, __, __, __, __, __, __, HB, HB, __, __, __, __, __, __, __,
    __, __, __, __, __, __, HA, HB, HB, HA, __, __, __, __, __, __,
    __, __, __, __, __, HA, HA, HB, HB, HA, HA, __, __, __, __, __,
    __, __, __, __, __, HA, HA, HB, HB, HA, HA, __, __, __, __, __,
    __, __, __, __, __, HA, HB, HB, HC, HB, HA, __, __, __, __, __,
    __, __, __, __, __, __, HB, HB, HC, HB, __, __, __, __, __, __,
    __, __, __, __, __, __, HB, HC, HC, HB, __, __, __, __, __, __,
    __, __, __, __, __, __, __, HC, HC, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, HC, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

const Sprite sprite_item_hoe            = { item_hoe_data,            16, 16 };
const Sprite sprite_item_watering_can   = { item_watering_can_data,   16, 16 };
const Sprite sprite_item_parsnip_seeds  = { item_parsnip_seeds_data,  16, 16 };
const Sprite sprite_item_parsnip        = { item_parsnip_data,        16, 16 };

/* ========== CROP GROWTH STAGE SPRITES ========== */

/* Crop colors */
#define CA 0xFF886622  /* soil/seed brown */
#define CB 0xFF664411  /* seed dark */
#define CL 0xFF55BB55  /* leaf green */
#define CM 0xFF44AA44  /* leaf mid */
#define CN 0xFF338833  /* leaf dark */
#define CO 0xFF66CC66  /* leaf bright */
#define CF 0xFFFFCC30  /* flower/fruit gold */
#define CG 0xFFEEBB20  /* fruit dark */
#define CR 0xFF55DD55  /* stem bright */

/* Seed: small dots on soil */
static const u32 crop_seed_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, CA, __, __, CA, __, __, __, __, __, __,
    __, __, __, __, __, __, CB, __, __, CB, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Sprout: small green shoot */
static const u32 crop_sprout_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CL, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, CL, CM, CL, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CB, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Growing: bigger plant with leaves */
static const u32 crop_growing_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, CL, CO, CL, __, __, __, __, __, __, __,
    __, __, __, __, __, CL, CM, CO, CM, CL, __, __, __, __, __, __,
    __, __, __, __, CL, CM, __, CN, __, CM, CL, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, CL, CM, CN, CM, CL, __, __, __, __, __, __,
    __, __, __, __, CL, CM, __, CN, __, CM, CL, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CB, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

/* Mature: full plant with golden fruit */
static const u32 crop_mature_data[16 * 16] = {
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, CL, CO, CL, __, __, __, __, __, __, __,
    __, __, __, __, __, CL, CM, CO, CM, CL, __, __, __, __, __, __,
    __, __, __, __, CL, CM, CF, CN, CF, CM, CL, __, __, __, __, __,
    __, __, __, __, CL, CF, CG, CN, CG, CF, CL, __, __, __, __, __,
    __, __, __, __, __, CM, CF, CN, CF, CM, __, __, __, __, __, __,
    __, __, __, __, CL, CM, __, CN, __, CM, CL, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, CL, CM, CN, CM, CL, __, __, __, __, __, __,
    __, __, __, __, CL, CM, CF, CN, CF, CM, CL, __, __, __, __, __,
    __, __, __, __, __, CM, CG, CN, CG, CM, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CN, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, CB, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
    __, __, __, __, __, __, __, __, __, __, __, __, __, __, __, __,
};

const Sprite sprite_crop_seed    = { crop_seed_data,    16, 16 };
const Sprite sprite_crop_sprout  = { crop_sprout_data,  16, 16 };
const Sprite sprite_crop_growing = { crop_growing_data, 16, 16 };
const Sprite sprite_crop_mature  = { crop_mature_data,  16, 16 };

/* Clean up all macros */
#undef __
#undef H1
#undef H2
#undef H3
#undef S1
#undef S2
#undef S3
#undef EE
#undef EM
#undef MB
#undef C1
#undef C2
#undef C3
#undef C4
#undef P1
#undef P2
#undef P3
#undef B1
#undef B2
#undef B3
#undef BL
#undef GA
#undef GB
#undef GC
#undef GD
#undef GF
#undef GR
#undef DA
#undef DB
#undef DC
#undef DD
#undef DP
#undef TA
#undef TB
#undef TC
#undef TD
#undef WA
#undef WB
#undef WC
#undef WD
#undef WR
#undef WS
#undef WT
#undef WU
#undef WV
#undef FA
#undef FB
#undef FC
#undef FD
#undef FE
#undef PA
#undef PB
#undef PC
#undef PD
#undef IA
#undef IB
#undef IC
#undef ID
#undef WI
#undef WJ
#undef WK
#undef WL
#undef SA
#undef SB
#undef SC
#undef SD
#undef HA
#undef HB
#undef HC
#undef HD
#undef HE
#undef CA
#undef CB
#undef CL
#undef CM
#undef CN
#undef CO
#undef CF
#undef CG
#undef CR
#undef XA
#undef XB
#undef XC
#undef XD
#undef XE
#undef XF
