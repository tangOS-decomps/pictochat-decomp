// decomp: module=unk_autoload_0 addr=0x0232102c name=Oam_GetTileCount
#pragma optimize_for_size on
#include "include/oam_buffer.h"

/* attr0 shape bits | attr1 size bits << 16, as one word of an OamEntry. */
#define OAM_SHAPE_SQUARE 0x0000
#define OAM_SHAPE_WIDE   0x4000
#define OAM_SHAPE_TALL   0x8000
#define OAM_SIZE(n)      ((n) << 30)

int Oam_GetTileCount(int shapeSize)
{
    switch (shapeSize) {
    case OAM_SHAPE_SQUARE | OAM_SIZE(0):
        return 1;
    case OAM_SHAPE_WIDE | OAM_SIZE(0):
    case OAM_SHAPE_TALL | OAM_SIZE(0):
        return 2;
    case OAM_SHAPE_SQUARE | OAM_SIZE(1):
    case OAM_SHAPE_WIDE | OAM_SIZE(1):
    case OAM_SHAPE_TALL | OAM_SIZE(1):
        return 4;
    case OAM_SHAPE_WIDE | OAM_SIZE(2):
    case OAM_SHAPE_TALL | OAM_SIZE(2):
        return 8;
    case OAM_SHAPE_SQUARE | OAM_SIZE(2):
        return 16;
    case OAM_SHAPE_WIDE | OAM_SIZE(3):
    case OAM_SHAPE_TALL | OAM_SIZE(3):
        return 32;
    case OAM_SHAPE_SQUARE | OAM_SIZE(3):
        return 64;
    }
    return 0;
}
