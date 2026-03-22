#include "game.h"
#include "systems/input.h"
#include "systems/farming.h"
#include "systems/save.h"
#include "rendering/sprites.h"
#include "world/farm_map.h"
#include "ui/font.h"
#include "core/math_util.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

Game g_game;

static void set_status(const char *msg) {
    snprintf(g_game.status_msg, sizeof(g_game.status_msg), "%s", msg);
    g_game.status_timer = 2.5f;
}

static void begin_sleep(void) {
    g_game.state = GAME_STATE_SLEEPING;
    g_game.sleep_fade = 0;
    g_game.sleep_fading_out = true;
}

static void do_new_day(void) {
    farming_end_of_day(&g_game.tilemap, &g_game.crops);
    time_advance_day(&g_game.time);
    g_game.player.energy = g_game.player.max_energy;

    /* Kill crops at season change */
    if (g_game.time.day == 1) {
        for (i32 i = 0; i < g_game.crops.count; i++) {
            Crop *c = &g_game.crops.crops[i];
            if (c->active && c->stage != CROP_STAGE_MATURE) {
                c->active = false;
                Tile *t = tilemap_get(&g_game.tilemap, c->tile_x, c->tile_y);
                if (t) {
                    t->type = TILE_TILLED_DRY;
                    t->crop_id = -1;
                    t->flags = TILE_FLAG_WALKABLE;
                }
            }
        }
        char buf[64];
        snprintf(buf, sizeof(buf), "%s has arrived! Year %d",
                 time_season_name(g_game.time.season), g_game.time.year);
        set_status(buf);
    } else {
        char buf[64];
        snprintf(buf, sizeof(buf), "%s Day %d",
                 time_season_name(g_game.time.season), g_game.time.day);
        set_status(buf);
    }
}

/* Check if the tile in front of player is a shop */
static bool facing_shop(void) {
    Vec2i ft = player_get_facing_tile(&g_game.player);
    Tile *t = tilemap_get(&g_game.tilemap, ft.x, ft.y);
    return t && t->type == TILE_SHOP;
}

/* Sell all non-tool items in inventory */
static void sell_selected_item(void) {
    Inventory *inv = &g_game.inventory;
    ItemSlot *slot = &inv->slots[inv->selected];
    if (slot->type == ITEM_NONE || item_is_tool(slot->type) || item_is_seed(slot->type))
        return;

    i32 price = shop_get_sell_price(slot->type);
    if (price <= 0) return;

    i32 total = price * slot->count;
    inv->gold += total;

    char buf[64];
    snprintf(buf, sizeof(buf), "Sold %s x%d for %dG!", shop_get_item_name(slot->type), slot->count, total);
    set_status(buf);

    slot->type  = ITEM_NONE;
    slot->count = 0;
}

