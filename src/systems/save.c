#include "save.h"
#include "../game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    u32       magic;
    u32       version;
    /* Player */
    f32       player_x, player_y;
    i32       player_facing;
    i32       player_energy;
    /* Inventory */
    u8        inv_slot_types[INVENTORY_SLOTS];
    i32       inv_slot_counts[INVENTORY_SLOTS];
    i32       inv_selected;
    i32       inv_gold;
    /* Time */
    i32       time_hour, time_minute;
    i32       time_day, time_season, time_year;
    /* Map tiles (type + flags + crop_id) */
    u8        tile_types[MAP_HEIGHT][MAP_WIDTH];
    u8        tile_flags[MAP_HEIGHT][MAP_WIDTH];
    i16       tile_crop_ids[MAP_HEIGHT][MAP_WIDTH];
    /* Crops */
    i32       crop_count;
    u8        crop_types[MAX_CROPS];
    u8        crop_stages[MAX_CROPS];
    i32       crop_tile_x[MAX_CROPS];
    i32       crop_tile_y[MAX_CROPS];
    i32       crop_days_to_mature[MAX_CROPS];
    i32       crop_current_growth[MAX_CROPS];
    u8        crop_watered[MAX_CROPS];
    u8        crop_active[MAX_CROPS];
} SaveData;

static const char *get_save_dir(void) {
    static char path[512];
    const char *home = getenv("HOME");
    if (!home) home = "/tmp";
    snprintf(path, sizeof(path), "%s/.farm_game", home);
    return path;
}

static const char *get_default_save_path(void) {
    static char path[512];
    snprintf(path, sizeof(path), "%s/save.dat", get_save_dir());
    return path;
}

bool save_game(const char *path) {
    if (!path) path = get_default_save_path();

    /* Create directory */
    mkdir(get_save_dir(), 0755);

    SaveData sd;
    memset(&sd, 0, sizeof(sd));
    sd.magic   = SAVE_MAGIC;
    sd.version = SAVE_VERSION;

    /* Player */
    sd.player_x      = g_game.player.pos.x;
    sd.player_y      = g_game.player.pos.y;
    sd.player_facing = g_game.player.facing;
    sd.player_energy = g_game.player.energy;

    /* Inventory */
    for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
        sd.inv_slot_types[i]  = (u8)g_game.inventory.slots[i].type;
        sd.inv_slot_counts[i] = g_game.inventory.slots[i].count;
    }
    sd.inv_selected = g_game.inventory.selected;
    sd.inv_gold     = g_game.inventory.gold;

    /* Time */
    sd.time_hour   = g_game.time.hour;
    sd.time_minute = g_game.time.minute;
    sd.time_day    = g_game.time.day;
    sd.time_season = g_game.time.season;
    sd.time_year   = g_game.time.year;

    /* Map */
    for (i32 y = 0; y < MAP_HEIGHT; y++) {
        for (i32 x = 0; x < MAP_WIDTH; x++) {
            sd.tile_types[y][x]    = g_game.tilemap.tiles[y][x].type;
            sd.tile_flags[y][x]    = g_game.tilemap.tiles[y][x].flags;
            sd.tile_crop_ids[y][x] = g_game.tilemap.tiles[y][x].crop_id;
        }
    }

    /* Crops */
    sd.crop_count = g_game.crops.count;
    for (i32 i = 0; i < MAX_CROPS; i++) {
        Crop *c = &g_game.crops.crops[i];
        sd.crop_types[i]          = (u8)c->type;
        sd.crop_stages[i]         = (u8)c->stage;
        sd.crop_tile_x[i]        = c->tile_x;
        sd.crop_tile_y[i]        = c->tile_y;
        sd.crop_days_to_mature[i] = c->days_to_mature;
        sd.crop_current_growth[i] = c->current_growth;
        sd.crop_watered[i]        = c->watered_today ? 1 : 0;
        sd.crop_active[i]         = c->active ? 1 : 0;
    }

    FILE *f = fopen(path, "wb");
    if (!f) return false;
    size_t written = fwrite(&sd, sizeof(sd), 1, f);
    fclose(f);
    return written == 1;
}

bool load_game(const char *path) {
    if (!path) path = get_default_save_path();

    FILE *f = fopen(path, "rb");
    if (!f) return false;

    SaveData sd;
    size_t read_count = fread(&sd, sizeof(sd), 1, f);
    fclose(f);

    if (read_count != 1) return false;
    if (sd.magic != SAVE_MAGIC || sd.version != SAVE_VERSION) return false;

    /* Player */
    g_game.player.pos.x  = sd.player_x;
    g_game.player.pos.y  = sd.player_y;
    g_game.player.facing = (Direction)sd.player_facing;
    g_game.player.energy = sd.player_energy;

    /* Inventory */
    for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
        g_game.inventory.slots[i].type  = (ItemType)sd.inv_slot_types[i];
        g_game.inventory.slots[i].count = sd.inv_slot_counts[i];
    }
    g_game.inventory.selected = sd.inv_selected;
    g_game.inventory.gold     = sd.inv_gold;

    /* Time */
    g_game.time.hour   = sd.time_hour;
    g_game.time.minute = sd.time_minute;
    g_game.time.day    = sd.time_day;
    g_game.time.season = (Season)sd.time_season;
    g_game.time.year   = sd.time_year;
    g_game.time.day_ended = false;
    g_game.time.minute_timer = 0;

    /* Map */
    for (i32 y = 0; y < MAP_HEIGHT; y++) {
        for (i32 x = 0; x < MAP_WIDTH; x++) {
            g_game.tilemap.tiles[y][x].type    = sd.tile_types[y][x];
            g_game.tilemap.tiles[y][x].flags   = sd.tile_flags[y][x];
            g_game.tilemap.tiles[y][x].crop_id = sd.tile_crop_ids[y][x];
        }
    }

    /* Crops */
    g_game.crops.count = sd.crop_count;
    for (i32 i = 0; i < MAX_CROPS; i++) {
        Crop *c = &g_game.crops.crops[i];
        c->type          = (CropType)sd.crop_types[i];
        c->stage         = (CropStage)sd.crop_stages[i];
        c->tile_x        = sd.crop_tile_x[i];
        c->tile_y        = sd.crop_tile_y[i];
        c->days_to_mature = sd.crop_days_to_mature[i];
        c->current_growth = sd.crop_current_growth[i];
        c->watered_today  = sd.crop_watered[i] != 0;
        c->active         = sd.crop_active[i] != 0;
    }

    return true;
}
