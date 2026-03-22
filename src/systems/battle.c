#include "battle.h"
#include "../core/math_util.h"
#include "../ui/font.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* ============ Monster Database ============ */

static MonsterTemplate g_monsters[MAX_MONSTER_TYPES];
static i32 g_monster_count = 0;

static void add_monster(const char *name, i32 hp, i32 atk, i32 def,
                        i32 xp, i32 gold, Color color, Color accent) {
    if (g_monster_count >= MAX_MONSTER_TYPES) return;
    MonsterTemplate *m = &g_monsters[g_monster_count++];
    snprintf(m->name, MONSTER_NAME_LEN, "%s", name);
    m->hp = hp; m->atk = atk; m->def = def;
    m->xp_reward = xp; m->gold_reward = gold;
    m->color = color; m->accent = accent;
}

void battle_init_monsters(void) {
    g_monster_count = 0;
    add_monster("Slime",     20,  5, 2,  10, 5,
                COLOR_RGB(80, 200, 80), COLOR_RGB(60, 160, 60));
    add_monster("Bat",       15,  7, 1,  12, 8,
                COLOR_RGB(100, 60, 120), COLOR_RGB(140, 80, 160));
    add_monster("Rock Crab", 30,  8, 5,  20, 12,
                COLOR_RGB(160, 120, 80), COLOR_RGB(120, 90, 60));
    add_monster("Shadow",    25, 10, 3,  25, 15,
                COLOR_RGB(40, 30, 50), COLOR_RGB(80, 60, 100));
    add_monster("Skeleton",  35, 12, 4,  35, 20,
                COLOR_RGB(220, 220, 200), COLOR_RGB(180, 180, 160));
    add_monster("Golem",     50, 15, 8,  50, 30,
                COLOR_RGB(120, 100, 80), COLOR_RGB(90, 75, 60));
}

const MonsterTemplate *battle_get_random_monster(i32 area_level) {
    if (g_monster_count == 0) return NULL;
    /* Pick from monsters appropriate for area level */
    i32 max_idx = min_i(area_level + 2, g_monster_count);
    i32 idx = rand() % max_idx;
    return &g_monsters[idx];
}

/* ============ Combat Stats ============ */

void combat_stats_init(CombatStats *cs) {
    cs->level = 1;
    cs->max_hp = 30;
    cs->hp = cs->max_hp;
    cs->atk = 8;
    cs->def = 3;
    cs->xp = 0;
    cs->xp_to_next = combat_xp_for_level(2);
}

i32 combat_xp_for_level(i32 level) {
    return level * level * 15;
}

bool combat_check_levelup(CombatStats *cs) {
    if (cs->xp >= cs->xp_to_next) {
        cs->level++;
        cs->xp -= cs->xp_to_next;
        cs->xp_to_next = combat_xp_for_level(cs->level + 1);
        cs->max_hp += 5;
        cs->hp = cs->max_hp;
        cs->atk += 2;
        cs->def += 1;
        return true;
    }
    return false;
}

/* ============ Battle Flow ============ */

void battle_start(BattleState *bs, CombatStats *player, i32 area_level) {
    memset(bs, 0, sizeof(*bs));
    bs->active = true;
    bs->phase = BATTLE_PHASE_INTRO;
    bs->player_stats = player;
    bs->menu_cursor = 0;
    bs->phase_timer = 2.0f;
    bs->player_defending = false;

    const MonsterTemplate *mt = battle_get_random_monster(area_level);
    if (mt) {
        bs->monster.base = *mt;
        bs->monster.current_hp = mt->hp;
    }

    snprintf(bs->result_text, sizeof(bs->result_text),
             "A wild %s appeared!", bs->monster.base.name);
}

static i32 calc_damage(i32 atk, i32 def) {
    i32 dmg = atk - def / 2 + (rand() % 3);
    return max_i(dmg, 1);
}