void game_init(PlatformFramebuffer *fb) {
    memset(&g_game, 0, sizeof(Game));

    g_game.render_target.pixels = fb->pixels;
    g_game.render_target.width  = fb->width;
    g_game.render_target.height = fb->height;

    g_game.game_arena  = arena_create(16 * 1024 * 1024);
    g_game.frame_arena = frame_arena_create(1 * 1024 * 1024);

    farm_map_init(&g_game.tilemap);
    camera_init(&g_game.camera);
    player_init(&g_game.player, 20.0f * TILE_SIZE, 14.0f * TILE_SIZE);
    crop_manager_init(&g_game.crops);
    inventory_init(&g_game.inventory);
    time_init(&g_game.time);

    /* Combat & Audio */
    battle_init_monsters();
    combat_stats_init(&g_game.combat_stats);
    audio_init();
    g_game.encounter_timer = 3.0f;

    /* NPCs */
    npc_manager_init(&g_game.npcs);

    { /* Pierre - shopkeeper */
        i32 id = npc_create(&g_game.npcs, "Pierre", 34*TILE_SIZE, 12*TILE_SIZE,
                            COLOR_RGB(180, 60, 60), COLOR_RGB(100, 70, 40), 34, 12);
        const char *lines[] = {
            "Welcome to Pierre's shop!",
            "I've got seeds for every season.",
            "Just face my shop and press E!",
        };
        npc_set_dialog(&g_game.npcs, id, lines, 3);
    }
    { /* Robin - neighbor farmer */
        i32 id = npc_create(&g_game.npcs, "Robin", 15*TILE_SIZE, 25*TILE_SIZE,
                            COLOR_RGB(60, 140, 60), COLOR_RGB(160, 80, 30), 15, 25);
        const char *lines[] = {
            "Hey there, neighbor!",
            "Remember to water your crops daily.",
            "They won't grow without water!",
            "And don't forget to harvest before",
            "the season changes!",
        };
        npc_set_dialog(&g_game.npcs, id, lines, 5);
    }
    { /* Willy - fisherman by the pond */
        i32 id = npc_create(&g_game.npcs, "Willy", 43*TILE_SIZE, 44*TILE_SIZE,
                            COLOR_RGB(60, 80, 140), COLOR_RGB(180, 180, 180), 45, 46);
        const char *lines[] = {
            "Ahoy! I'm Willy, the fisherman.",
            "This pond has some nice fish...",
            "Maybe someday you can try fishing!",
        };
        npc_set_dialog(&g_game.npcs, id, lines, 3);
    }

    g_game.state   = GAME_STATE_PLAYING;
    g_game.running = true;

    set_status("Spring Day 1 - Welcome! 500G to start.");
}

