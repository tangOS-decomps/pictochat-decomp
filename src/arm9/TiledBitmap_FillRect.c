// decomp: module=unk_autoload_0 addr=0x0232153c name=TiledBitmap_FillRect
#pragma optimize_for_size on
#include "include/tiled_bitmap.h"
#include "include/draw_canvas.h"

extern void TiledBitmap_DrawLine(TiledBitmap *bitmap, int x0, int y0, int x1, int y1, u8 color);

void TiledBitmap_FillRect(TiledBitmap *bitmap, int left, int top, int right, int bottom, u8 color)
{
    int y;

    for (y = top; y < bottom; y++) {
        TiledBitmap_DrawLine(bitmap, left, y, right, y, color);
    }
}
