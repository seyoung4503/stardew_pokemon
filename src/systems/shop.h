#ifndef SHOP_H
#define SHOP_H

#include "../core/types.h"
#include "inventory.h"
#include "../systems/time_system.h"

typedef struct {
    ItemType item;
    i32      buy_price;    /* cost to buy (0 = not for sale) */
    i32      sell_price;   /* gold gained when sold */
    Season   season;       /* SEASON_COUNT = any season */
    const char *name;
} ShopEntry;

#define MAX_SHOP_ENTRIES 16

typedef struct {
    bool     is_open;
    i32      cursor;       /* selected entry */
    i32      entry_count;
    ShopEntry entries[MAX_SHOP_ENTRIES];
} ShopState;

/* Item price database */
i32         shop_get_sell_price(ItemType type);
const char *shop_get_item_name(ItemType type);

/* Shop UI */
void shop_open(ShopState *shop, Season current_season);
void shop_close(ShopState *shop);

/* Returns which season a seed type belongs to, SEASON_COUNT = any */
Season seed_season(ItemType seed_type);

#endif
