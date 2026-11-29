// decomp: module=unk_autoload_0 addr=0x02325774 name=DrawCanvas_InitScreenMap
#include "include/draw_canvas.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/os/cache.h"

#pragma thumb on
#pragma optimize_for_size on

#define CANVAS_MAP_ROWS 10
#define CANVAS_MAP_COLUMNS 32

extern u16 G_0239c114[32][CANVAS_MAP_COLUMNS];

/* The canvas is a run of consecutive tiles, so its screen map is just 0, 1, 2, ... */
void DrawCanvas_InitScreenMap(void)
{
    int row;
    int col;

    for (row = 0; row < CANVAS_MAP_ROWS; row++) {
        for (col = 0; col < CANVAS_MAP_COLUMNS; col++) {
            G_0239c114[row][col] = col + row * CANVAS_MAP_COLUMNS;
        }
    }
    DC_StoreRange(G_0239c114, sizeof(G_0239c114));
    GXS_LoadBG1Scr(G_0239c114, 0, sizeof(G_0239c114));
}