void battle_update(BattleState *bs, f32 dt) {
    if (!bs->active) return;

    bs->phase_timer -= dt;

    switch (bs->phase) {
        case BATTLE_PHASE_INTRO:
            if (bs->phase_timer <= 0) {
                bs->phase = BATTLE_PHASE_MENU;
            }
            break;

        case BATTLE_PHASE_PLAYER_ATK: {
            if (bs->phase_timer <= 0) {
                /* Check if monster died */
                if (bs->monster.current_hp <= 0) {
                    bs->monster.current_hp = 0;
                    bs->phase = BATTLE_PHASE_WIN;
                    bs->phase_timer = 2.5f;

                    i32 xp = bs->monster.base.xp_reward;
                    i32 gold = bs->monster.base.gold_reward;
                    snprintf(bs->result_text, sizeof(bs->result_text),
                             "You won! +%d XP +%dG", xp, gold);
                } else {
                    /* Enemy turn */
                    bs->phase = BATTLE_PHASE_ENEMY_ATK;
                    bs->phase_timer = 1.2f;

                    i32 player_def = bs->player_stats->def;
                    if (bs->player_defending) player_def *= 2;
                    i32 dmg = calc_damage(bs->monster.base.atk, player_def);
                    bs->player_stats->hp -= dmg;
                    bs->last_damage = dmg;

                    snprintf(bs->result_text, sizeof(bs->result_text),
                             "%s attacks! -%d HP", bs->monster.base.name, dmg);

                    if (bs->player_stats->hp <= 0) {
                        bs->player_stats->hp = 0;
                        bs->phase = BATTLE_PHASE_LOSE;
                        bs->phase_timer = 2.5f;
                        snprintf(bs->result_text, sizeof(bs->result_text),
                                 "You were defeated...");
                    }
                }
                bs->player_defending = false;
            }
            break;
        }

        case BATTLE_PHASE_ENEMY_ATK:
            if (bs->phase_timer <= 0) {
                bs->phase = BATTLE_PHASE_MENU;
            }
            break;

        case BATTLE_PHASE_RESULT:
            if (bs->phase_timer <= 0) {
                bs->phase = BATTLE_PHASE_MENU;
            }
            break;

        case BATTLE_PHASE_WIN:
        case BATTLE_PHASE_LOSE:
        case BATTLE_PHASE_RUN:
            /* Handled by game.c checking phase_timer */
            break;

        case BATTLE_PHASE_MENU:
            /* Waiting for input - handled externally */
            break;
    }
}

/* ============ Rendering ============ */

static void render_hp_bar(RenderTarget *rt, i32 x, i32 y, i32 w, i32 h,
                          i32 current, i32 max, Color fg) {
    /* Background */
    Rect bg = { x, y, w, h };
    render_rect(rt, bg, COLOR_RGBA(40, 30, 20, 255));

    /* Fill */
    f32 pct = (f32)current / (f32)max;
    i32 fill_w = (i32)(w * pct);
    Rect fill = { x, y, fill_w, h };
    render_rect(rt, fill, fg);

    /* Border */
    render_rect_outline(rt, bg, COLOR_RGBA(100, 80, 60, 255), 1);
}

static void render_monster_sprite(RenderTarget *rt, const BattleMonster *m,
                                  i32 cx, i32 cy) {
    Color c1 = m->base.color;
    Color c2 = m->base.accent;

    /* Simple monster body: 32x32 rendered from colored shapes */
    /* Head */
    Rect head = { cx - 12, cy - 16, 24, 16 };
    render_rect(rt, head, c1);

    /* Eyes */
    render_rect(rt, (Rect){ cx - 8, cy - 12, 4, 4 }, COLOR_WHITE);
    render_rect(rt, (Rect){ cx + 4, cy - 12, 4, 4 }, COLOR_WHITE);
    render_pixel(rt, cx - 6, cy - 10, COLOR_BLACK);
    render_pixel(rt, cx + 6, cy - 10, COLOR_BLACK);

    /* Body */
    Rect body = { cx - 14, cy, 28, 20 };
    render_rect(rt, body, c1);
    /* Belly/accent */
    Rect belly = { cx - 8, cy + 4, 16, 12 };
    render_rect(rt, belly, c2);

    /* Feet */
    render_rect(rt, (Rect){ cx - 12, cy + 20, 8, 4 }, c2);
    render_rect(rt, (Rect){ cx + 4, cy + 20, 8, 4 }, c2);
}

static void render_player_battle_sprite(RenderTarget *rt, i32 cx, i32 cy) {
    /* Player back view: simple colored blocks */
    /* Hair */
    render_rect(rt, (Rect){ cx - 8, cy - 16, 16, 6 }, COLOR_RGB(139, 78, 43));
    /* Head */
    render_rect(rt, (Rect){ cx - 7, cy - 10, 14, 6 }, COLOR_RGB(232, 196, 154));
    /* Body */
    render_rect(rt, (Rect){ cx - 9, cy - 4, 18, 14 }, COLOR_RGB(34, 85, 170));
    /* Arms */
    render_rect(rt, (Rect){ cx - 12, cy - 2, 3, 10 }, COLOR_RGB(232, 196, 154));
    render_rect(rt, (Rect){ cx + 9, cy - 2, 3, 10 }, COLOR_RGB(232, 196, 154));
    /* Legs */
    render_rect(rt, (Rect){ cx - 6, cy + 10, 5, 6 }, COLOR_RGB(85, 68, 51));
    render_rect(rt, (Rect){ cx + 1, cy + 10, 5, 6 }, COLOR_RGB(85, 68, 51));
}

