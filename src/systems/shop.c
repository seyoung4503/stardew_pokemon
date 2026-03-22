#include "shop.h"
#include <string.h>

/* Price and season database */
typedef struct {
    ItemType    type;
    const char *name;
    i32         buy_price;
    i32         sell_price;
    Season      season;      /* SEASON_COUNT = all seasons */
} ItemInfo;

static const ItemInfo item_db[] = {
    /* Tools */
    { ITEM_HOE,              "Hoe",              0,   0, SEASON_COUNT },
    { ITEM_WATERING_CAN,     "Watering Can",     0,   0, SEASON_COUNT },
    /* Spring seeds/crops */
    { ITEM_PARSNIP_SEEDS,    "Parsnip Seeds",   20,   0, SEASON_SPRING },
    { ITEM_POTATO_SEEDS,     "Potato Seeds",    50,   0, SEASON_SPRING },
    { ITEM_PARSNIP,          "Parsnip",          0,  35, SEASON_COUNT },
    { ITEM_POTATO,           "Potato",           0,  80, SEASON_COUNT },
    /* Summer seeds/crops */
    { ITEM_MELON_SEEDS,      "Melon Seeds",     80,   0, SEASON_SUMMER },
    { ITEM_CORN_SEEDS,       "Corn Seeds",      40,   0, SEASON_SUMMER },
    { ITEM_MELON,            "Melon",            0, 250, SEASON_COUNT },
    { ITEM_CORN,             "Corn",             0,  50, SEASON_COUNT },
    /* Fall seeds/crops */
    { ITEM_PUMPKIN_SEEDS,    "Pumpkin Seeds",   100,  0, SEASON_FALL },
    { ITEM_CAULIFLOWER_SEEDS,"Cauliflwr Seeds",  80,  0, SEASON_FALL },
    { ITEM_PUMPKIN,          "Pumpkin",           0, 320, SEASON_COUNT },
    { ITEM_CAULIFLOWER,      "Cauliflower",       0, 175, SEASON_COUNT },
};

#define ITEM_DB_COUNT ((i32)(sizeof(item_db) / sizeof(item_db[0])))

static const ItemInfo *find_item_info(ItemType type) {
    for (i32 i = 0; i < ITEM_DB_COUNT; i++) {
        if (item_db[i].type == type) return &item_db[i];
    }
    return NULL;
}

i32 shop_get_sell_price(ItemType type) {
    const ItemInfo *info = find_item_info(type);
    return info ? info->sell_price : 0;
}

const char *shop_get_item_name(ItemType type) {
    const ItemInfo *info = find_item_info(type);
    return info ? info->name : "???";
}

Season seed_season(ItemType seed_type) {
    const ItemInfo *info = find_item_info(seed_type);
    return info ? info->season : SEASON_COUNT;
}

void shop_open(ShopState *shop, Season current_season) {
    memset(shop, 0, sizeof(*shop));
    shop->is_open = true;
    shop->cursor  = 0;

    /* Populate with buyable seeds for current season */
    i32 idx = 0;
    for (i32 i = 0; i < ITEM_DB_COUNT && idx < MAX_SHOP_ENTRIES; i++) {
        if (item_db[i].buy_price > 0 &&
            (item_db[i].season == current_season || item_db[i].season == SEASON_COUNT)) {
            shop->entries[idx] = (ShopEntry){
                .item       = item_db[i].type,
                .buy_price  = item_db[i].buy_price,
                .sell_price = item_db[i].sell_price,
                .season     = item_db[i].season,
                .name       = item_db[i].name,
            };
            idx++;
        }
    }
    shop->entry_count = idx;
}

void shop_close(ShopState *shop) {
    shop->is_open = false;
}
