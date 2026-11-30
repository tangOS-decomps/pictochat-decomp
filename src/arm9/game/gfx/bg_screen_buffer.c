// flags: -O4,p
#include "include/game_common.h"
#include "include/nitro/gx/gx_load.h"

#pragma push
#pragma optimize_for_size on

#define BG_PLANE_0 1
#define BG_PLANE_1 2
#define BG_PLANE_2 4
#define BG_PLANE_3 8

extern u16 G_0236d534[0x300];

void BgScreenBuffer_Load(int plane)
{
    switch (plane) {
    case BG_PLANE_0:
        GXS_LoadBG0Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_1:
        GXS_LoadBG1Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_2:
        GXS_LoadBG2Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    case BG_PLANE_3:
        GXS_LoadBG3Scr(G_0236d534, 0, sizeof(G_0236d534));
        break;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 *BgScreenBuffer_Get(void)
{
    return G_0236d534;
}
#pragma pop
