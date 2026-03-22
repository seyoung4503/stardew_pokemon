#include "farming.h"
#include "../core/constants.h"

CropType seed_to_crop(ItemType seed) {
    switch (seed) {
        case ITEM_PARSNIP_SEEDS:     return CROP_PARSNIP;
        case ITEM_POTATO_SEEDS:      return CROP_POTATO;
        case ITEM_MELON_SEEDS:       return CROP_MELON;
        case ITEM_CORN_SEEDS:        return CROP_CORN;
        case ITEM_PUMPKIN_SEEDS:     return CROP_PUMPKIN;
        case ITEM_CAULIFLOWER_SEEDS: return CROP_CAULIFLOWER;
        default:                     return CROP_NONE;
    }
}

ItemType crop_to_harvest_item(CropType crop) {
    switch (crop) {
        case CROP_PARSNIP:      return ITEM_PARSNIP;
        case CROP_POTATO:       return ITEM_POTATO;
        case CROP_MELON:        return ITEM_MELON;
        case CROP_CORN:         return ITEM_CORN;
        case CROP_PUMPKIN:      return ITEM_PUMPKIN;
        case CROP_CAULIFLOWER:  return ITEM_CAULIFLOWER;
        default:                return ITEM_NONE;
    }
}

static FarmResult do_till(Tilemap *map, Player *player, i32 tx, i32 ty) {
    Tile *tile = tilemap_get(map, tx, ty);
    if (!tile) return FARM_WRONG_TILE;

    /* Can only till grass or dirt */
    if (tile->type != TILE_GRASS && tile->type != TILE_DIRT)
        return FARM_WRONG_TILE;

    if (player->energy < HOE_ENERGY_COST)
        return FARM_NO_ENERGY;

    tilemap_set_type(map, tx, ty, TILE_TILLED_DRY);
    player->energy -= HOE_ENERGY_COST;
    return FARM_OK;
}

static FarmResult do_water(Tilemap *map, CropManager *crops, Player *player, i32 tx, i32 ty) {
    Tile *tile = tilemap_get(map, tx, ty);
    if (!tile) return FARM_WRONG_TILE;

    /* Can water tilled (dry or wet) or planted tiles */
    if (tile->type != TILE_TILLED_DRY &&
        tile->type != TILE_TILLED_WET &&
        tile->type != TILE_PLANTED)
        return FARM_WRONG_TILE;

    if (player->energy < WATER_ENERGY_COST)
        return FARM_NO_ENERGY;

    /* Mark tile as wet */
    if (tile->type == TILE_TILLED_DRY) {
        tilemap_set_type(map, tx, ty, TILE_TILLED_WET);
    } else if (tile->type == TILE_PLANTED) {
        tile->flags |= TILE_FLAG_WATERED;
    }

    /* Water the crop if present */
    i32 crop_id = crop_find_at(crops, tx, ty);
    if (crop_id >= 0) {
        crop_water(crops, crop_id);
    }

    player->energy -= WATER_ENERGY_COST;
    return FARM_OK;
}

static FarmResult do_plant(Tilemap *map, CropManager *crops, Inventory *inv,
                           i32 tx, i32 ty) {
    Tile *tile = tilemap_get(map, tx, ty);
    if (!tile) return FARM_WRONG_TILE;

    /* Can only plant on tilled soil (dry or wet) */
    if (tile->type != TILE_TILLED_DRY && tile->type != TILE_TILLED_WET)
        return FARM_WRONG_TILE;

    /* Already has a crop? */
    if (crop_find_at(crops, tx, ty) >= 0)
        return FARM_ALREADY_DONE;

    ItemSlot selected = inventory_get_selected(inv);
    CropType crop_type = seed_to_crop(selected.type);
    if (crop_type == CROP_NONE) return FARM_NO_SEEDS;

    /* Create crop */
    i32 crop_id = crop_create(crops, crop_type, tx, ty);
    if (crop_id < 0) return FARM_WRONG_TILE;

    /* Update tile */
    tile->type = TILE_PLANTED;
    tile->crop_id = (i16)crop_id;

    /* Remove 1 seed */
    inventory_remove_selected(inv, 1);

    return FARM_OK;
}

static FarmResult do_harvest(Tilemap *map, CropManager *crops, Inventory *inv,
                             i32 tx, i32 ty) {
    i32 crop_id = crop_find_at(crops, tx, ty);
    if (crop_id < 0) return FARM_WRONG_TILE;

    Crop *c = &crops->crops[crop_id];
    if (!crop_is_harvestable(c)) return FARM_WRONG_TILE;

    /* Get harvest item */
    ItemType harvest = crop_to_harvest_item(c->type);
    if (harvest == ITEM_NONE) return FARM_WRONG_TILE;

    /* Add to inventory */
    if (!inventory_add(inv, harvest, 1))
        return FARM_INVENTORY_FULL;

    /* Remove crop and revert tile */
    crop_harvest(crops, crop_id);

    Tile *tile = tilemap_get(map, tx, ty);
    if (tile) {
        tile->type = TILE_TILLED_DRY;
        tile->crop_id = -1;
        tile->flags = TILE_FLAG_WALKABLE;
    }

    return FARM_OK;
}

FarmResult farming_use_tool(Tilemap *map, CropManager *crops, Inventory *inv,
                            Player *player, i32 tile_x, i32 tile_y) {
    ItemSlot selected = inventory_get_selected(inv);

    /* First: try harvest if there's a mature crop (regardless of held item) */
    i32 cid = crop_find_at(crops, tile_x, tile_y);
    if (cid >= 0 && crop_is_harvestable(&crops->crops[cid])) {
        return do_harvest(map, crops, inv, tile_x, tile_y);
    }

    /* Then: dispatch based on held item */
    switch (selected.type) {
        case ITEM_HOE:
            return do_till(map, player, tile_x, tile_y);
        case ITEM_WATERING_CAN:
            return do_water(map, crops, player, tile_x, tile_y);
        case ITEM_PARSNIP_SEEDS:
        case ITEM_POTATO_SEEDS:
        case ITEM_CAULIFLOWER_SEEDS:
            return do_plant(map, crops, inv, tile_x, tile_y);
        default:
            return FARM_WRONG_TILE;
    }
}

void farming_end_of_day(Tilemap *map, CropManager *crops) {
    /* Advance crop growth */
    crop_advance_day(crops);

    /* Reset watered tiles to dry (except planted) */
    for (i32 y = 0; y < map->height; y++) {
        for (i32 x = 0; x < map->width; x++) {
            Tile *t = &map->tiles[y][x];
            if (t->type == TILE_TILLED_WET) {
                t->type = TILE_TILLED_DRY;
            }
            if (t->type == TILE_PLANTED) {
                t->flags &= ~TILE_FLAG_WATERED;
            }
        }
    }
}
