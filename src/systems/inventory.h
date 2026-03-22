#ifndef INVENTORY_H
#define INVENTORY_H

#include "../core/types.h"
#include "../core/constants.h"

typedef enum {
    ITEM_NONE = 0,
    /* Tools */
    ITEM_HOE,
    ITEM_WATERING_CAN,
    /* Spring seeds */
    ITEM_PARSNIP_SEEDS,
    ITEM_POTATO_SEEDS,
    /* Summer seeds */
    ITEM_MELON_SEEDS,
    ITEM_CORN_SEEDS,
    /* Fall seeds */
    ITEM_PUMPKIN_SEEDS,
    ITEM_CAULIFLOWER_SEEDS,
    /* Harvested crops */
    ITEM_PARSNIP,
    ITEM_POTATO,
    ITEM_MELON,
    ITEM_CORN,
    ITEM_PUMPKIN,
    ITEM_CAULIFLOWER,
    ITEM_COUNT
} ItemType;

typedef struct {
    ItemType type;
    i32      count;
} ItemSlot;

typedef struct {
    ItemSlot slots[INVENTORY_SLOTS];
    i32      selected;
    i32      gold;
} Inventory;

void     inventory_init(Inventory *inv);
bool     inventory_add(Inventory *inv, ItemType type, i32 count);
bool     inventory_remove_selected(Inventory *inv, i32 count);
ItemSlot inventory_get_selected(const Inventory *inv);
void     inventory_select_slot(Inventory *inv, i32 slot);
void     inventory_select_next(Inventory *inv);
void     inventory_select_prev(Inventory *inv);
bool     item_is_tool(ItemType type);
bool     item_is_seed(ItemType type);

#endif