void game_update(PlatformInput *input, float dt) {
    if (input_key_pressed(input, KEY_ESCAPE)) {
        if (g_game.state == GAME_STATE_BATTLE) {
            /* Can't ESC out of battle - must fight or run */
            return;
        }
        if (g_game.state == GAME_STATE_DIALOG) {
            g_game.npcs.dialog_active = false;
            g_game.state = GAME_STATE_PLAYING;
            return;
        }
        if (g_game.state == GAME_STATE_SHOP) {
            shop_close(&g_game.shop);
            g_game.state = GAME_STATE_PLAYING;
            return;
        }
        platform_quit();
        return;
    }

    if (g_game.status_timer > 0) g_game.status_timer -= dt;

    switch (g_game.state) {
        case GAME_STATE_PLAYING: {
            /* Save/Load */
            if (input_key_pressed(input, KEY_F5)) {
                if (save_game(NULL)) set_status("Game saved!");
                else                  set_status("Save failed!");
            }
            if (input_key_pressed(input, KEY_F9)) {
                if (load_game(NULL)) set_status("Game loaded!");
                else                  set_status("No save found!");
            }

            /* Tool selection */
            if (input_key_pressed(input, KEY_1)) inventory_select_slot(&g_game.inventory, 0);
            if (input_key_pressed(input, KEY_2)) inventory_select_slot(&g_game.inventory, 1);
            if (input_key_pressed(input, KEY_3)) inventory_select_slot(&g_game.inventory, 2);
            if (input_key_pressed(input, KEY_4)) inventory_select_slot(&g_game.inventory, 3);
            if (input_key_pressed(input, KEY_5)) inventory_select_slot(&g_game.inventory, 4);
            if (input_key_pressed(input, KEY_6)) inventory_select_slot(&g_game.inventory, 5);
            if (input_key_pressed(input, KEY_TAB)) inventory_select_next(&g_game.inventory);
            if (input_key_pressed(input, KEY_Q))   inventory_select_prev(&g_game.inventory);

            /* Time */
            time_update(&g_game.time, dt);
            if (g_game.time.day_ended) { begin_sleep(); break; }

            /* Slow at 0 energy */
            f32 eff_dt = dt;
            if (g_game.player.energy <= 0) eff_dt *= 0.5f;

            player_update(&g_game.player, input, &g_game.tilemap, eff_dt);
            npc_update_all(&g_game.npcs, &g_game.tilemap, eff_dt);

            /* Action */
            if (input_key_pressed(input, KEY_E) || input_key_pressed(input, KEY_SPACE)) {
                /* Check NPC dialog first */
                Vec2i ft_npc = player_get_facing_tile(&g_game.player);
                i32 npc_id = npc_find_at(&g_game.npcs, ft_npc.x, ft_npc.y);
                if (npc_id >= 0) {
                    npc_start_dialog(&g_game.npcs, npc_id);
                    g_game.state = GAME_STATE_DIALOG;
                    break;
                }

                /* Check shop */
                if (facing_shop()) {
                    shop_open(&g_game.shop, g_game.time.season);
                    g_game.state = GAME_STATE_SHOP;
                    break;
                }

                Vec2i ft = player_get_facing_tile(&g_game.player);

                /* Season check for planting */
                ItemSlot sel = inventory_get_selected(&g_game.inventory);
                if (item_is_seed(sel.type)) {
                    Season needed = seed_season(sel.type);
                    if (needed != SEASON_COUNT && needed != g_game.time.season) {
                        set_status("Wrong season for this seed!");
                        break;
                    }
                }
                if (g_game.time.season == SEASON_WINTER && item_is_seed(sel.type)) {
                    set_status("Can't plant in Winter!");
                    break;
                }

                FarmResult res = farming_use_tool(&g_game.tilemap, &g_game.crops,
                                                  &g_game.inventory, &g_game.player,
                                                  ft.x, ft.y);
                switch (res) {
                    case FARM_OK: {
                        ItemSlot s2 = inventory_get_selected(&g_game.inventory);
                        (void)s2;
                        /* Determine which sound to play */
                        if (sel.type == ITEM_HOE)           { audio_play_hit(); set_status("Tilled!"); }
                        else if (sel.type == ITEM_WATERING_CAN) { audio_play_water(); set_status("Watered!"); }
                        else if (item_is_seed(sel.type))    { audio_play_plant(); set_status("Planted!"); }
                        else                                { audio_play_harvest(); set_status("Harvested!"); }
                        break;
                    }
                    case FARM_WRONG_TILE:     set_status("Can't do that here"); break;
                    case FARM_NO_ENERGY:      set_status("Too tired...");       break;
                    case FARM_ALREADY_DONE:   set_status("Already done");       break;
                    case FARM_NO_SEEDS:       set_status("No seeds!");          break;
                    case FARM_INVENTORY_FULL: set_status("Inventory full!");    break;
                }
            }

            /* Random encounter in cave */
            Vec2i ptile = pixel_to_tile((i32)g_game.player.pos.x + 8,
                                         (i32)g_game.player.pos.y + 8);
            Tile *player_tile = tilemap_get(&g_game.tilemap, ptile.x, ptile.y);
            if (player_tile && player_tile->type == TILE_CAVE_FLOOR && g_game.player.is_moving) {
                g_game.encounter_timer -= eff_dt;
                if (g_game.encounter_timer <= 0) {
                    g_game.encounter_timer = 3.0f + (f32)(rand() % 40) / 10.0f;
                    battle_start(&g_game.battle, &g_game.combat_stats, 1);
                    g_game.state = GAME_STATE_BATTLE;
                    audio_play_encounter();
                    break;
                }
            } else {
                g_game.encounter_timer = 3.0f;
            }

            /* N = sleep */
            if (input_key_pressed(input, KEY_N)) begin_sleep();

            /* Camera */
            Vec2i pc = player_get_center(&g_game.player);
            camera_follow(&g_game.camera, (Vec2f){(f32)pc.x, (f32)pc.y},
                          g_game.tilemap.width * TILE_SIZE, g_game.tilemap.height * TILE_SIZE);
            break;
        }

        case GAME_STATE_BATTLE: {
            battle_update(&g_game.battle, dt);
            BattleState *b = &g_game.battle;

            if (b->phase == BATTLE_PHASE_MENU) {
                if (input_key_pressed(input, KEY_W)) b->menu_cursor = (b->menu_cursor + BATTLE_ACTION_COUNT - 1) % BATTLE_ACTION_COUNT;
                if (input_key_pressed(input, KEY_S)) b->menu_cursor = (b->menu_cursor + 1) % BATTLE_ACTION_COUNT;
                if (input_key_pressed(input, KEY_A)) b->menu_cursor = (b->menu_cursor + BATTLE_ACTION_COUNT - 1) % BATTLE_ACTION_COUNT;
                if (input_key_pressed(input, KEY_D)) b->menu_cursor = (b->menu_cursor + 1) % BATTLE_ACTION_COUNT;

                if (input_key_pressed(input, KEY_E) || input_key_pressed(input, KEY_SPACE)) {
                    audio_play_menu();
                    switch (b->menu_cursor) {
                        case BATTLE_ACTION_ATTACK: {
                            i32 dmg = b->player_stats->atk - b->monster.base.def / 2 + (rand() % 3);
                            if (dmg < 1) dmg = 1;
                            b->monster.current_hp -= dmg;
                            b->last_damage = dmg;
                            b->phase = BATTLE_PHASE_PLAYER_ATK;
                            b->phase_timer = 1.2f;
                            snprintf(b->result_text, sizeof(b->result_text),
                                     "You attack! -%d HP", dmg);
                            audio_play_hit();
                            break;
                        }
                        case BATTLE_ACTION_DEFEND:
                            b->player_defending = true;
                            b->phase = BATTLE_PHASE_PLAYER_ATK;
                            b->phase_timer = 0.8f;
                            snprintf(b->result_text, sizeof(b->result_text), "You brace yourself!");
                            break;
                        case BATTLE_ACTION_ITEM: {
                            /* Use parsnip to heal */
                            bool healed = false;
                            for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
                                if (g_game.inventory.slots[i].type == ITEM_PARSNIP) {
                                    g_game.inventory.slots[i].count--;
                                    if (g_game.inventory.slots[i].count <= 0) {
                                        g_game.inventory.slots[i].type = ITEM_NONE;
                                        g_game.inventory.slots[i].count = 0;
                                    }
                                    i32 heal = 15;
                                    b->player_stats->hp = min_i(b->player_stats->hp + heal, b->player_stats->max_hp);
                                    snprintf(b->result_text, sizeof(b->result_text), "Ate Parsnip! +%d HP", heal);
                                    audio_play_heal();
                                    healed = true;
                                    break;
                                }
                            }
                            if (!healed) {
                                snprintf(b->result_text, sizeof(b->result_text), "No food to eat!");
                            }
                            b->phase = BATTLE_PHASE_PLAYER_ATK;
                            b->phase_timer = 1.2f;
                            break;
                        }
                        case BATTLE_ACTION_RUN:
                            if (rand() % 2 == 0) {
                                b->phase = BATTLE_PHASE_RUN;
                                b->phase_timer = 1.5f;
                                snprintf(b->result_text, sizeof(b->result_text), "Got away safely!");
                            } else {
                                b->phase = BATTLE_PHASE_PLAYER_ATK;
                                b->phase_timer = 1.0f;
                                snprintf(b->result_text, sizeof(b->result_text), "Can't escape!");
                            }
                            break;
                    }
                }
            }

            /* End battle states */
            if ((b->phase == BATTLE_PHASE_WIN || b->phase == BATTLE_PHASE_LOSE ||
                 b->phase == BATTLE_PHASE_RUN) && b->phase_timer <= 0) {
                if (input_key_pressed(input, KEY_E) || input_key_pressed(input, KEY_SPACE)) {
                    if (b->phase == BATTLE_PHASE_WIN) {
                        g_game.combat_stats.xp += b->monster.base.xp_reward;
                        g_game.inventory.gold += b->monster.base.gold_reward;
                        audio_play_victory();
                        if (combat_check_levelup(&g_game.combat_stats)) {
                            set_status("LEVEL UP!");
                            audio_play_heal();
                        }
                    } else if (b->phase == BATTLE_PHASE_LOSE) {
                        g_game.combat_stats.hp = g_game.combat_stats.max_hp / 2;
                        g_game.inventory.gold = max_i(g_game.inventory.gold - 50, 0);
                        set_status("You fainted... lost 50G");
                    }
                    b->active = false;
                    g_game.state = GAME_STATE_PLAYING;
                }
            }
            break;
        }

        case GAME_STATE_DIALOG: {
            if (input_key_pressed(input, KEY_E) || input_key_pressed(input, KEY_SPACE)) {
                if (!npc_advance_dialog(&g_game.npcs)) {
                    g_game.state = GAME_STATE_PLAYING;
                }
            }
            break;
        }

        case GAME_STATE_SHOP: {
            ShopState *sh = &g_game.shop;
            if (input_key_pressed(input, KEY_W)) {
                sh->cursor = (sh->cursor - 1 + sh->entry_count) % sh->entry_count;
            }
            if (input_key_pressed(input, KEY_S)) {
                sh->cursor = (sh->cursor + 1) % sh->entry_count;
            }
            /* Buy */
            if (input_key_pressed(input, KEY_E) || input_key_pressed(input, KEY_SPACE)) {
                if (sh->entry_count > 0) {
                    ShopEntry *e = &sh->entries[sh->cursor];
                    if (g_game.inventory.gold >= e->buy_price) {
                        if (inventory_add(&g_game.inventory, e->item, 1)) {
                            g_game.inventory.gold -= e->buy_price;
                            char buf[64];
                            snprintf(buf, sizeof(buf), "Bought %s for %dG", e->name, e->buy_price);
                            set_status(buf);
                        } else {
                            set_status("Inventory full!");
                        }
                    } else {
                        set_status("Not enough gold!");
                    }
                }
            }
            /* Sell selected inventory item */
            if (input_key_pressed(input, KEY_Q)) {
                sell_selected_item();
            }
            /* Number keys still work for slot selection in shop */
            if (input_key_pressed(input, KEY_1)) inventory_select_slot(&g_game.inventory, 0);
            if (input_key_pressed(input, KEY_2)) inventory_select_slot(&g_game.inventory, 1);
            if (input_key_pressed(input, KEY_3)) inventory_select_slot(&g_game.inventory, 2);
            if (input_key_pressed(input, KEY_4)) inventory_select_slot(&g_game.inventory, 3);
            if (input_key_pressed(input, KEY_5)) inventory_select_slot(&g_game.inventory, 4);
            if (input_key_pressed(input, KEY_6)) inventory_select_slot(&g_game.inventory, 5);
            break;
        }

        case GAME_STATE_SLEEPING: {
            f32 fade_speed = 1.5f;
            if (g_game.sleep_fading_out) {
                g_game.sleep_fade += dt * fade_speed;
                if (g_game.sleep_fade >= 1.0f) {
                    g_game.sleep_fade = 1.0f;
                    g_game.sleep_fading_out = false;
                    do_new_day();
                }
            } else {
                g_game.sleep_fade -= dt * fade_speed;
                if (g_game.sleep_fade <= 0.0f) {
                    g_game.sleep_fade = 0.0f;
                    g_game.state = GAME_STATE_PLAYING;
                }
            }
            break;
        }

        case GAME_STATE_PAUSED:
            break;
    }

    frame_reset(&g_game.frame_arena);
}