void battle_render(const BattleState *bs, RenderTarget *rt) {
    if (!bs->active) return;

    /* Background */
    /* Top half: dark cave gradient */
    for (i32 y = 0; y < rt->height / 2; y++) {
        u8 shade = (u8)(30 + y / 4);
        Color row_color = COLOR_RGB(shade / 2, shade / 2, shade);
        for (i32 x = 0; x < rt->width; x++) {
            rt->pixels[y * rt->width + x] = row_color;
        }
    }
    /* Bottom half: ground */
    for (i32 y = rt->height / 2; y < rt->height; y++) {
        u8 shade = (u8)(60 + (y - rt->height / 2) / 3);
        Color row_color = COLOR_RGB(shade, shade * 3 / 4, shade / 2);
        for (i32 x = 0; x < rt->width; x++) {
            rt->pixels[y * rt->width + x] = row_color;
        }
    }

    /* Ground line */
    render_line_h(rt, 0, rt->height / 2, rt->width, COLOR_RGB(100, 80, 50));

    /* Monster (right side) */
    if (bs->monster.current_hp > 0) {
        render_monster_sprite(rt, &bs->monster, rt->width * 3 / 4, rt->height / 2 - 30);
    }

    /* Monster info box */
    Rect m_info = { rt->width / 2 + 20, 10, 160, 28 };
    render_rect(rt, m_info, COLOR_RGBA(30, 20, 10, 220));
    render_rect_outline(rt, m_info, COLOR_RGBA(150, 120, 80, 255), 1);
    font_render_text(rt, bs->monster.base.name, m_info.x + 4, m_info.y + 3, COLOR_WHITE);

    char hp_text[32];
    snprintf(hp_text, sizeof(hp_text), "%d/%d", bs->monster.current_hp, bs->monster.base.hp);
    font_render_text(rt, hp_text, m_info.x + m_info.w - font_text_width(hp_text) - 4,
                     m_info.y + 3, COLOR_WHITE);
    render_hp_bar(rt, m_info.x + 4, m_info.y + 14, m_info.w - 8, 8,
                  bs->monster.current_hp, bs->monster.base.hp, COLOR_RGB(220, 50, 50));

    /* Player (left side) */
    render_player_battle_sprite(rt, rt->width / 4, rt->height / 2 + 10);

    /* Player info box */
    Rect p_info = { 10, rt->height / 2 - 20, 160, 40 };
    render_rect(rt, p_info, COLOR_RGBA(30, 20, 10, 220));
    render_rect_outline(rt, p_info, COLOR_RGBA(150, 120, 80, 255), 1);

    char plr_name[32];
    snprintf(plr_name, sizeof(plr_name), "Farmer Lv.%d", bs->player_stats->level);
    font_render_text(rt, plr_name, p_info.x + 4, p_info.y + 3, COLOR_WHITE);

    snprintf(hp_text, sizeof(hp_text), "HP %d/%d", bs->player_stats->hp, bs->player_stats->max_hp);
    font_render_text(rt, hp_text, p_info.x + 4, p_info.y + 14, COLOR_WHITE);
    render_hp_bar(rt, p_info.x + 4, p_info.y + 26, p_info.w - 8, 8,
                  bs->player_stats->hp, bs->player_stats->max_hp, COLOR_RGB(50, 200, 50));

    /* Action menu or result text */
    Rect text_box = { 10, rt->height - 50, rt->width - 20, 42 };
    render_rect(rt, text_box, COLOR_RGBA(20, 15, 10, 230));
    render_rect_outline(rt, text_box, COLOR_RGBA(180, 150, 100, 255), 1);

    if (bs->phase == BATTLE_PHASE_MENU) {
        const char *actions[] = { "Attack", "Defend", "Item", "Run" };
        for (i32 i = 0; i < BATTLE_ACTION_COUNT; i++) {
            i32 col = i % 2;
            i32 row = i / 2;
            i32 ax = text_box.x + 10 + col * 100;
            i32 ay = text_box.y + 6 + row * (FONT_CHAR_H + 4);
            Color ac = (i == bs->menu_cursor) ? COLOR_YELLOW : COLOR_WHITE;
            char label[32];
            snprintf(label, sizeof(label), "%s%s",
                     (i == bs->menu_cursor) ? "> " : "  ", actions[i]);
            font_render_text(rt, label, ax, ay, ac);
        }
    } else {
        font_render_text(rt, bs->result_text, text_box.x + 10, text_box.y + 10, COLOR_WHITE);
        if (bs->phase == BATTLE_PHASE_WIN || bs->phase == BATTLE_PHASE_LOSE ||
            bs->phase == BATTLE_PHASE_RUN) {
            font_render_text(rt, "[E] Continue", text_box.x + text_box.w - font_text_width("[E] Continue") - 10,
                             text_box.y + text_box.h - FONT_CHAR_H - 6, COLOR_RGBA(180,180,180,200));
        }
    }
}
