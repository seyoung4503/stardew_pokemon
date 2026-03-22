#ifndef BATTLE_H
#define BATTLE_H

#include "../core/types.h"
#include "../rendering/renderer.h"

#define MAX_MONSTER_TYPES 8
#define MONSTER_NAME_LEN 24

/* Player combat stats (separate from farming energy) */
typedef struct {
    i32 hp, max_hp;
    i32 atk;
    i32 def;
    i32 level;
    i32 xp;
    i32 xp_to_next;
} CombatStats;

/* Monster template */
typedef struct {
    char  name[MONSTER_NAME_LEN];
    i32   hp, atk, def;
    i32   xp_reward;
    i32   gold_reward;
    Color color;        /* main body color for rendering */
    Color accent;       /* accent color */
} MonsterTemplate;

/* Active monster in battle */
typedef struct {
    MonsterTemplate base;
    i32 current_hp;
} BattleMonster;

typedef enum {
    BATTLE_PHASE_INTRO,      /* "A wild X appeared!" */
    BATTLE_PHASE_MENU,       /* player choosing action */
    BATTLE_PHASE_PLAYER_ATK, /* player attack animation */
    BATTLE_PHASE_ENEMY_ATK,  /* enemy attack animation */
    BATTLE_PHASE_RESULT,     /* showing damage text */
    BATTLE_PHASE_WIN,        /* victory */
    BATTLE_PHASE_LOSE,       /* defeat */
    BATTLE_PHASE_RUN,        /* ran away */
} BattlePhase;

typedef enum {
    BATTLE_ACTION_ATTACK = 0,
    BATTLE_ACTION_DEFEND,
    BATTLE_ACTION_ITEM,
    BATTLE_ACTION_RUN,
    BATTLE_ACTION_COUNT
} BattleAction;

typedef struct {
    bool          active;
    BattlePhase   phase;
    BattleMonster monster;
    CombatStats  *player_stats;   /* points to player's combat stats */

    /* Menu */
    i32           menu_cursor;

    /* Animation */
    f32           phase_timer;
    bool          player_defending;

    /* Result text */
    char          result_text[64];
    i32           last_damage;      /* damage dealt this turn */
    bool          player_turn_done;
} BattleState;

/* Monster database */
void battle_init_monsters(void);
const MonsterTemplate *battle_get_random_monster(i32 area_level);

/* Battle flow */
void battle_start(BattleState *bs, CombatStats *player, i32 area_level);
void battle_update(BattleState *bs, f32 dt);
void battle_render(const BattleState *bs, RenderTarget *rt);

/* Combat stats */
void combat_stats_init(CombatStats *cs);
bool combat_check_levelup(CombatStats *cs);
i32  combat_xp_for_level(i32 level);

#endif
