// decomp: module=unk_autoload_0 addr=0x02321798 name=Oam_GetObjDimensions
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/oam_buffer.h"

/* OBJ shape (attribute 0 bits 14-15) combined with OBJ size (attribute 1 bits 14-15, here at bits 30-31). */
#define OBJ_SHAPE_SQUARE 0x0000
#define OBJ_SHAPE_WIDE   0x4000
#define OBJ_SHAPE_TALL   0x8000
#define OBJ_SIZE(n)      ((n) << 30)

void Oam_GetObjDimensions(s32 objSize, int *width, int *height)
{
    int w;
    int h;

    switch (objSize) {
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(0): w = 8;  h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(1): w = 16; h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(2): w = 32; h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(3): w = 64; h = w; break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(0):   w = 16; h = 8;  break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(1):   w = 32; h = 8;  break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(2):   w = 32; h = 16; break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(3):   w = 64; h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(0):   w = 8;  h = 16; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(1):   w = 8;  h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(2):   w = 16; h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(3):   w = 32; h = 64; break;
    }
    *width = w;
    *height = h;
}
