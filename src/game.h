#ifndef GAME_H
#define GAME_H

#include "core/types.h"
#include "core/constants.h"
#include "core/memory.h"
#include "platform/platform.h"
#include "rendering/renderer.h"
#include "world/tilemap.h"
#include "world/camera.h"
#include "entities/player.h"
#include "entities/crop.h"
#include "systems/inventory.h"
#include "systems/time_system.h"
#include "systems/shop.h"
#include "entities/npc.h"
#include "systems/battle.h"
#include "platform/audio.h"

typedef enum {
    GAME_STATE_PLAYING,
    GAME_STATE_PAUSED,
    GAME_STATE_SLEEPING,
    GAME_STATE_SHOP,
    GAME_STATE_DIALOG,
    GAME_STATE_BATTLE,
} GameState;

typedef struct {
    GameState     state;
    Arena         game_arena;
    FrameArena    frame_arena;
    RenderTarget  render_target;

    /* World */
    Tilemap       tilemap;
    Camera        camera;

    /* Entities */
    Player        player;
    CropManager   crops;

    /* Systems */
    Inventory     inventory;
    TimeState     time;
    ShopState     shop;
    NPCManager    npcs;
    BattleState   battle;
    CombatStats   combat_stats;
    f32           encounter_timer;  /* cooldown between encounters */

    /* Sleep transition */
    f32           sleep_fade;
    bool          sleep_fading_out;

    /* Status message */
    char          status_msg[64];
    f32           status_timer;

    bool          running;
} Game;

extern Game g_game;

#endif
