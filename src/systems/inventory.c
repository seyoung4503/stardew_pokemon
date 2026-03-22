#include "inventory.h"
#include <string.h>

void inventory_init(Inventory *inv) {
    memset(inv, 0, sizeof(*inv));
    inv->selected = 0;

    /* Starting loadout */
    inv->slots[0] = (ItemSlot){ ITEM_HOE, 1 };
    inv->slots[1] = (ItemSlot){ ITEM_WATERING_CAN, 1 };
    inv->slots[2] = (ItemSlot){ ITEM_PARSNIP_SEEDS, 15 };
    inv->gold = 500;  /* starting gold */
}

bool inventory_add(Inventory *inv, ItemType type, i32 count) {
    /* Try to stack with existing */
    for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
        if (inv->slots[i].type == type && !item_is_tool(type)) {
            if (inv->slots[i].count + count <= MAX_STACK) {
                inv->slots[i].count += count;
                return true;
            }
        }
    }
    /* Find empty slot */
    for (i32 i = 0; i < INVENTORY_SLOTS; i++) {
        if (inv->slots[i].type == ITEM_NONE) {
            inv->slots[i].type  = type;
            inv->slots[i].count = count;
            return true;
        }
    }
    return false; /* inventory full */
}

bool inventory_remove_selected(Inventory *inv, i32 count) {
    ItemSlot *slot = &inv->slots[inv->selected];
    if (slot->type == ITEM_NONE || slot->count < count) return false;

    slot->count -= count;
    if (slot->count <= 0) {
        slot->type  = ITEM_NONE;
        slot->count = 0;
    }
    return true;
}

ItemSlot inventory_get_selected(const Inventory *inv) {
    return inv->slots[inv->selected];
}

void inventory_select_slot(Inventory *inv, i32 slot) {
    if (slot >= 0 && slot < INVENTORY_SLOTS) {
        inv->selected = slot;
    }
}

void inventory_select_next(Inventory *inv) {
    inv->selected = (inv->selected + 1) % INVENTORY_SLOTS;
}

void inventory_select_prev(Inventory *inv) {
    inv->selected = (inv->selected - 1 + INVENTORY_SLOTS) % INVENTORY_SLOTS;
}

bool item_is_tool(ItemType type) {
    return type == ITEM_HOE || type == ITEM_WATERING_CAN;
}

bool item_is_seed(ItemType type) {
    return type == ITEM_PARSNIP_SEEDS ||
           type == ITEM_POTATO_SEEDS ||
           type == ITEM_MELON_SEEDS ||
           type == ITEM_CORN_SEEDS ||
           type == ITEM_PUMPKIN_SEEDS ||
           type == ITEM_CAULIFLOWER_SEEDS;
}
