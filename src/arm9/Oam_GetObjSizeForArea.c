// decomp: module=unk_autoload_0 addr=0x02321864 name=Oam_GetObjSizeForArea
#pragma optimize_for_size on
#include "include/game_common.h"

#define OBJ_SHAPE_SQUARE 0x0000
#define OBJ_SHAPE_WIDE   0x4000
#define OBJ_SIZE(n)      ((u32)(n) << 30)

u32 Oam_GetObjSizeForArea(int width, int height)
{
    int tilesX = (width - 1) / 8 + 1;
    int tilesY = (height - 1) / 8 + 1;

    if (tilesX <= 2) {
        if (tilesY <= 2) {
            return OBJ_SHAPE_SQUARE | OBJ_SIZE(1);
        }
        return OBJ_SHAPE_SQUARE | OBJ_SIZE(2);
    }
    if (tilesX <= 4) {
        if (tilesY <= 2) {
            return OBJ_SHAPE_WIDE | OBJ_SIZE(2);
        }
        if (tilesY <= 4) {
            return OBJ_SHAPE_SQUARE | OBJ_SIZE(2);
        }
        return OBJ_SHAPE_SQUARE | OBJ_SIZE(3);
    }
    if (tilesY <= 2) {
        return OBJ_SHAPE_WIDE | OBJ_SIZE(2);
    }
    if (tilesY <= 4) {
        return OBJ_SHAPE_WIDE | OBJ_SIZE(3);
    }
    return OBJ_SHAPE_SQUARE | OBJ_SIZE(3);
}