/* ============ Rendering ============ */

static void render_toolbar(RenderTarget *rt) {
    Inventory *inv = &g_game.inventory;
    i32 slot_size = 18;
    i32 total_w = INVENTORY_SLOTS * slot_size + (INVENTORY_SLOTS - 1) * 1;
    i32 start_x = (INTERNAL_WIDTH - total_w) / 2;
    i32 start_y = INTERNAL_HEIGHT - slot_size - 3;

    Rect bar = { start_x - 2, start_y - 2, total_w + 4, slot_size + 4 };
    render_rect(rt, bar, COLOR_RGBA(0, 0, 0, 180));

    for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
        i32 x = start_x + i * (slot_size + 1);
        Rect slot_rect = { x, start_y, slot_size, slot_size };

        Color bg = (i == inv->selected) ? COLOR_RGBA(255, 220, 50, 200)
                                         : COLOR_RGBA(80, 70, 50, 200);
        render_rect(rt, slot_rect, bg);

        if (inv->slots[i].type != ITEM_NONE) {
            const Sprite *icon = NULL;
            switch (inv->slots[i].type) {
                case ITEM_HOE:              icon = &sprite_item_hoe; break;
                case ITEM_WATERING_CAN:     icon = &sprite_item_watering_can; break;
                case ITEM_PARSNIP_SEEDS:    icon = &sprite_item_parsnip_seeds; break;
                case ITEM_PARSNIP:          icon = &sprite_item_parsnip; break;
                default: break;
            }
            if (icon) {
                render_sprite(rt, icon, x + 1, start_y + 1);
            } else {
                /* Colored block fallback for items without custom sprites */
                Color item_color = COLOR_GRAY;
                if (item_is_seed(inv->slots[i].type))       item_color = COLOR_RGBA(220, 200, 60, 255);
                else if (!item_is_tool(inv->slots[i].type)) item_color = COLOR_RGBA(255, 200, 100, 255);
                Rect item_r = { x + 3, start_y + 3, 12, 12 };
                render_rect(rt, item_r, item_color);
            }

            if (inv->slots[i].count > 1) {
                char num[8];
                snprintf(num, sizeof(num), "%d", inv->slots[i].count);
                font_render_text(rt, num, x + slot_size - font_text_width(num) - 1,
                                 start_y + slot_size - FONT_CHAR_H - 1, COLOR_WHITE);
            }
        }
    }

    /* Selected item name */
    ItemSlot sel = inventory_get_selected(inv);
    if (sel.type != ITEM_NONE) {
        const char *name = shop_get_item_name(sel.type);
        i32 tw = font_text_width(name);
        font_render_text(rt, name, (INTERNAL_WIDTH - tw) / 2, start_y - 10, COLOR_WHITE);
    }
}

