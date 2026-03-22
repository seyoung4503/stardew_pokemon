#ifndef NPC_H
#define NPC_H

#include "../core/types.h"
#include "../core/constants.h"
#include "../platform/platform.h"
#include "../rendering/renderer.h"
#include "../world/tilemap.h"

#define MAX_NPCS       8
#define MAX_DIALOG_LINES 6
#define MAX_LINE_LEN   80

typedef enum {
    NPC_STATE_IDLE,
    NPC_STATE_WALKING,
    NPC_STATE_PAUSED,     /* brief pause between walks */
} NPCState;

typedef struct {
    char lines[MAX_DIALOG_LINES][MAX_LINE_LEN];
    i32  line_count;
} Dialog;

typedef struct {
    /* Identity */
    char      name[32];
    Color     shirt_color;
    Color     hair_color;

    /* Position */
    Vec2f     pos;
    i32       facing;    /* Direction enum */
    bool      active;

    /* Movement AI */
    NPCState  state;
    Vec2i     home_tile;     /* center of patrol area */
    Vec2i     target_tile;   /* current walk target */
    f32       pause_timer;
    f32       walk_speed;

    /* Animation */
    i32       anim_frame;
    f32       anim_timer;

    /* Dialog */
    Dialog    dialog;
} NPC;

typedef struct {
    NPC npcs[MAX_NPCS];
    i32 count;

    /* Active dialog state */
    bool dialog_active;
    i32  dialog_npc;       /* index of NPC being talked to */
    i32  dialog_line;      /* current line being shown */
} NPCManager;

void npc_manager_init(NPCManager *nm);
i32  npc_create(NPCManager *nm, const char *name, f32 x, f32 y,
                Color shirt, Color hair, i32 home_tx, i32 home_ty);
void npc_set_dialog(NPCManager *nm, i32 id, const char **lines, i32 count);
void npc_update_all(NPCManager *nm, const Tilemap *map, f32 dt);
void npc_render_all(const NPCManager *nm, RenderTarget *rt, Vec2i cam_offset);

/* Find NPC at tile, returns index or -1 */
i32  npc_find_at(const NPCManager *nm, i32 tx, i32 ty);

/* Dialog */
void npc_start_dialog(NPCManager *nm, i32 npc_id);
bool npc_advance_dialog(NPCManager *nm);  /* returns false when dialog ends */
const char *npc_get_current_line(const NPCManager *nm);
const char *npc_get_speaker_name(const NPCManager *nm);

#endif
