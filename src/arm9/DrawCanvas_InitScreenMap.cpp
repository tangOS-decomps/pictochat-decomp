//cpp
// decomp: module=unk_autoload_0 addr=0x02325774 name=DrawCanvas_InitScreenMap
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define CANVAS_MAP_ROWS 10
#define CANVAS_MAP_COLUMNS 32

namespace CP15 { void FlushDataCache(u32 start, u32 size); }

extern "C" u16 G_0239c114[32][CANVAS_MAP_COLUMNS];

/* The canvas is a run of consecutive tiles, so its screen map is just 0, 1, 2, ... */
extern "C" void DrawCanvas_InitScreenMap(void)
{
    int row;
    int col;

    for (row = 0; row < CANVAS_MAP_ROWS; row++) {
        for (col = 0; col < CANVAS_MAP_COLUMNS; col++) {
            G_0239c114[row][col] = col + row * CANVAS_MAP_COLUMNS;
        }
    }
    CP15::FlushDataCache((u32)G_0239c114, sizeof(G_0239c114));
    GXS_LoadBG1Scr(G_0239c114, 0, sizeof(G_0239c114));
}