static void render_energy_bar(RenderTarget *rt) {
    Player *p = &g_game.player;
    i32 bar_x = 4, bar_y = 20;
    i32 bar_w = 6, bar_h = 40;

    Rect bg = { bar_x - 1, bar_y - 1, bar_w + 2, bar_h + 2 };
    render_rect(rt, bg, COLOR_RGBA(0, 0, 0, 180));

    f32 pct = (f32)p->energy / (f32)p->max_energy;
    i32 fill_h = (i32)(bar_h * pct);
    Color fill_color;
    if (pct > 0.5f)       fill_color = COLOR_GREEN;
    else if (pct > 0.25f) fill_color = COLOR_YELLOW;
    else                   fill_color = COLOR_RED;

    Rect fill = { bar_x, bar_y + (bar_h - fill_h), bar_w, fill_h };
    render_rect(rt, fill, fill_color);

    char buf[8];
    snprintf(buf, sizeof(buf), "%d", p->energy);
    font_render_text(rt, buf, bar_x - 1, bar_y + bar_h + 3, COLOR_WHITE);
}

static void render_hud_info(RenderTarget *rt) {
    char buf[64];
    TimeState *ts = &g_game.time;

    /* Gold */
    snprintf(buf, sizeof(buf), "%dG", g_game.inventory.gold);
    font_render_text(rt, buf, 4, 4, COLOR_YELLOW);

    /* Clock */
    time_format_clock(ts, buf, sizeof(buf));
    i32 tw = font_text_width(buf);
    Rect clk_bg = { INTERNAL_WIDTH - tw - 6, 2, tw + 4, FONT_CHAR_H + 4 };
    render_rect(rt, clk_bg, COLOR_RGBA(0, 0, 0, 160));
    font_render_text(rt, buf, INTERNAL_WIDTH - tw - 4, 4, COLOR_WHITE);

    /* Season / Day */
    snprintf(buf, sizeof(buf), "%s %d", time_season_name(ts->season), ts->day);
    tw = font_text_width(buf);
    Rect day_bg = { INTERNAL_WIDTH - tw - 6, FONT_CHAR_H + 8, tw + 4, FONT_CHAR_H + 4 };
    render_rect(rt, day_bg, COLOR_RGBA(0, 0, 0, 160));

    Color season_color;
    switch (ts->season) {
        case SEASON_SPRING: season_color = COLOR_RGB(120, 230, 120); break;
        case SEASON_SUMMER: season_color = COLOR_RGB(255, 220, 50);  break;
        case SEASON_FALL:   season_color = COLOR_RGB(230, 140, 50);  break;
        case SEASON_WINTER: season_color = COLOR_RGB(150, 200, 255); break;
        default:            season_color = COLOR_WHITE; break;
    }
    font_render_text(rt, buf, INTERNAL_WIDTH - tw - 4, FONT_CHAR_H + 10, season_color);
}

