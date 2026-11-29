// decomp: module=unk_autoload_0 addr=0x0232153c name=TiledBitmap_FillRect
#pragma optimize_for_size on
#include "include/tiled_bitmap.h"

extern void FUN_0232148c(TiledBitmap *bitmap, int x0, int y0, int x1, int y1, u8 color);

void TiledBitmap_FillRect(TiledBitmap *bitmap, int left, int top, int right, int bottom, u8 color)
{
    int y;

    for (y = top; y < bottom; y++) {
        FUN_0232148c(bitmap, left, y, right, y, color);
    }
}
