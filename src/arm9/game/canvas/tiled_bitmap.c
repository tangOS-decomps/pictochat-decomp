// flags: -O4,p
#include "include/tiled_bitmap.h"
#include "include/draw_canvas.h"

#pragma push
#pragma optimize_for_size on

extern void FUN_02321408(TiledBitmap *bitmap, int x, int y, u8 color);
extern int Math_AbsDiff(int a, int b);

void TiledBitmap_DrawLine(TiledBitmap *bitmap, int x0, int y0, int x1, int y1, u8 color)
{
    int tmp;
    int xLength;
    int yLength;
    int yStep;
    int xStep;
    int i;
    int pos;

    if (Math_AbsDiff(x0, x1) > Math_AbsDiff(y0, y1)) {
        if (x0 > x1) {
            tmp = x0; x0 = x1; x1 = tmp;
            tmp = y0; y0 = y1; y1 = tmp;
        }
        xLength = x1 - x0;
        yStep = ((y1 - y0) << 12) / xLength;
        for (i = 0, pos = 0; i < xLength; i++, pos += yStep) {
            FUN_02321408(bitmap, x0 + i, y0 + (pos >> 12), color);
        }
    } else {
        if (y0 > y1) {
            tmp = x0; x0 = x1; x1 = tmp;
            tmp = y0; y0 = y1; y1 = tmp;
        }
        yLength = y1 - y0;
        xStep = ((x1 - x0) << 12) / yLength;
        for (i = 0, pos = 0; i < yLength; i++, pos += xStep) {
            FUN_02321408(bitmap, x0 + (pos >> 12), y0 + i, color);
        }
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TiledBitmap_FillRect(TiledBitmap *bitmap, int left, int top, int right, int bottom, u8 color)
{
    int y;

    for (y = top; y < bottom; y++) {
        TiledBitmap_DrawLine(bitmap, left, y, right, y, color);
    }
}
#pragma pop