static void render_shop_ui(RenderTarget *rt) {
    ShopState *sh = &g_game.shop;

    /* Shop panel background */
    i32 panel_w = 200, panel_h = 140;
    i32 px = (INTERNAL_WIDTH - panel_w) / 2;
    i32 py = 20;

    Rect panel = { px, py, panel_w, panel_h };
    render_rect(rt, panel, COLOR_RGBA(30, 20, 10, 230));
    render_rect_outline(rt, panel, COLOR_RGBA(180, 150, 100, 255), 1);

    /* Title */
    const char *title = "= SHOP =";
    i32 tw = font_text_width(title);
    font_render_text(rt, title, px + (panel_w - tw) / 2, py + 4, COLOR_YELLOW);

    /* Gold display */
    char gold_buf[32];
    snprintf(gold_buf, sizeof(gold_buf), "Your gold: %dG", g_game.inventory.gold);
    font_render_text(rt, gold_buf, px + 4, py + 16, COLOR_WHITE);

    /* Items */
    i32 list_y = py + 30;
    for (i32 i = 0; i < sh->entry_count && i < 8; i++) {
        ShopEntry *e = &sh->entries[i];
        Color text_color = (i == sh->cursor) ? COLOR_YELLOW : COLOR_WHITE;

        char line[64];
        snprintf(line, sizeof(line), "%s%s - %dG",
                 (i == sh->cursor) ? "> " : "  ",
                 e->name, e->buy_price);
        font_render_text(rt, line, px + 6, list_y + i * (FONT_CHAR_H + 3), text_color);
    }

    /* Instructions */
    i32 help_y = py + panel_h - FONT_CHAR_H * 2 - 6;
    font_render_text(rt, "E:Buy  Q:Sell selected  ESC:Close", px + 4, help_y, COLOR_RGBA(180,180,180,255));

    /* Sell hint */
    ItemSlot sel = inventory_get_selected(&g_game.inventory);
    if (sel.type != ITEM_NONE && !item_is_tool(sel.type) && !item_is_seed(sel.type)) {
        i32 price = shop_get_sell_price(sel.type);
        if (price > 0) {
            char sell_buf[64];
            snprintf(sell_buf, sizeof(sell_buf), "Sell %s x%d = %dG",
                     shop_get_item_name(sel.type), sel.count, price * sel.count);
            font_render_text(rt, sell_buf, px + 4, help_y + FONT_CHAR_H + 2, COLOR_RGB(100, 255, 100));
        }
    }
}

