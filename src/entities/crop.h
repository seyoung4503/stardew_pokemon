#ifndef CROP_H
#define CROP_H

#include "../core/types.h"
#include "../core/constants.h"
#include "../rendering/renderer.h"

typedef enum {
    CROP_NONE = 0,
    CROP_PARSNIP,
    CROP_POTATO,
    CROP_MELON,
    CROP_CORN,
    CROP_PUMPKIN,
    CROP_CAULIFLOWER,
    CROP_COUNT
} CropType;

typedef enum {
    CROP_STAGE_SEED = 0,
    CROP_STAGE_SPROUT,
    CROP_STAGE_GROWING,
    CROP_STAGE_MATURE,
    CROP_STAGE_COUNT
} CropStage;

typedef struct {
    CropType  type;
    CropStage stage;
    i32       tile_x, tile_y;
    i32       days_to_mature;
    i32       current_growth;    /* days of growth accumulated */
    bool      watered_today;
    bool      active;
} Crop;

typedef struct {
    Crop crops[MAX_CROPS];
    i32  count;
} CropManager;

/* Get how many days a crop type needs to mature */
i32  crop_days_for_type(CropType type);

void crop_manager_init(CropManager *cm);
i32  crop_create(CropManager *cm, CropType type, i32 tx, i32 ty);
void crop_water(CropManager *cm, i32 crop_id);
bool crop_is_harvestable(const Crop *c);
void crop_harvest(CropManager *cm, i32 crop_id);
void crop_advance_day(CropManager *cm);
void crop_render_all(const CropManager *cm, RenderTarget *rt, Vec2i cam_offset);

/* Find crop at tile position, returns index or -1 */
i32  crop_find_at(const CropManager *cm, i32 tx, i32 ty);

#endif
