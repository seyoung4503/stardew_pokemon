#ifndef FARMING_H
#define FARMING_H

#include "../core/types.h"
#include "../world/tilemap.h"
#include "../entities/player.h"
#include "../entities/crop.h"
#include "inventory.h"

typedef enum {
    FARM_OK,
    FARM_WRONG_TILE,
    FARM_NO_ENERGY,
    FARM_ALREADY_DONE,
    FARM_NO_SEEDS,
    FARM_INVENTORY_FULL,
} FarmResult;

/* Convert seed item type to crop type */
CropType seed_to_crop(ItemType seed);

/* Convert crop type to harvest item type */
ItemType crop_to_harvest_item(CropType crop);

/* Player-initiated farming actions */
FarmResult farming_use_tool(Tilemap *map, CropManager *crops, Inventory *inv,
                            Player *player, i32 tile_x, i32 tile_y);

/* Called at end of each game day */
void farming_end_of_day(Tilemap *map, CropManager *crops);

#endif