void game_render(PlatformFramebuffer *fb) {
    (void)fb;
    RenderTarget *rt = &g_game.render_target;
    Vec2i cam = g_game.camera.offset;

    render_clear(rt, COLOR_BLACK);

    /* Battle screen takes over all rendering */
    if (g_game.state == GAME_STATE_BATTLE && g_game.battle.active) {
        battle_render(&g_game.battle, rt);
        return;
    }

    /* World */
    tilemap_render(&g_game.tilemap, rt, cam);
    crop_render_all(&g_game.crops, rt, cam);
    npc_render_all(&g_game.npcs, rt, cam);
    player_render(&g_game.player, rt, cam);

    /* Facing tile indicator */
    if (g_game.state == GAME_STATE_PLAYING) {
        Vec2i ft = player_get_facing_tile(&g_game.player);
        Rect indicator = { ft.x * TILE_SIZE - cam.x, ft.y * TILE_SIZE - cam.y,
                           TILE_SIZE, TILE_SIZE };
        render_rect_outline(rt, indicator, COLOR_YELLOW, 1);
    }

    /* Day/night tint */
    Color ambient = time_get_ambient(&g_game.time);
    render_tint_screen(rt, ambient);

    /* HUD */
    render_hud_info(rt);
    render_energy_bar(rt);
    render_toolbar(rt);

    /* Shop UI */
    if (g_game.state == GAME_STATE_SHOP) {
        render_shop_ui(rt);
    }

    /* Dialog UI */
    if (g_game.state == GAME_STATE_DIALOG && g_game.npcs.dialog_active) {
        i32 box_w = INTERNAL_WIDTH - 20;
        i32 box_h = 36;
        i32 bx = 10;
        i32 by = INTERNAL_HEIGHT - box_h - 28;

        Rect dialog_bg = { bx, by, box_w, box_h };
        render_rect(rt, dialog_bg, COLOR_RGBA(20, 15, 10, 230));
        render_rect_outline(rt, dialog_bg, COLOR_RGBA(180, 150, 100, 255), 1);

        /* Speaker name */
        const char *speaker = npc_get_speaker_name(&g_game.npcs);
        Rect name_bg = { bx, by - FONT_CHAR_H - 4, font_text_width(speaker) + 8, FONT_CHAR_H + 4 };
        render_rect(rt, name_bg, COLOR_RGBA(140, 60, 60, 230));
        font_render_text(rt, speaker, bx + 4, by - FONT_CHAR_H - 2, COLOR_WHITE);

        /* Dialog text */
        const char *line = npc_get_current_line(&g_game.npcs);
        font_render_text(rt, line, bx + 8, by + 8, COLOR_WHITE);

        /* Continue hint */
        font_render_text(rt, "[E] Continue", bx + box_w - font_text_width("[E] Continue") - 4,
                         by + box_h - FONT_CHAR_H - 4, COLOR_RGBA(180,180,180,200));
    }

    /* Status message */
    if (g_game.status_timer > 0) {
        i32 stw = font_text_width(g_game.status_msg);
        i32 sx = (INTERNAL_WIDTH - stw) / 2;
        Rect msg_bg = { sx - 3, 4 - 1, stw + 6, FONT_CHAR_H + 4 };
        render_rect(rt, msg_bg, COLOR_RGBA(0, 0, 0, 180));
        font_render_text(rt, g_game.status_msg, sx, 5, COLOR_YELLOW);
    }

    /* Sleep fade */
    if (g_game.state == GAME_STATE_SLEEPING) {
        u8 alpha = (u8)(g_game.sleep_fade * 255.0f);
        render_tint_screen(rt, COLOR_RGBA(0, 0, 0, alpha));
    }
}

void game_shutdown(void) {
    audio_shutdown();
    arena_destroy(&g_game.game_arena);
    frame_arena_destroy(&g_game.frame_arena);
}
